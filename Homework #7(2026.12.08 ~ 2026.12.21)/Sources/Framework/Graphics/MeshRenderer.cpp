/**
 * @file
 * @brief 월드 변환과 머티리얼을 사용해 메시 그리기 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "MeshRenderer.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "../Content/MaterialAsset.hpp"
#include "../Content/MeshAsset.hpp"
#include "../Content/TerrainAsset.hpp"
#include "../Content/TextureAsset.hpp"

#ifdef _DEBUG
	#include "../Content/AssetSubsystem.hpp"
#endif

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

#include "Camera.hpp"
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
		 * @brief LOD 경계에서 깜빡임을 줄이기 위해 단계 복귀에 적용하는 완충 비율.
		 */
		constexpr F32 LOD_HYSTERESIS_RATIO = 0.06f;

		/**
		 * @brief LOD 단계에 대응하는 디버그 틴트 색상을 반환합니다.
		 * @param[in] lodIndex 선택된 LOD 단계(0이 최고 상세)
		 * @return 단계별 디버그 틴트 색상
		 */
		[[nodiscard]] ColorRGBA<F32> GetLODDebugTint(I32 lodIndex) noexcept
		{
			if (lodIndex <= 0)
			{
				return ColorRGBA<F32>{ 0.45f, 1.0f, 0.45f, 1.0f };
			}

			if (lodIndex == 1)
			{
				return ColorRGBA<F32>{ 1.0f, 0.92f, 0.28f, 1.0f };
			}

			return ColorRGBA<F32>{ 1.0f, 0.36f, 0.28f, 1.0f };
		}

		/**
		 * @brief 머티리얼과 월드 변환을 적용해 지정한 메시를 그립니다.
		 * @param[in,out] commandBuffer 메시 그리기 명령을 기록할 버퍼
		 * @param[in] gpuMesh 그릴 메시의 정점과 인덱스 데이터
		 * @param[in] material 그리기에 사용할 파이프라인, 상수와 텍스처
		 * @param[in] color 머티리얼의 기본색에 곱할 색
		 * @param[in] objectConstants 월드 행렬, 텍스처 스크롤과 지형 격자 설정
		 * @param[in] tessellatedTerrain 높이 표본을 바인딩할 지형, 테셀레이션을 사용하지 않으면 널 값
		 * @param[in] terrainDecals 지형 표면에 합성할 누적 텍스처, 없으면 널 값
		 * @param[in] directionalShadowMap 지형에 적용할 주 방향광 깊이 텍스처, 없으면 널 값
		 */
		void DrawMesh(
			GPUCommandBuffer&            commandBuffer,
			const GPUMesh&               gpuMesh,
			const MaterialAsset&         material,
			const ColorRGBA<F32>&        color,
			const ObjectConstants&       objectConstants,
			const TerrainAsset*          tessellatedTerrain,
			const TerrainDecalResources* terrainDecals,
			const GPUTexture2D*          directionalShadowMap,
			[[maybe_unused]] bool        useTessellationWireframe)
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

			if (terrainDecals)
			{
				constants.textureMask |= 1u << GPUCommandBuffer::TEXTURE_SLOT_COUNT;
			}

			const auto bound = commandBuffer.SetGraphicsConstants(constants)
								   .and_then(
									   [&]()
									   {
										   return commandBuffer.BindTextures(textures, nullptr, terrainDecals, directionalShadowMap);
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

#ifdef _DEBUG
			const GPUGraphicsPipeline* activePipeline = &material.GetGPUGraphicsPipeline();
			if (useTessellationWireframe && material.GetDebugWireframePipeline())
			{
				activePipeline = material.GetDebugWireframePipeline();
			}

			commandBuffer.SetGPUGraphicsPipeline(*activePipeline);
#else
			commandBuffer.SetGPUGraphicsPipeline(material.GetGPUGraphicsPipeline());
#endif
			commandBuffer.SetPrimitiveTopology(material.GetPrimitive());
			commandBuffer.SetVertexBuffer(0, gpuMesh.GetD3DVertexBufferView());
			commandBuffer.SetIndexBuffer(gpuMesh.GetD3DIndexBufferView());
			commandBuffer.DrawIndexedInstanced(gpuMesh.GetIndexCount(), 1);
		}
	}

	void MeshRenderer::AddLODLevel(const MeshAsset* lodMesh, F32 maxScreenHeightRatio)
	{
		if (!lodMesh || !std::isfinite(maxScreenHeightRatio) || maxScreenHeightRatio <= 0.0f)
		{
			return;
		}

		lodLevels.push_back(MeshLODLevel{ .mesh = lodMesh, .maxScreenHeightRatio = maxScreenHeightRatio });
		std::ranges::sort(
			lodLevels,
			[](const MeshLODLevel& left, const MeshLODLevel& right) noexcept
			{
				return left.maxScreenHeightRatio > right.maxScreenHeightRatio;
			});
	}

	void MeshRenderer::ClearLODLevels() noexcept
	{
		lodLevels.clear();
		lastPerspectiveLodIndex = 0;
	}

	void MeshRenderer::SetTerrainDecalResources(const TerrainDecalResources* resources) noexcept
	{
		terrainDecalResources = resources;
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

		const WorldBase* world = owner->GetWorld();
		ASSERT_FMT(world, "World를 찾을 수 없습니다.");

		const Matrix4x4<F32>& worldMatrix = owner->GetTransform()->GetWorldMatrix();
		const GPUMesh*        gpuMesh = nullptr;
		const TerrainAsset*   terrainAsset = nullptr;
		const TerrainAsset*   tessellatedTerrain = nullptr;
		ColorRGBA<F32>        drawColor = color;

		if (mesh)
		{
#ifdef _DEBUG
			const Camera* debugCamera = world->GetRenderCamera();
			const bool    trackStats = !debugCamera || debugCamera->GetProjectionType() != CameraProjectionType::ORTHOGRAPHIC;
#endif
			const BoundingBox LOCAL_BOUNDS(mesh->GetBoundsCenter(), mesh->GetBoundsExtents());
			const BoundingBox WORLD_BOUNDS = LOCAL_BOUNDS.GetTransformed(worldMatrix);
			if (const BoundingFrustum* frustum = world->GetRenderFrustum(); frustum && frustum->IsOutside(WORLD_BOUNDS))
			{
#ifdef _DEBUG
				if (trackStats)
				{
					++debugRenderStats.frustumCulled;
				}
#endif
				return;
			}

			const MeshAsset* selectedMesh = mesh;
			I32              selectedLodIndex = 0;

			if (const Camera* camera = world->GetRenderCamera();
				camera && (!lodLevels.empty() || cullScreenHeightRatio > 0.0f))
			{
				const F32 worldRadius = WORLD_BOUNDS.GetExtents().GetMagnitude();
				if (camera->GetProjectionType() == CameraProjectionType::ORTHOGRAPHIC)
				{
					const F32 orthoSize = std::max(0.001f, camera->GetOrthoSize());
					const F32 screenHeightRatio = (worldRadius * 2.0f) / orthoSize;
					if (cullScreenHeightRatio > 0.0f && screenHeightRatio < cullScreenHeightRatio)
					{
						return;
					}

					if (!lodLevels.empty())
					{
						selectedLodIndex = static_cast<I32>(lodLevels.size());
						selectedMesh = lodLevels.back().mesh;
					}
				}
				else
				{
					const Vector3D<F32> cameraPosition = camera->GetTransform()->GetWorldPosition();
					const F32           distance = (WORLD_BOUNDS.GetCenter() - cameraPosition).GetMagnitude();
					const F32           halfFovRadians = camera->GetFieldOfView() * (std::numbers::pi_v<F32> / 360.0f);
					const F32           halfHeightAtDistance = distance * std::tan(halfFovRadians);
					const F32           screenHeightRatio =
						halfHeightAtDistance > 0.001f ? (worldRadius / halfHeightAtDistance) : 1.0f;

					if (cullScreenHeightRatio > 0.0f)
					{
						const F32 cullThreshold = lastPerspectiveLodIndex < 0
							? cullScreenHeightRatio * (1.0f + LOD_HYSTERESIS_RATIO)
							: cullScreenHeightRatio;
						if (screenHeightRatio < cullThreshold)
						{
							lastPerspectiveLodIndex = -1;
#ifdef _DEBUG
							if (trackStats)
							{
								++debugRenderStats.screenCulled;
							}
#endif
							return;
						}
					}

					for (USize index = 0; index < lodLevels.size(); ++index)
					{
						const I32 candidateLod = static_cast<I32>(index) + 1;
						const F32 baseThreshold = lodLevels[index].maxScreenHeightRatio;
						const F32 effectiveThreshold = lastPerspectiveLodIndex >= candidateLod
							? baseThreshold * (1.0f + LOD_HYSTERESIS_RATIO)
							: baseThreshold;
						if (screenHeightRatio < effectiveThreshold)
						{
							selectedLodIndex = candidateLod;
							selectedMesh = lodLevels[index].mesh;
						}
					}

					lastPerspectiveLodIndex = selectedLodIndex;
				}
			}

			gpuMesh = &selectedMesh->GetGPUMesh();
#ifdef _DEBUG
			if (trackStats)
			{
				++debugRenderStats.drawnMeshes;
				if (selectedLodIndex <= 0)
				{
					++debugRenderStats.lod0Count;
				}
				else if (selectedLodIndex == 1)
				{
					++debugRenderStats.lod1Count;
				}
				else
				{
					++debugRenderStats.lod2PlusCount;
				}
			}
#endif
			if (lodDebugColorEnabled && !lodLevels.empty())
			{
				drawColor = drawColor * GetLODDebugTint(selectedLodIndex);
			}
		}
		else if (const Terrain* terrain = owner->GetComponent<Terrain>(); terrain && terrain->IsValid())
		{
			terrainAsset = terrain->GetTerrain();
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

		GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();
		ObjectConstants   objectConstants{ .world = worldMatrix,
										   .textureScrollBands = textureScrollBands,
										   .textureScrollOffset = textureScrollOffset };

		if (terrainAsset)
		{
			objectConstants.terrainGrid = Vector4D<F32>{
				static_cast<F32>(terrainAsset->GetWidth()),
				static_cast<F32>(terrainAsset->GetHeight()),
				terrainAsset->GetCellSize(),
				terrainAsset->GetHeightScale() };
		}

		bool useTessellationWireframe = false;
#ifdef _DEBUG
		if (tessellationDebugEnabled)
		{
			objectConstants.tessellationFrustumScale = tessellationFrustumScale;
			const Camera* camera = world->GetRenderCamera();
			useTessellationWireframe = !camera || camera->GetProjectionType() != CameraProjectionType::ORTHOGRAPHIC;
		}
#endif

		DrawMesh(
			commandBuffer,
			*gpuMesh,
			*material,
			drawColor,
			objectConstants,
			tessellatedTerrain,
			terrainAsset ? terrainDecalResources : nullptr,
			terrainAsset ? renderSubsystem->GetDirectionalShadowMap() : nullptr,
			useTessellationWireframe);
	}

#ifdef _DEBUG
	void MeshRenderer::OnDrawGizmos(SystemContext& context)
	{
		if (!boundsGizmoEnabled || !mesh)
		{
			return;
		}

		const Actor* owner = GetOwner();
		if (!owner)
		{
			return;
		}

		const WorldBase* world = owner->GetWorld();
		if (!world)
		{
			return;
		}

		const BoundingBox localBounds(mesh->GetBoundsCenter(), mesh->GetBoundsExtents());
		const BoundingBox worldBounds = localBounds.GetTransformed(owner->GetTransform()->GetWorldMatrix());
		if (const BoundingFrustum* frustum = world->GetRenderFrustum(); frustum && frustum->IsOutside(worldBounds))
		{
			return;
		}

		if (!debugBoundsMaterial)
		{
			if (AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>())
			{
				debugBoundsMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/DebugCollider.tukmat");
			}
		}

		if (!debugBoundsMaterial)
		{
			return;
		}

		RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
		if (!renderSubsystem)
		{
			return;
		}

		static constexpr std::array<U32, 24> EDGE_INDICES{ 0, 1, 1, 2, 2, 3, 3, 0, 4, 5, 5, 6,
														   6, 7, 7, 4, 0, 4, 1, 5, 2, 6, 3, 7 };
		const auto                           corners = worldBounds.GetCorners();
		std::array<Vector3D<F32>, 24>        vertices{};
		for (USize index = 0; index < EDGE_INDICES.size(); ++index)
		{
			vertices[index] = corners[EDGE_INDICES[index]];
		}

		const ColorRGBA<F32> BOUNDS_GIZMO_COLOR{ 0.25f, 0.90f, 1.0f, 1.0f };
		DrawDebugLines(renderSubsystem->GetGPUCommandBuffer(), debugBoundsMaterial, BOUNDS_GIZMO_COLOR, vertices);
	}

	void MeshRenderer::DrawDebugLines(
		GPUCommandBuffer&              commandBuffer,
		const MaterialAsset*           debugMaterial,
		const ColorRGBA<F32>&          debugColor,
		std::span<const Vector3D<F32>> vertices)
	{
		/**
		 * @struct DebugLineConstants
		 * @brief 디버그 선분 렌더링에 사용하는 색상과 정점 위치 상수 데이터를 정의합니다.
		 */
		struct alignas(16) DebugLineConstants final
		{
			/**
			 * @brief 디버그 선분 렌더링에 적용할 색상.
			 */
			ColorRGBA<F32> color{};

			/**
			 * @brief 디버그 선분 정점 위치 배열.
			 */
			std::array<DirectX::XMFLOAT4, 192> positions{};
		};

		if (!debugMaterial || vertices.empty() ||
			debugMaterial->GetTargetFormat() != commandBuffer.GetActiveTargetFormat())
		{
			return;
		}

		ASSERT_FMT(vertices.size() <= 192, "디버그 선분 정점 수가 너무 많습니다.");
		ASSERT_FMT(vertices.size() % 2 == 0, "디버그 선분은 짝수 개의 정점이 필요합니다.");

		const ObjectConstants objectConstants{ .world = Matrix4x4<F32>::GetIdentity() };
		if (const auto result = commandBuffer.SetGraphicsConstants(objectConstants); !result)
		{
			LOG_ERROR("디버그 선분 변환을 업로드하지 못했습니다: {}", result.error());
			return;
		}

		commandBuffer.SetGPUGraphicsPipeline(debugMaterial->GetGPUGraphicsPipeline());
		commandBuffer.SetPrimitiveTopology(debugMaterial->GetPrimitive());

		DebugLineConstants constants{ .color = debugColor };
		for (USize index = 0; index < vertices.size(); ++index)
		{
			const auto& point = vertices[index];
			constants.positions[index] = DirectX::XMFLOAT4{ point.GetX(), point.GetY(), point.GetZ(), 1.0f };
		}

		if (const auto result = commandBuffer.SetGraphicsConstants(2, constants); !result)
		{
			LOG_ERROR("디버그 선분 정점을 업로드하지 못했습니다: {}", result.error());
			return;
		}

		commandBuffer.Draw(static_cast<U32>(vertices.size()));
	}
#endif
}
