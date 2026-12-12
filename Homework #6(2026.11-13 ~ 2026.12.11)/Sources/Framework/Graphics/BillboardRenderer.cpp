#include "Precompiled.hpp"
#include "BillboardRenderer.hpp"

#include <array>

#include "../Content/MaterialAsset.hpp"
#include "../Content/TextureAsset.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Engine.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"
#include "../Core/Types.hpp"

#include "../Objects/Entity.hpp"
#include "../Objects/Transform.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUConstants.hpp"
#include "RenderSubsystem.hpp"

namespace TUK
{
	namespace
	{
		using TextureSlots = std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT>;
	}

	void BillboardRenderer::OnRender(SystemContext& systemContext)
	{
		if (!material || !texture)
		{
			return;
		}

		const Matrix4x4<F32>& worldMatrix = GetTransform()->GetWorldMatrix();

		RenderSubsystem* renderSubsystem = systemContext.GetEngineSubsystem<RenderSubsystem>();
		ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

		GPUCommandBuffer&        commandBuffer = renderSubsystem->GetCommandBuffer();
		const ObjectConstants    objectConstants{ .world = worldMatrix };
		const BillboardConstants constants{ .size = size,
											.frameIndex = frameIndex,
											.columns = columns,
											.rows = rows,
											.padding = Vector3D<F32>{},
											.color = color };
		const TextureSlots       textures{ &texture->GetTexture() };

		const auto bound = commandBuffer.SetGraphicsConstants(objectConstants)
							   .and_then(
								   [&]()
		{
			return commandBuffer.SetGraphicsConstants(constants);
		})
							   .and_then([&]()
		{
			return commandBuffer.BindTextures(textures);
		});
		if (!bound)
		{
			LOG_ERROR("빌보드 렌더링 상태를 바인딩하지 못했습니다: {}", bound.error());
			return;
		}

		commandBuffer.SetGPUGraphicsPipeline(material->GetGraphicsPipeline());
		commandBuffer.SetPrimitiveTopology(material->GetPrimitive());

		constexpr U32 POINT_VERTEX_COUNT = 1;
		commandBuffer.Draw(POINT_VERTEX_COUNT);
	}
}
