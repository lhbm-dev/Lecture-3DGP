/**
 * @file
 * @brief 비트맵 글꼴 기반 텍스트의 줄 배치, 정렬 및 화면 렌더링을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TextView.hpp"

#include <algorithm>
#include <cmath>

#include "../Actors/Transform.hpp"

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

	F32 TextView::MeasureTextWidth(std::string_view value, F32 targetFontSize) const noexcept
	{
		if (value.empty())
		{
			return 0.0f;
		}

		const F32 effectiveFontSize = targetFontSize > 0.0f ? targetFontSize : fontSize;
		const F32 pointSize = font ? font->GetPointSize() : 0.0f;
		const F32 scale = (pointSize > 0.0f) ? (effectiveFontSize / pointSize) : 1.0f;
		const F32 horizontalScale = scale * glyphWidthScale;
		const F32 fallbackAdvance = effectiveFontSize * 0.55f * glyphWidthScale;

		F32   maxWidth = 0.0f;
		F32   lineWidth = 0.0f;
		USize index = 0;
		while (index < value.size())
		{
			const U32 codePoint = DecodeUTF8(value, index);
			if (codePoint == U'\r')
			{
				continue;
			}

			if (codePoint == U'\n')
			{
				maxWidth = std::max(maxWidth, lineWidth);
				lineWidth = 0.0f;
				continue;
			}

			if (const FontCharacterData* character = GetCharacter(codePoint); character && character->advance > 0.0f)
			{
				lineWidth += character->advance * horizontalScale;
			}
			else
			{
				lineWidth += fallbackAdvance;
			}
		}

		return std::max(maxWidth, lineWidth);
	}

	bool TextView::CanRender() const noexcept
	{
		return texture != nullptr && font != nullptr && !text.empty();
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

	F32 TextView::ComputeLineStartX(USize startIndex, F32 horizontalScale, F32 scaleX) const noexcept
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
				lineWidth += character->advance * horizontalScale;
			}
		}

		return horizontalAlignment == TextHorizontalAlignment::CENTER ? -lineWidth * 0.5f : scaleX * 0.5f - lineWidth;
	}

	void TextView::OnRenderUI(SystemContext& context)
	{
		RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
		ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

		GPUCommandBuffer&   commandBuffer = renderSubsystem->GetGPUCommandBuffer();
		const Vector2D<F32> viewportSize = ResolveViewportSize(commandBuffer);
		ObjectConstants     objectConstants{ .world = GetTransform()->GetWorldMatrix() };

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

		const auto objectResult = commandBuffer.SetGraphicsConstants(objectConstants);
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

		const F32 pointSize = font->GetPointSize();
		const F32 scale = (pointSize > 0.0f) ? (fontSize / pointSize) : 1.0f;
		const F32 lineHeight = font->GetLineHeight() * scale;
		const F32 horizontalScale = scale * glyphWidthScale;

		F32 cursorX = ComputeLineStartX(0, horizontalScale, scaleX);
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
				cursorX = ComputeLineStartX(index, horizontalScale, scaleX);
				baselineY += lineHeight;
				continue;
			}

			const FontCharacterData* character = GetCharacter(codePoint);
			if (!character)
			{
				continue;
			}

			const F32 glyphWidth = character->width * horizontalScale;
			const F32 glyphHeight = character->height * scale;
			if (glyphWidth > 0.0f && glyphHeight > 0.0f)
			{
				const F32 glyphX = cursorX + character->bearingX * horizontalScale;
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

			cursorX += character->advance * horizontalScale;
		}
	}
}
