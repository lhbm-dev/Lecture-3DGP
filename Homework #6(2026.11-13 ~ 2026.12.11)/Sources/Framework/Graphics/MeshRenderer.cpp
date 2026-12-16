/**
 * @file
 * @brief 월드 변환과 머티리얼을 사용해 메시 그리기 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "MeshRenderer.hpp"

#include "../Content/MaterialAsset.hpp"
#include "../Content/MeshAsset.hpp"
#include "../Content/TerrainAsset.hpp"
#include "../Content/TextureAsset.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"
#include "../Core/Types.hpp"

#include "../Math/BoundingBox.hpp"
#include "../Math/BoundingFrustum.hpp"

#include "../Actors/Actor.hpp"
#include "../Actors/Terrain.hpp"
#include "../Actors/Transform.hpp"
#include "../Actors/WorldBase.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUConstants.hpp"
#include "GPUMesh.hpp"
#include "RenderSubsystem.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 한 번의 메시 그리기에 바인딩할 GPU 텍스처 슬롯 배열.
		 */
		using TextureSlots = std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT>;

		/**
		 * @brief 머티리얼과 월드 변환을 적용해 지정한 메시를 그립니다.
		 * @param[in,out] commandBuffer 메시 그리기 명령을 기록할 버퍼
		 * @param[in] gpuMesh 그릴 메시의 정점과 인덱스 데이터
		 * @param[in] material 그리기에 사용할 파이프라인, 상수와 텍스처
		 * @param[in] color 머티리얼의 기본색에 곱할 색
		 * @param[in] objectConstants 월드 행렬, 텍스처 스크롤과 지형 격자 설정
		 * @param[in] tessellatedTerrain 높이 표본을 바인딩할 지형, 일반 메시를 그리면 널 값
		 */
		void DrawMesh(
			GPUCommandBuffer&      commandBuffer,
			const GPUMesh&         gpuMesh,
			const MaterialAsset&   material,
			const ColorRGBA<F32>&  color,
			const ObjectConstants& objectConstants,
			const TerrainAsset*    tessellatedTerrain)
		{
			if (material.GetTargetFormat() != commandBuffer.GetActiveTargetFormat())
			{
				LOG_ERROR("메시 머티리얼이 현재 렌더 타깃과 호환되지 않습니다.");
				return;
			}

			MaterialConstants constants{ .baseColor = material.GetBaseColor() * color,
										 .emissiveColor = material.GetEmissiveColor(),
										 .metallic = material.GetMetallic(),
										 .roughness = material.GetRoughness(),
										 .specularColor = material.GetSpecularColor() };

			static_assert(GPUCommandBuffer::TEXTURE_SLOT_COUNT == static_cast<U32>(MaterialTextureSlot::COUNT));
			TextureSlots            textures{};
			const MaterialTextures& materialTextures = material.GetTextures();
			for (U32 index = 0; index < textures.size(); ++index)
			{
				if (const TextureAsset* texture = materialTextures[index])
				{
					textures[index] = &texture->GetGPUTexture2D();
					constants.textureMask |= 1u << index;
				}
			}

			const auto bound = commandBuffer.SetGraphicsConstants(constants)
								   .and_then(
									   [&]()
									   {
										   return commandBuffer.BindTextures(textures);
									   })
								   .and_then(
									   [&]()
									   {
										   return commandBuffer.SetGraphicsConstants(objectConstants);
									   });
			if (!bound)
			{
				LOG_ERROR("메시 렌더링 상태를 바인딩하지 못했습니다: {}", bound.error());
				return;
			}

			if (tessellatedTerrain)
			{
				commandBuffer.BindTerrainHeights(tessellatedTerrain->GetHeightBuffer());
			}

			commandBuffer.SetGPUGraphicsPipeline(material.GetGPUGraphicsPipeline());
			commandBuffer.SetPrimitiveTopology(material.GetPrimitive());
			commandBuffer.SetVertexBuffer(0, gpuMesh.GetD3DVertexBufferView());
			commandBuffer.SetIndexBuffer(gpuMesh.GetD3DIndexBufferView());
			commandBuffer.DrawIndexedInstanced(gpuMesh.GetIndexCount(), 1);
		}
	}

	void MeshRenderer::OnRender(SystemContext& context)
	{
		if (!material)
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

		const GPUMesh*      gpuMesh = nullptr;
		const TerrainAsset* tessellatedTerrain = nullptr;
		if (mesh)
		{
			gpuMesh = &mesh->GetGPUMesh();
		}
		else if (const Terrain* terrain = owner->GetComponent<Terrain>(); terrain && terrain->IsValid())
		{
			const TerrainAsset* terrainAsset = terrain->GetTerrain();
			gpuMesh = &terrainAsset->GetGPUMesh();
			if (material->GetPrimitive() == D3D_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST)
			{
				tessellatedTerrain = terrainAsset;
				gpuMesh = &terrainAsset->GetPatchMesh();
			}
		}

		if (!gpuMesh)
		{
			return;
		}

		const WorldBase* world = owner->GetWorld();
		ASSERT_FMT(world, "World를 찾을 수 없습니다.");

		const Matrix4x4<F32>& worldMatrix = owner->GetTransform()->GetWorldMatrix();
		if (const BoundingFrustum* frustum = world->GetRenderFrustum(); mesh && frustum)
		{
			const BoundingBox LOCAL_BOUNDS(mesh->GetBoundsCenter(), mesh->GetBoundsExtents());
			if (frustum->IsOutside(LOCAL_BOUNDS.GetTransformed(worldMatrix)))
			{
				return;
			}
		}

		GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();
		ObjectConstants   objectConstants{ .world = worldMatrix,
										   .textureScrollBands = textureScrollBands,
										   .textureScrollOffset = textureScrollOffset };

		if (tessellatedTerrain)
		{
			objectConstants.terrainGrid = Vector4D<F32>{
				static_cast<F32>(tessellatedTerrain->GetWidth()),
				static_cast<F32>(tessellatedTerrain->GetHeight()),
				tessellatedTerrain->GetCellSize(),
				tessellatedTerrain->GetHeightScale() };
		}

		DrawMesh(commandBuffer, *gpuMesh, *material, color, objectConstants, tessellatedTerrain);
	}
}
