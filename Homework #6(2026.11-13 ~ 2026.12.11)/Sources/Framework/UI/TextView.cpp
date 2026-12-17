/**
 * @file
 * @brief 비트맵 글꼴 기반 텍스트의 줄 배치, 정렬 및 화면 렌더링을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TextView.hpp"

#include "../Content/BitmapFontAsset.hpp"
#include "../Content/MaterialAsset.hpp"
#include "../Content/TextureAsset.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"
#include "../Core/Types.hpp"

#include "../Graphics/GPUCommandBuffer.hpp"
#include "../Graphics/GPUConstants.hpp"
#include "../Graphics/RenderSubsystem.hpp"

#include "../Actors/Actor.hpp"
#include "../Actors/Transform.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 지정한 바이트 위치에서 UTF-8 코드 포인트 하나를 읽고 위치를 갱신합니다.
		 * @param[in] text 읽을 UTF-8 문자열
		 * @param[in,out] index 입력 문자열 범위 안의 시작 위치, 읽은 바이트 수만큼 전진
		 * @return 해석한 코드 포인트, 처리할 수 없는 시작 바이트면 해당 바이트 값
		 */
		[[nodiscard]] U32 DecodeUTF8(std::string_view text, USize& index) noexcept
		{
			const U8 lead = static_cast<U8>(text[index]);
			if (lead < 0x80u)
			{
				++index;
				return lead;
			}

			if ((lead & 0xE0u) == 0xC0u && index + 1 < text.size())
			{
				const U32 codePoint = ((static_cast<U32>(lead) & 0x1Fu) << 6) |
									  (static_cast<U32>(static_cast<U8>(text[index + 1])) & 0x3Fu);
				index += 2;
				return codePoint;
			}

			if ((lead & 0xF0u) == 0xE0u && index + 2 < text.size())
			{
				const U32 codePoint = ((static_cast<U32>(lead) & 0x0Fu) << 12) |
									  ((static_cast<U32>(static_cast<U8>(text[index + 1])) & 0x3Fu) << 6) |
									  (static_cast<U32>(static_cast<U8>(text[index + 2])) & 0x3Fu);
				index += 3;
				return codePoint;
			}

			if ((lead & 0xF8u) == 0xF0u && index + 3 < text.size())
			{
				const U32 codePoint = ((static_cast<U32>(lead) & 0x07u) << 18) |
									  ((static_cast<U32>(static_cast<U8>(text[index + 1])) & 0x3Fu) << 12) |
									  ((static_cast<U32>(static_cast<U8>(text[index + 2])) & 0x3Fu) << 6) |
									  (static_cast<U32>(static_cast<U8>(text[index + 3])) & 0x3Fu);
				index += 4;
				return codePoint;
			}

			++index;
			return lead;
		}
	}

	void TextView::SetFont(const BitmapFontAsset* value) noexcept
	{
		font = value;
		characterMap.clear();

		if (!font)
		{
			return;
		}

		const auto characters = font->GetCharacters();
		characterMap.reserve(characters.size());

		for (const auto& character : characters)
		{
			characterMap.emplace(character.unicode, &character);
		}
	}

	const FontCharacterData* TextView::GetCharacter(U32 unicode) const noexcept
	{
		const auto found = characterMap.find(unicode);
		if (found == characterMap.end())
		{
			return nullptr;
		}

		return found->second;
	}

	void TextView::OnPostRender(SystemContext& context)
	{
		if (!texture || !font || !material || text.empty())
		{
			return;
		}

		ObjectConstants objectConstants{ .world = GetTransform()->GetWorldMatrix() };

		const F32     scaleX = std::hypot(objectConstants.world[0], objectConstants.world[1]);
		const F32     scaleY = std::hypot(objectConstants.world[4], objectConstants.world[5]);
		constexpr F32 MIN_SCALE = 1.0e-6f;
		if (scaleX > MIN_SCALE)
		{
			objectConstants.world[0] /= scaleX;
			objectConstants.world[1] /= scaleX;
		}

		if (scaleY > MIN_SCALE)
		{
			objectConstants.world[4] /= scaleY;
			objectConstants.world[5] /= scaleY;
		}

		RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
		ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

		GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();
		const auto        objectResult = commandBuffer.SetGraphicsConstants(objectConstants);
		if (!objectResult)
		{
			LOG_ERROR("UI 텍스트 변환을 바인딩하지 못했습니다: {}", objectResult.error());
			return;
		}

		const std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> textures{
			&texture->GetGPUTexture2D()
		};
		const auto texturesResult = commandBuffer.BindTextures(textures);
		if (!texturesResult)
		{
			LOG_ERROR("UI 텍스트 텍스처를 바인딩하지 못했습니다: {}", texturesResult.error());
			return;
		}

		commandBuffer.SetGPUGraphicsPipeline(material->GetGPUGraphicsPipeline());
		commandBuffer.SetPrimitiveTopology(material->GetPrimitive());

		const D3D12_VIEWPORT& viewport = commandBuffer.GetActiveViewport();
		const Vector2D<F32>   viewportSize = (viewport.Width > 0.0f && viewport.Height > 0.0f)
												 ? Vector2D<F32>{ viewport.Width, viewport.Height }
												 : Vector2D<F32>{ 1280.0f, 960.0f };

		const F32 pointSize = font->GetPointSize();
		const F32 scale = (pointSize > 0.0f) ? (fontSize / pointSize) : 1.0f;
		const F32 lineHeight = font->GetLineHeight() * scale;
		const F32 HORIZONTAL_SCALE = scale * glyphWidthScale;

		const auto getLineStartX = [this, HORIZONTAL_SCALE, scaleX](USize startIndex) -> F32
		{
			if (horizontalAlignment == TextHorizontalAlignment::LEFT)
			{
				return -scaleX * 0.5f;
			}

			F32 lineWidth = 0.0f;
			while (startIndex < text.size())
			{
				const U32 codePoint = DecodeUTF8(text, startIndex);
				if (codePoint == U'\n')
				{
					break;
				}

				if (codePoint == U'\r')
				{
					continue;
				}

				if (const FontCharacterData* character = GetCharacter(codePoint))
				{
					lineWidth += character->advance * HORIZONTAL_SCALE;
				}
			}

			return horizontalAlignment == TextHorizontalAlignment::CENTER ? -lineWidth * 0.5f
																		  : scaleX * 0.5f - lineWidth;
		};
		F32 cursorX = getLineStartX(0);
		F32 baselineY = -scaleY * 0.5f + font->GetAscentLine() * scale;

		constexpr U32 TEXT_VERTEX_COUNT = 4;

		USize index = 0;
		while (index < text.size())
		{
			const U32 codePoint = DecodeUTF8(text, index);
			if (codePoint == U'\r')
			{
				continue;
			}

			if (codePoint == U'\n')
			{
				cursorX = getLineStartX(index);
				baselineY += lineHeight;
				continue;
			}

			const FontCharacterData* character = GetCharacter(codePoint);
			if (!character)
			{
				continue;
			}

			const F32 glyphWidth = character->width * HORIZONTAL_SCALE;
			const F32 glyphHeight = character->height * scale;
			if (glyphWidth > 0.0f && glyphHeight > 0.0f)
			{
				const F32 glyphX = cursorX + character->bearingX * HORIZONTAL_SCALE;
				const F32 glyphY = baselineY - character->bearingY * scale;

				const TextUIConstants constants{ .viewportSize = viewportSize,
												 .glyphRect = Vector4D<F32>{ glyphX, glyphY, glyphWidth, glyphHeight },
												 .glyphUV = Vector4D<F32>{ character->uvMin[0],
																		   character->uvMin[1],
																		   character->uvMax[0],
																		   character->uvMax[1] },
												 .textColor = color };

				const auto constantsResult = commandBuffer.SetGraphicsConstants(constants);
				if (!constantsResult)
				{
					LOG_ERROR("UI 텍스트 상수를 바인딩하지 못했습니다: {}", constantsResult.error());
					return;
				}

				commandBuffer.Draw(TEXT_VERTEX_COUNT);
			}

			cursorX += character->advance * HORIZONTAL_SCALE;
		}
	}
}
