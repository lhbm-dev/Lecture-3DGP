/**
 * @file
 * @brief UTF-8 디코딩, 줄 정렬 계산과 글리프별 텍스트 그리기 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TextView.hpp"

#include "../Core/Common.hpp"

#include "../Graphics/GPUCommandBuffer.hpp"
#include "../Graphics/GPUConstants.hpp"

#include "../Objects/GameObject.hpp"
#include "../Objects/Transform.hpp"

#include "../Resources/BitmapFontAsset.hpp"
#include "../Resources/MaterialAsset.hpp"
#include "../Resources/TextureAsset.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief UTF-8 바이트 시퀀스에서 다음 유니코드 코드 포인트를 해독하고 인덱스를 전진시킵니다.
		 * @param[in] text 해독할 UTF-8 문자열 뷰
		 * @param[in,out] index 현재 읽기 위치, 해독한 바이트 수만큼 증가
		 * @return 해독된 유니코드 코드 포인트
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

	void TextView::OnPostRender(GPUCommandBuffer& commandBuffer)
	{
		if (!texture || !font || !material || text.empty())
		{
			return;
		}

		const Transform* transform = GetOwner()->GetComponent<Transform>();
		if (!transform)
		{
			LOG_ERROR("UI 텍스트 엔티티에 Transform 컴포넌트가 필요합니다.");
			return;
		}

		ObjectConstants objectConstants{ .world = transform->GetWorldMatrix() };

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

		if (auto result = commandBuffer.SetGraphicsConstants(objectConstants); !result)
		{
			LOG_ERROR("UI 텍스트 변환을 바인딩하지 못했습니다: {}", result.error());
			return;
		}

		const std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> textures{ &texture->GetTexture() };
		if (auto result = commandBuffer.BindTextures(textures); !result)
		{
			LOG_ERROR("UI 텍스트 텍스처를 바인딩하지 못했습니다: {}", result.error());
			return;
		}

		commandBuffer.SetGPUGraphicsPipelineState(material->GetGraphicsPipelineState());
		commandBuffer.SetPrimitiveTopology(material->GetPrimitive());

		const D3D12_VIEWPORT& viewport = commandBuffer.GetActiveViewport();
		const Vector2D<F32>   viewportSize = (viewport.Width > 0.0f && viewport.Height > 0.0f)
												 ? Vector2D<F32>{ viewport.Width, viewport.Height }
												 : Vector2D<F32>{ 1280.0f, 960.0f };

		const F32 pointSize = font->GetPointSize();
		const F32 scale = (pointSize > 0.0f) ? (fontSize / pointSize) : 1.0f;
		const F32 lineHeight = font->GetLineHeight() * scale;

		const auto getLineStartX = [this, scale, scaleX](USize startIndex) -> F32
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
					lineWidth += character->advance * scale;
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

			const F32 glyphWidth = character->width * scale;
			const F32 glyphHeight = character->height * scale;
			if (glyphWidth > 0.0f && glyphHeight > 0.0f)
			{
				const F32 glyphX = cursorX + character->bearingX * scale;
				const F32 glyphY = baselineY - character->bearingY * scale;

				const TextUIConstants constants{ .viewportSize = viewportSize,
												 .glyphRect = Vector4D<F32>{ glyphX, glyphY, glyphWidth, glyphHeight },
												 .glyphUV = Vector4D<F32>{ character->uvMin[0],
																		   character->uvMin[1],
																		   character->uvMax[0],
																		   character->uvMax[1] },
												 .textColor = color };

				if (auto result = commandBuffer.SetGraphicsConstants(constants); !result)
				{
					LOG_ERROR("UI 텍스트 상수를 바인딩하지 못했습니다: {}", result.error());
					return;
				}

				commandBuffer.Draw(TEXT_VERTEX_COUNT);
			}

			cursorX += character->advance * scale;
		}
	}
}
