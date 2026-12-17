/**
 * @file
 * @brief 카메라를 둘러싼 하늘 배경의 큐브맵 렌더링 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "SkyboxRenderer.hpp"

#include "../Actors/Transform.hpp"

#include "../Content/CubemapAsset.hpp"
#include "../Content/MaterialAsset.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"
#include "../Core/Types.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUConstants.hpp"
#include "RenderSubsystem.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 스카이박스 그리기에 바인딩할 GPU 텍스처 슬롯 배열.
		 */
		using TextureSlots = std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT>;
	}

	void SkyboxRenderer::OnRender(SystemContext& context)
	{
		if (!cubemap || !material)
		{
			return;
		}

		RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
		ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

		const Quaternion<F32> worldToSky = Quaternion<F32>::Conjugate(GetTransform()->GetWorldRotation());
		const SkyboxConstants constants{
			.color = color,
			.worldToSkyRotation = { worldToSky.GetX(), worldToSky.GetY(), worldToSky.GetZ(), worldToSky.GetW() }
		};

		GPUCommandBuffer&     commandBuffer = renderSubsystem->GetGPUCommandBuffer();
		const GPUTexture2D&   texture = cubemap->GetGPUTexture2D();
		const auto            description = texture.GetD3DResource().GetDesc();

		D3D12_SHADER_RESOURCE_VIEW_DESC view{};
		view.Format = description.Format;
		view.ViewDimension = D3D12_SRV_DIMENSION_TEXTURECUBE;
		view.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
		view.TextureCube.MipLevels = description.MipLevels;

		const TextureSlots textures{ &texture };
		const auto         bound = commandBuffer.SetGraphicsConstants(constants).and_then(
			[&]()
			{
				return commandBuffer.BindTextures(textures, &view);
			});
		if (!bound)
		{
			LOG_ERROR("스카이박스 렌더링 상태를 바인딩하지 못했습니다: {}", bound.error());
			return;
		}

		commandBuffer.SetGPUGraphicsPipeline(material->GetGPUGraphicsPipeline());
		commandBuffer.SetPrimitiveTopology(material->GetPrimitive());

		constexpr U32 FULLSCREEN_VERTEX_COUNT = 3;
		commandBuffer.Draw(FULLSCREEN_VERTEX_COUNT);
	}
}
