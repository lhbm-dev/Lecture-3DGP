/**
 * @file
 * @brief 사용자 인터페이스 이미지의 텍스처와 색상을 화면에 렌더링하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ImageView.hpp"

#include "../Content/MaterialAsset.hpp"
#include "../Content/TextureAsset.hpp"

#include "../Core/Logger.hpp"
#include "../Core/Types.hpp"

#include "../Graphics/GPUCommandBuffer.hpp"
#include "../Graphics/GPUConstants.hpp"

namespace TUK
{
	bool ImageView::CanRender() const noexcept
	{
		return texture != nullptr;
	}

	void ImageView::OnRenderUI(
		[[maybe_unused]] SystemContext& context,
		GPUCommandBuffer& commandBuffer,
		const Vector2D<F32>& viewportSize)
	{
		const ImageUIConstants constants{ .viewportSize = viewportSize, .color = color };
		const auto             constantsResult = commandBuffer.SetGraphicsConstants(constants);
		if (!constantsResult)
		{
			LOG_ERROR("UI 뷰포트 상수를 바인딩하지 못했습니다: {}", constantsResult.error());
			return;
		}

		const std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> textures{
			&texture->GetGPUTexture2D()
		};
		const auto texturesResult = commandBuffer.BindTextures(textures);
		if (!texturesResult)
		{
			LOG_ERROR("UI 이미지 텍스처를 바인딩하지 못했습니다: {}", texturesResult.error());
			return;
		}

		commandBuffer.SetGPUGraphicsPipeline(material->GetGPUGraphicsPipeline());
		commandBuffer.SetPrimitiveTopology(material->GetPrimitive());

		constexpr U32 IMAGE_VERTEX_COUNT = 4;
		commandBuffer.Draw(IMAGE_VERTEX_COUNT);
	}
}
