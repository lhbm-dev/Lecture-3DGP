/**
 * @file
 * @brief 카메라 정면을 향하는 사각형에 텍스처 또는 스프라이트 시트 프레임을 렌더링하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "BillboardRenderer.hpp"

#include <array>
#include <cmath>

#include "../Content/MaterialAsset.hpp"
#include "../Content/TextureAsset.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Engine.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"
#include "../Core/Types.hpp"

#include "../Math/BoundingBox.hpp"
#include "../Math/BoundingFrustum.hpp"
#include "../Math/Vector3D.hpp"
#include "../Math/Vector4D.hpp"

#include "../Actors/Actor.hpp"
#include "../Actors/Transform.hpp"
#include "../Actors/WorldBase.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUConstants.hpp"
#include "RenderSubsystem.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 빌보드 그리기에 바인딩할 GPU 텍스처 슬롯 배열.
		 */
		using TextureSlots = std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT>;
	}

	void BillboardRenderer::OnRender(SystemContext& context)
	{
		if (!material || !texture)
		{
			return;
		}

		RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
		if (!renderSubsystem)
		{
			return;
		}

		const Actor* owner = GetOwner();
		ASSERT_FMT(owner, "렌더러의 소유 액터를 찾을 수 없습니다.");

		const WorldBase* world = owner->GetWorld();
		ASSERT_FMT(world, "World를 찾을 수 없습니다.");

		const Matrix4x4<F32>& worldMatrix = owner->GetTransform()->GetWorldMatrix();
		if (const BoundingFrustum* frustum = world->GetRenderFrustum())
		{
			const Vector4D<F32> CENTER_ROW = worldMatrix.GetRow(3);
			const Vector3D<F32> CENTER{ CENTER_ROW.GetX(), CENTER_ROW.GetY(), CENTER_ROW.GetZ() };
			const F32           RADIUS = std::hypot(size.GetX() * 0.5f, size.GetY() * 0.5f);
			const BoundingBox   BOUNDS(CENTER, Vector3D<F32>{ RADIUS });
			if (frustum->IsOutside(BOUNDS))
			{
				return;
			}
		}

		GPUCommandBuffer&        commandBuffer = renderSubsystem->GetGPUCommandBuffer();
		const ObjectConstants    objectConstants{ .world = worldMatrix };
		const BillboardConstants constants{ .size = size,
											.frameIndex = frameIndex,
											.columns = columns,
											.rows = rows,
											.padding = Vector3D<F32>{},
											.color = color };
		const TextureSlots       textures{ &texture->GetGPUTexture2D() };

		const auto bound = commandBuffer.SetGraphicsConstants(objectConstants)
							   .and_then(
								   [&]()
								   {
									   return commandBuffer.SetGraphicsConstants(constants);
								   })
							   .and_then(
								   [&]()
								   {
									   return commandBuffer.BindTextures(textures);
								   });
		if (!bound)
		{
			LOG_ERROR("빌보드 렌더링 상태를 바인딩하지 못했습니다: {}", bound.error());
			return;
		}

		commandBuffer.SetGPUGraphicsPipeline(material->GetGPUGraphicsPipeline());
		commandBuffer.SetPrimitiveTopology(material->GetPrimitive());

		constexpr U32 POINT_VERTEX_COUNT = 1;
		commandBuffer.Draw(POINT_VERTEX_COUNT);
	}
}
