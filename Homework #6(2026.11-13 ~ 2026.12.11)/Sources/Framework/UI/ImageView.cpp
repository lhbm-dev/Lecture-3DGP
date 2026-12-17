/**
 * @file
 * @brief 사용자 인터페이스 이미지의 텍스처와 색상을 화면에 렌더링하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ImageView.hpp"

#include "../Content/MaterialAsset.hpp"
#include "../Content/ShaderAsset.hpp"
#include "../Content/TextureAsset.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"
#include "../Core/Types.hpp"

#include "../Graphics/GPUCommandBuffer.hpp"
#include "../Graphics/GPUConstants.hpp"
#include "../Graphics/GPUDevice.hpp"
#include "../Graphics/GPUTarget.hpp"
#include "../Graphics/RenderSubsystem.hpp"

#include "../Actors/Actor.hpp"
#include "../Actors/Transform.hpp"

namespace TUK
{
	void ImageView::OnPostRender(SystemContext& context)
	{
		if (!texture || !material)
		{
			return;
		}

		RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
		ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

		GPUCommandBuffer&     commandBuffer = renderSubsystem->GetGPUCommandBuffer();
		const ObjectConstants objectConstants{ .world = GetTransform()->GetWorldMatrix() };
		const auto            objectResult = commandBuffer.SetGraphicsConstants(objectConstants);
		if (!objectResult)
		{
			LOG_ERROR("UI 이미지 변환을 바인딩하지 못했습니다: {}", objectResult.error());
			return;
		}

		const D3D12_VIEWPORT& viewport = commandBuffer.GetActiveViewport();
		const Vector2D<F32>   viewportSize = (viewport.Width > 0.0f && viewport.Height > 0.0f)
												 ? Vector2D<F32>{ viewport.Width, viewport.Height }
												 : Vector2D<F32>{ 1280.0f, 960.0f };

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

		/**
		 * @brief 이미지를 그리는 사각형의 정점 수.
		 */
		constexpr U32 IMAGE_VERTEX_COUNT = 4;
		commandBuffer.Draw(IMAGE_VERTEX_COUNT);
	}
}
