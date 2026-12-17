/**
 * @file
 * @brief 지형 표면에 데칼을 투영하고 타일 텍스처로 합성하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "DecalProjector.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

#include "../Actors/Actor.hpp"
#include "../Actors/Terrain.hpp"
#include "../Actors/Transform.hpp"

#include "../Content/AssetSubsystem.hpp"
#include "../Content/MaterialAsset.hpp"
#include "../Content/MeshAsset.hpp"
#include "../Content/ShaderAsset.hpp"
#include "../Content/TextureAsset.hpp"

#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"

#include "../Math/BoundingBox.hpp"
#include "../Math/Mathf.hpp"
#include "../Math/Vector2D.hpp"

#include "../Physics/PhysicsTypes.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUConstants.hpp"
#include "GPUDevice.hpp"
#include "GPUMesh.hpp"
#include "MeshRenderer.hpp"
#include "RenderSubsystem.hpp"

namespace TUK
{
	namespace
	{
		constexpr U32         TILE_SIZE = 128;
		constexpr U32         TILE_GUTTER = 1;
		constexpr U32         STORED_TILE_SIZE = TILE_SIZE + 2 * TILE_GUTTER;
		constexpr U32         DECAL_TEXTURE_SIZE = TILE_SIZE * TerrainDecalResources::TILES_PER_AXIS;
		constexpr DXGI_FORMAT DECAL_TARGET_FORMAT = DXGI_FORMAT_R8G8B8A8_UNORM;
		constexpr U32         MESH_DECAL_ROOT_SLOT = 2;

		/**
		 * @struct MeshSurfaceHit
		 * @brief 광선과 교차한 가장 가까운 메시 표면 정보를 정의합니다.
		 */
		struct MeshSurfaceHit final
		{
			/**
			 * @brief 교차한 메시를 소유한 액터.
			 */
			Actor* actor = nullptr;

			/**
			 * @brief 교차 지점의 메시 로컬 좌표.
			 */
			Vector3D<F32> point{};

			/**
			 * @brief 광선 시작점을 향하는 메시 로컬 표면 법선.
			 */
			Vector3D<F32> normal{};

			/**
			 * @brief 광선 시작점에서 교차 지점까지의 월드 거리.
			 */
			F32 distance = std::numeric_limits<F32>::max();
		};

		/**
		 * @brief 지정한 메시의 광선 교차를 검사해 가장 가까운 교차 결과를 갱신합니다.
		 * @param[in,out] actor 메시를 소유한 액터
		 * @param[in] mesh 검사할 메시
		 * @param[in] ray 정규화된 월드 공간 광선
		 * @param[in,out] nearest 지금까지 찾은 가장 가까운 교차 결과
		 */
		void FindMeshHit(Actor* actor, const MeshAsset* mesh, const Ray& ray, MeshSurfaceHit& nearest)
		{
			const Transform*    transform = actor->GetTransform();
			const Vector3D<F32> origin = transform->InverseTransformPoint(ray.origin);
			const Vector3D<F32> direction = transform->InverseTransformPoint(ray.origin + ray.direction) - origin;
			const F32           directionLength = direction.GetMagnitude();
			if (directionLength <= 1.0e-6f)
			{
				return;
			}

			const Vector3D<F32> unitDirection = direction / directionLength;
			const BoundingBox   bounds(mesh->GetBoundsCenter(), mesh->GetBoundsExtents());
			F32                 boundsDistance = 0.0f;
			if (!bounds.Intersects(origin, unitDirection, boundsDistance))
			{
				return;
			}

			const auto positions = mesh->GetPositions();
			const auto indices = mesh->GetIndices();

			for (USize index = 0; index + 2 < indices.size(); index += 3)
			{
				const Vector3D<F32>& a = positions[indices[index]];
				const Vector3D<F32>& b = positions[indices[index + 1]];
				const Vector3D<F32>& c = positions[indices[index + 2]];
				F32                  distance = 0.0f;

				const bool intersects = DirectX::TriangleTests::Intersects(
					Vector3D<F32>::Load(origin),
					Vector3D<F32>::Load(unitDirection),
					Vector3D<F32>::Load(a),
					Vector3D<F32>::Load(b),
					Vector3D<F32>::Load(c),
					distance);
				if (!intersects || distance / directionLength >= nearest.distance)
				{
					continue;
				}

				Vector3D<F32> normal = Vector3D<F32>::Cross(b - a, c - a).GetNormalized();
				if (normal.Dot(unitDirection) > 0.0f)
				{
					normal = -normal;
				}

				nearest = { actor, origin + unitDirection * distance, normal, distance / directionLength };
			}
		}

		/**
		 * @brief 액터와 하위 계층에서 실제 메시 표면의 가장 가까운 교차점을 찾습니다.
		 * @param[in,out] actor 조사할 계층의 루트
		 * @param[in] ray 정규화된 월드 공간 광선
		 * @param[in,out] nearest 현재 가장 가까운 교차 결과
		 */
		void FindSurfaceHit(Actor* actor, const Ray& ray, MeshSurfaceHit& nearest)
		{
			if (!actor->IsEnabled() || actor->IsDestroyed())
			{
				return;
			}

			const MeshRenderer* renderer = actor->GetComponent<MeshRenderer>();
			if (renderer && renderer->IsEnabled() && renderer->GetMesh() && renderer->GetMaterial())
			{
				FindMeshHit(actor, renderer->GetMesh(), ray, nearest);
			}

			for (Transform* child : actor->GetTransform()->GetChildren())
			{
				FindSurfaceHit(child->GetOwner(), ray, nearest);
			}
		}

		/**
		 * @brief 지정한 축에서 자국과 여백을 포함한 타일이 분리돼 있는지 판정합니다.
		 * @param[in] axis 검사할 자국 변의 수직 방향
		 * @param[in] offset 자국 중심에서 타일 중심까지의 거리
		 * @param[in] halfRight 자국 전체 폭의 절반을 나타내는 벡터
		 * @param[in] halfForward 자국 전체 길이의 절반을 나타내는 벡터
		 * @return 지정한 축에서 두 영역이 겹치지 않으면 참
		 */
		[[nodiscard]] bool IsSeparated(
			const Vector2D<F32>& axis,
			const Vector2D<F32>& offset,
			const Vector2D<F32>& halfRight,
			const Vector2D<F32>& halfForward) noexcept
		{
			const F32 tileRadius = (std::abs(axis.GetX()) + std::abs(axis.GetY())) * (STORED_TILE_SIZE * 0.5f);
			const F32 markRadius = std::abs(axis.Dot(halfRight)) + std::abs(axis.Dot(halfForward));
			return std::abs(axis.Dot(offset)) > tileRadius + markRadius;
		}
	}

	void DecalProjector::Project(const TextureAsset* texture, const Vector3D<F32>& center, F32 size)
	{
		const Terrain* terrain = GetOwner()->GetComponent<Terrain>();
		if (!texture || !terrain || size <= 0.0f)
		{
			return;
		}

		AddDecal(
			texture,
			*terrain,
			GetTransform()->InverseTransformPoint(center),
			Vector3D<F32>::GetRight() * size,
			Vector3D<F32>::GetForward() * size);
	}

	void DecalProjector::Project(
		const TextureAsset* texture,
		const Vector3D<F32>& center,
		const Vector3D<F32>& direction,
		F32 width,
		F32 length)
	{
		const Terrain* terrain = GetOwner()->GetComponent<Terrain>();
		if (!texture || !terrain || width <= 0.0f || length <= 0.0f)
		{
			return;
		}

		const Transform*    transform = GetTransform();
		const Vector3D<F32> right = Vector3D<F32>::Cross(Vector3D<F32>::GetUp(), direction);
		const Vector3D<F32> localCenter = transform->InverseTransformPoint(center);
		const Vector3D<F32> localRight = transform->InverseTransformPoint(center + right * width) - localCenter;
		const Vector3D<F32> localForward = transform->InverseTransformPoint(center + direction * length) - localCenter;
		AddDecal(texture, *terrain, localCenter, localRight, localForward);
	}

	void DecalProjector::OnStart(SystemContext& context)
	{
		if (!GetOwner()->GetComponent<Terrain>())
		{
			return;
		}

		const RenderSubsystem* render = context.GetEngineSubsystem<RenderSubsystem>();
		if (!render)
		{
			return;
		}

		const GPUDevice& device = render->GetGPUDevice();
		auto             buffer = device.CreateBuffer(
			D3D12_HEAP_TYPE_UPLOAD,
			sizeof(tileLookup),
			D3D12_RESOURCE_STATE_GENERIC_READ);
		if (!buffer)
		{
			LOG_ERROR("지형 데칼 타일 조회 버퍼를 생성하지 못했습니다: {}", buffer.error());
			return;
		}

		lookupBuffer.emplace(std::move(*buffer));
		decalResources.tileLookup = &*lookupBuffer;
	}

	void DecalProjector::OnPreRender(SystemContext& context)
	{
		if (!material || !lookupBuffer)
		{
			return;
		}

		MeshRenderer* terrainRenderer = GetOwner()->GetComponent<MeshRenderer>();
		if (!terrainRenderer)
		{
			return;
		}

		terrainRenderer->SetTerrainDecalResources(initializedTileCount ? &decalResources : nullptr);
		if (pendingTileIndices.empty())
		{
			return;
		}

		RenderSubsystem* render = context.GetEngineSubsystem<RenderSubsystem>();
		if (!render)
		{
			return;
		}

		const GPUDevice& device = render->GetGPUDevice();
		if (!AssignPendingTiles(device))
		{
			return;
		}

		drawVertices.clear();
		std::array<bool, TerrainDecalResources::MAX_GROUPS> dirtyGroups{};
		for (U32 tile : pendingTileIndices)
		{
			const auto& vertices = pendingTiles[tile].vertices;
			drawVertices.insert(drawVertices.end(), vertices.begin(), vertices.end());
			dirtyGroups[(tileLookup[tile] - 1) / TerrainDecalResources::TILES_PER_GROUP] = true;
		}

		const U64 byteCount = drawVertices.size() * sizeof(MeshVertex);
		if (!vertexBuffer || vertexBuffer->GetSizeInBytes() < byteCount)
		{
			constexpr U64 MIN_BUFFER_SIZE = 64 * 1024;
			const U64     bufferSize = (std::max)(MIN_BUFFER_SIZE, byteCount);
			auto          buffer = device.CreateBuffer(
				D3D12_HEAP_TYPE_UPLOAD,
				bufferSize,
				D3D12_RESOURCE_STATE_GENERIC_READ);
			if (!buffer)
			{
				LOG_ERROR("지형 데칼 정점 버퍼를 생성하지 못했습니다: {}", buffer.error());
				return;
			}

			vertexBuffer.emplace(std::move(*buffer));
		}

		const std::span<const U8> bytes(
			reinterpret_cast<const U8*>(drawVertices.data()),
			static_cast<USize>(byteCount));
		const auto uploaded = vertexBuffer->Write(bytes);
		if (!uploaded)
		{
			LOG_ERROR("새 지형 데칼 정점을 업로드하지 못했습니다: {}", uploaded.error());
			return;
		}

		if (allocatedTileCount != initializedTileCount)
		{
			const std::span<const U8> entries(reinterpret_cast<const U8*>(tileLookup.data()), sizeof(tileLookup));
			const auto                lookupUploaded = lookupBuffer->Write(entries);
			if (!lookupUploaded)
			{
				LOG_ERROR("지형 데칼 타일 조회표를 업로드하지 못했습니다: {}", lookupUploaded.error());
				return;
			}
		}

		GPUCommandBuffer&              commands = render->GetGPUCommandBuffer();
		ID3D12GraphicsCommandList&     list = commands.GetD3DCommandList();
		const UINT                     rtvStride =
			device.GetD3DDevice().GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
		const D3D12_VIEWPORT           viewport{ 0.0f, 0.0f, STORED_TILE_SIZE, STORED_TILE_SIZE, 0.0f, 1.0f };
		const D3D12_RECT               scissor{ 0, 0, STORED_TILE_SIZE, STORED_TILE_SIZE };
		const D3D12_VERTEX_BUFFER_VIEW vertexView{
			.BufferLocation = vertexBuffer->GetGPUVirtualAddress(),
			.SizeInBytes = static_cast<U32>(byteCount),
			.StrideInBytes = static_cast<U32>(sizeof(MeshVertex))
		};

		for (U32 group = 0; group < dirtyGroups.size(); ++group)
		{
			if (dirtyGroups[group])
			{
				commands.Transition(
					tileGroups[group]->texture,
					D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
					D3D12_RESOURCE_STATE_RENDER_TARGET);
			}
		}

		list.RSSetViewports(1, &viewport);
		list.RSSetScissorRects(1, &scissor);
		commands.SetGPUGraphicsPipeline(material->GetGPUGraphicsPipeline());
		commands.SetPrimitiveTopology(material->GetPrimitive());
		commands.SetVertexBuffer(0, vertexView);

		U32                 firstVertex = 0;
		const TextureAsset* boundTexture = nullptr;
		for (U32 tile : pendingTileIndices)
		{
			const U32 layerIndex = tileLookup[tile] - 1;
			const U32 group = layerIndex / TerrainDecalResources::TILES_PER_GROUP;
			const U32 layer = layerIndex % TerrainDecalResources::TILES_PER_GROUP;
			auto      rtv = tileGroups[group]->renderTargets->GetCPUDescriptorHandleForHeapStart();
			rtv.ptr += static_cast<USize>(layer) * rtvStride;

			list.OMSetRenderTargets(1, &rtv, FALSE, nullptr);
			if (layerIndex >= initializedTileCount)
			{
				constexpr F32 CLEAR_COLOR[4]{};
				list.ClearRenderTargetView(rtv, CLEAR_COLOR, 0, nullptr);
			}

			PendingTile& pendingTile = pendingTiles[tile];
			for (const PendingBatch& batch : pendingTile.batches)
			{
				if (batch.texture != boundTexture)
				{
					const std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> textures{
						&batch.texture->GetGPUTexture2D()
					};
					const auto bound = commands.BindTextures(textures);
					if (!bound)
					{
						LOG_ERROR("지형 데칼 텍스처를 바인딩하지 못했습니다: {}", bound.error());
						firstVertex += batch.vertexCount;
						continue;
					}

					boundTexture = batch.texture;
				}

				commands.Draw(batch.vertexCount, firstVertex);
				firstVertex += batch.vertexCount;
			}

			pendingTile.vertices.clear();
			pendingTile.batches.clear();
		}

		commands.RestoreGPUTarget();
		for (U32 group = 0; group < dirtyGroups.size(); ++group)
		{
			if (dirtyGroups[group])
			{
				commands.Transition(
					tileGroups[group]->texture,
					D3D12_RESOURCE_STATE_RENDER_TARGET,
					D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
			}
		}

		initializedTileCount = allocatedTileCount;
		const U32 groupCount =
			(initializedTileCount + TerrainDecalResources::TILES_PER_GROUP - 1) / TerrainDecalResources::TILES_PER_GROUP;
		decalResources.tileGroups = std::span(groupTextures.data(), groupCount);
		pendingTileIndices.clear();
		terrainRenderer->SetTerrainDecalResources(&decalResources);
	}

	void DecalProjector::OnDisable(SystemContext&)
	{
		if (MeshRenderer* terrainRenderer = GetOwner()->GetComponent<MeshRenderer>())
		{
			terrainRenderer->SetTerrainDecalResources(nullptr);
		}
	}

	void DecalProjector::AddDecal(
		const TextureAsset* texture,
		const Terrain& terrain,
		const Vector3D<F32>& center,
		const Vector3D<F32>& localRight,
		const Vector3D<F32>& localForward)
	{
		if (!texture || !material || !lookupBuffer || !terrain.ContainsLocalPosition(center.GetX(), center.GetZ()))
		{
			return;
		}

		const F32           width = terrain.GetLocalWidth();
		const F32           depth = terrain.GetLocalDepth();
		const Vector2D<F32> texelCenter{
			(center.GetX() / width + 0.5f) * DECAL_TEXTURE_SIZE,
			(center.GetZ() / depth + 0.5f) * DECAL_TEXTURE_SIZE
		};
		const Vector2D<F32> halfRight{
			localRight.GetX() / width * (DECAL_TEXTURE_SIZE * 0.5f),
			localRight.GetZ() / depth * (DECAL_TEXTURE_SIZE * 0.5f)
		};
		const Vector2D<F32> halfForward{
			localForward.GetX() / width * (DECAL_TEXTURE_SIZE * 0.5f),
			localForward.GetZ() / depth * (DECAL_TEXTURE_SIZE * 0.5f)
		};
		const F32           radiusX = std::abs(halfRight.GetX()) + std::abs(halfForward.GetX()) + TILE_GUTTER;
		const F32           radiusZ = std::abs(halfRight.GetY()) + std::abs(halfForward.GetY()) + TILE_GUTTER;
		const Vector2D<F32> rightNormal{ -halfRight.GetY(), halfRight.GetX() };
		const Vector2D<F32> forwardNormal{ -halfForward.GetY(), halfForward.GetX() };
		const auto          tileAt =
			[](F32 texel)
			{
				constexpr I32 LAST = TerrainDecalResources::TILES_PER_AXIS - 1;
				return static_cast<U32>(std::clamp(static_cast<I32>(std::floor(texel / TILE_SIZE)), 0, LAST));
			};
		const U32 firstX = tileAt(texelCenter.GetX() - radiusX);
		const U32 lastX = tileAt(texelCenter.GetX() + radiusX);
		const U32 firstZ = tileAt(texelCenter.GetY() - radiusZ);
		const U32 lastZ = tileAt(texelCenter.GetY() + radiusZ);

		for (U32 z = firstZ; z <= lastZ; ++z)
		{
			for (U32 x = firstX; x <= lastX; ++x)
			{
				const Vector2D<F32> origin{ static_cast<F32>(x * TILE_SIZE), static_cast<F32>(z * TILE_SIZE) };
				const Vector2D<F32> offset = origin + Vector2D<F32>{ TILE_SIZE * 0.5f, TILE_SIZE * 0.5f } - texelCenter;
				if (IsSeparated(rightNormal, offset, halfRight, halfForward) ||
					IsSeparated(forwardNormal, offset, halfRight, halfForward))
				{
					continue;
				}

				const U32    tile = z * TerrainDecalResources::TILES_PER_AXIS + x;
				PendingTile& pendingTile = pendingTiles[tile];
				if (pendingTile.vertices.empty())
				{
					pendingTileIndices.push_back(tile);
				}

				// 인접 타일의 여백에도 같은 전역 텍셀 위치로 자국을 그립니다.
				std::array<MeshVertex, 4> corners{};
				const Vector2D<F32>       tileCenter =
					texelCenter - origin + Vector2D<F32>{ TILE_GUTTER, TILE_GUTTER };
				for (U32 index = 0; index < corners.size(); ++index)
				{
					const F32           u = static_cast<F32>(index % 2);
					const F32           v = static_cast<F32>(index / 2);
					const Vector2D<F32> corner = tileCenter + halfRight * (2.0f * u - 1.0f) +
												 halfForward * (1.0f - 2.0f * v);
					const Vector2D<F32> normalized = corner / static_cast<F32>(STORED_TILE_SIZE);
					corners[index] = {
						.position = Vector3D<F32>{ normalized.GetX(), normalized.GetY(), 0.0f },
						.normal = Vector3D<F32>{},
						.color = ColorRGBA<F32>::GetWhite(),
						.textureCoordinate = Vector2D<F32>{ u, v }
					};
				}

				constexpr U32 QUAD_VERTEX_COUNT = 6;
				pendingTile.vertices.insert(
					pendingTile.vertices.end(),
					{ corners[0], corners[1], corners[2], corners[2], corners[1], corners[3] });
				if (!pendingTile.batches.empty() && pendingTile.batches.back().texture == texture)
				{
					pendingTile.batches.back().vertexCount += QUAD_VERTEX_COUNT;
				}
				else
				{
					pendingTile.batches.push_back({ .texture = texture, .vertexCount = QUAD_VERTEX_COUNT });
				}
			}
		}
	}

	bool DecalProjector::AssignPendingTiles(const GPUDevice& device)
	{
		for (U32 tile : pendingTileIndices)
		{
			if (tileLookup[tile] != 0)
			{
				continue;
			}

			const U32 group = allocatedTileCount / TerrainDecalResources::TILES_PER_GROUP;
			if (!tileGroups[group] && !CreateTileGroup(device, group))
			{
				return false;
			}

			tileLookup[tile] = ++allocatedTileCount;
		}

		return true;
	}

	bool DecalProjector::CreateTileGroup(const GPUDevice& device, U32 group)
	{
		ID3D12Device&                 d3dDevice = device.GetD3DDevice();
		const CD3DX12_HEAP_PROPERTIES heapProperties(D3D12_HEAP_TYPE_DEFAULT);
		const auto                    description = CD3DX12_RESOURCE_DESC::Tex2D(
			DECAL_TARGET_FORMAT,
			STORED_TILE_SIZE,
			STORED_TILE_SIZE,
			TerrainDecalResources::TILES_PER_GROUP,
			1,
			1,
			0,
			D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET);
		D3D12_CLEAR_VALUE clearValue{};
		clearValue.Format = DECAL_TARGET_FORMAT;

		Microsoft::WRL::ComPtr<ID3D12Resource> resource;
		const HRESULT textureResult = d3dDevice.CreateCommittedResource(
			&heapProperties,
			D3D12_HEAP_FLAG_NONE,
			&description,
			D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
			&clearValue,
			IID_PPV_ARGS(resource.GetAddressOf()));
		if (FAILED(textureResult))
		{
			LOG_ERROR("지형 데칼 타일 배열을 생성하지 못했습니다: {}", group);
			return false;
		}

		const D3D12_DESCRIPTOR_HEAP_DESC heapDescription{
			.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV,
			.NumDescriptors = TerrainDecalResources::TILES_PER_GROUP
		};
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> renderTargets;
		const HRESULT                                heapResult =
			d3dDevice.CreateDescriptorHeap(&heapDescription, IID_PPV_ARGS(renderTargets.GetAddressOf()));
		if (FAILED(heapResult))
		{
			LOG_ERROR("지형 데칼 타일의 렌더 타깃 뷰를 준비하지 못했습니다: {}", group);
			return false;
		}

		const UINT rtvStride = d3dDevice.GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
		auto       rtv = renderTargets->GetCPUDescriptorHandleForHeapStart();

		D3D12_RENDER_TARGET_VIEW_DESC view{};
		view.Format = DECAL_TARGET_FORMAT;
		view.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2DARRAY;
		view.Texture2DArray.ArraySize = 1;
		for (U32 layer = 0; layer < TerrainDecalResources::TILES_PER_GROUP; ++layer)
		{
			view.Texture2DArray.FirstArraySlice = layer;
			d3dDevice.CreateRenderTargetView(resource.Get(), &view, rtv);
			rtv.ptr += rtvStride;
		}

		tileGroups[group].emplace(TileGroup{ GPUTexture2D(std::move(resource)), std::move(renderTargets) });
		groupTextures[group] = &tileGroups[group]->texture;
		return true;
	}

	const GPUGraphicsPipeline* DecalProjector::EnsureMeshDecalPipeline(SystemContext& context)
	{
		if (ownedMeshDecalPipeline)
		{
			return &*ownedMeshDecalPipeline;
		}

		AssetSubsystem*        assets = context.GetAppSubsystem<AssetSubsystem>();
		const RenderSubsystem* render = context.GetEngineSubsystem<RenderSubsystem>();
		if (!assets || !render)
		{
			return nullptr;
		}

		const ShaderAsset* vertex = assets->LoadAsset<ShaderAsset>("Content/Shaders/DecalMesh.vert.cso");
		const ShaderAsset* pixel = assets->LoadAsset<ShaderAsset>("Content/Shaders/DecalMesh.frag.cso");
		if (!vertex || !pixel)
		{
			LOG_ERROR("메시 데칼 셰이더를 불러오지 못했습니다.");
			return nullptr;
		}

		D3D12_GRAPHICS_PIPELINE_STATE_DESC description = vertex->CreatePipelineDescription(DECAL_TARGET_FORMAT);
		description.VS = vertex->GetGPUShader().GetD3DBytecode();
		description.PS = pixel->GetGPUShader().GetD3DBytecode();
		description.RasterizerState.DepthBias = -2;

		D3D12_RENDER_TARGET_BLEND_DESC& blend = description.BlendState.RenderTarget[0];
		blend.BlendEnable = TRUE;
		blend.SrcBlend = D3D12_BLEND_ZERO;
		blend.DestBlend = D3D12_BLEND_SRC_COLOR;
		blend.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_RED | D3D12_COLOR_WRITE_ENABLE_GREEN |
									  D3D12_COLOR_WRITE_ENABLE_BLUE;

		auto created = render->GetGPUDevice().CreateGraphicsPipeline(description);
		if (!created)
		{
			LOG_ERROR("메시 데칼 파이프라인을 생성하지 못했습니다: {}", created.error());
			return nullptr;
		}

		ownedMeshDecalPipeline.emplace(std::move(*created));
		return &*ownedMeshDecalPipeline;
	}

	void DecalProjector::ProjectOnMesh(
		SystemContext&      context,
		Actor*              target,
		const Ray&          ray,
		const TextureAsset* texture,
		F32                 decalSize)
	{
		if (!target || !texture)
		{
			return;
		}

		const GPUGraphicsPipeline* pipeline = EnsureMeshDecalPipeline(context);
		if (!pipeline)
		{
			return;
		}

		MeshSurfaceHit nearest{};
		FindSurfaceHit(target, Ray{ ray.origin, ray.direction.GetNormalized() }, nearest);
		if (!nearest.actor)
		{
			return;
		}

		DecalProjector* projector = nearest.actor->GetComponent<DecalProjector>();
		if (!projector)
		{
			projector = nearest.actor->AddComponent<DecalProjector>();
		}

		projector->meshDecalPipeline = pipeline;

		constexpr F32       DEFAULT_HALF_DEPTH = 0.22f;
		const F32           effectiveSize = decalSize > Mathf::EPSILON ? decalSize : DEFAULT_MESH_DECAL_SIZE;
		const F32           halfDepth = DEFAULT_HALF_DEPTH * (effectiveSize / DEFAULT_MESH_DECAL_SIZE);
		const Vector3D<F32> up = Vector3D<F32>::GetUp();
		const Vector3D<F32> reference = std::abs(nearest.normal.Dot(up)) > 0.95f ? Vector3D<F32>::GetRight() : up;
		const Vector3D<F32> horizontal = Vector3D<F32>::Cross(reference, nearest.normal).GetNormalized();
		const Vector3D<F32> vertical = Vector3D<F32>::Cross(nearest.normal, horizontal);
		const Transform*    transform = nearest.actor->GetTransform();
		const Vector3D<F32> worldCenter = transform->TransformPoint(nearest.point);

		const F32 widthScale = (transform->TransformPoint(nearest.point + horizontal) - worldCenter).GetMagnitude();
		const F32 heightScale = (transform->TransformPoint(nearest.point + vertical) - worldCenter).GetMagnitude();
		const F32 depthScale = (transform->TransformPoint(nearest.point + nearest.normal) - worldCenter).GetMagnitude();

		projector->meshDecals[projector->nextMeshDecal] = {
			.center = Vector4D<F32>{ nearest.point, 0.0f },
			.horizontal = Vector4D<F32>{ horizontal, widthScale / effectiveSize },
			.vertical = Vector4D<F32>{ vertical, heightScale / effectiveSize },
			.normalDepth = Vector4D<F32>{ nearest.normal, halfDepth / std::max(1.0e-6f, depthScale) } };
		projector->meshDecalTextures[projector->nextMeshDecal] = texture;
		projector->nextMeshDecal = (projector->nextMeshDecal + 1) % MAX_MESH_DECALS;
	}

	void DecalProjector::ProjectOnMeshOrthographic(
		SystemContext&       context,
		Actor*               target,
		const Vector3D<F32>& worldCenter,
		const Vector3D<F32>& cameraRight,
		const Vector3D<F32>& cameraUp,
		const Vector3D<F32>& cameraForward,
		const TextureAsset*  texture,
		F32                  decalSize)
	{
		if (!target || !target->IsEnabled() || target->IsDestroyed() || !texture)
		{
			return;
		}

		const GPUGraphicsPipeline* pipeline = EnsureMeshDecalPipeline(context);
		if (!pipeline)
		{
			return;
		}

		const F32 effectiveSize = decalSize > Mathf::EPSILON ? decalSize : DEFAULT_MESH_DECAL_SIZE;
		const F32 projectionRadius = effectiveSize * 0.75f;
		ApplyOrthographicMeshDecal(
			target,
			worldCenter,
			cameraRight,
			cameraUp,
			cameraForward,
			texture,
			*pipeline,
			effectiveSize,
			projectionRadius);
	}

	void DecalProjector::ApplyOrthographicMeshDecal(
		Actor*                     current,
		const Vector3D<F32>&       worldCenter,
		const Vector3D<F32>&       cameraRight,
		const Vector3D<F32>&       cameraUp,
		const Vector3D<F32>&       cameraForward,
		const TextureAsset*        texture,
		const GPUGraphicsPipeline& pipeline,
		F32                        effectiveSize,
		F32                        projectionRadius)
	{
		if (!current || !current->IsEnabled() || current->IsDestroyed())
		{
			return;
		}

		const MeshRenderer* renderer = current->GetComponent<MeshRenderer>();
		if (renderer && renderer->IsEnabled() && renderer->GetMesh() && renderer->GetMaterial())
		{
			const MeshAsset*  mesh = renderer->GetMesh();
			const Transform*  transform = current->GetTransform();
			const BoundingBox meshWorldBounds =
				BoundingBox(mesh->GetBoundsCenter(), mesh->GetBoundsExtents()).GetTransformed(transform->GetWorldMatrix());
			const BoundingBox projectionBounds(
				worldCenter,
				Vector3D<F32>(projectionRadius, projectionRadius, projectionRadius));
			if (projectionBounds.Intersects(meshWorldBounds))
			{
				const Vector3D<F32> localCenter = transform->InverseTransformPoint(worldCenter);
				const Vector3D<F32> rawLocalHorizontal =
					transform->InverseTransformPoint(worldCenter + cameraRight) - localCenter;
				const Vector3D<F32> rawLocalVertical =
					transform->InverseTransformPoint(worldCenter + cameraUp) - localCenter;
				const Vector3D<F32> rawLocalNormal =
					transform->InverseTransformPoint(worldCenter - cameraForward) - localCenter;

				const F32 localHorizontalScale = rawLocalHorizontal.GetMagnitude();
				const F32 localVerticalScale = rawLocalVertical.GetMagnitude();
				const F32 localDepthScale = rawLocalNormal.GetMagnitude();
				if (localHorizontalScale > 1.0e-6f && localVerticalScale > 1.0e-6f && localDepthScale > 1.0e-6f)
				{
					DecalProjector* projector = current->GetComponent<DecalProjector>();
					if (!projector)
					{
						projector = current->AddComponent<DecalProjector>();
					}

					projector->meshDecalPipeline = &pipeline;
					projector->meshDecals[projector->nextMeshDecal] = {
						.center = Vector4D<F32>{ localCenter, 0.0f },
						.horizontal = Vector4D<F32>{
							rawLocalHorizontal / localHorizontalScale,
							1.0f / (effectiveSize * localHorizontalScale) },
						.vertical = Vector4D<F32>{
							rawLocalVertical / localVerticalScale,
							1.0f / (effectiveSize * localVerticalScale) },
						.normalDepth = Vector4D<F32>{
							rawLocalNormal / localDepthScale,
							projectionRadius * localDepthScale } };
					projector->meshDecalTextures[projector->nextMeshDecal] = texture;
					projector->nextMeshDecal = (projector->nextMeshDecal + 1) % MAX_MESH_DECALS;
				}
			}
		}

		for (Transform* child : current->GetTransform()->GetChildren())
		{
			ApplyOrthographicMeshDecal(
				child->GetOwner(),
				worldCenter,
				cameraRight,
				cameraUp,
				cameraForward,
				texture,
				pipeline,
				effectiveSize,
				projectionRadius);
		}
	}

	void DecalProjector::OnRender(SystemContext& context)
	{
		if (!meshDecalPipeline)
		{
			return;
		}

		const MeshRenderer* renderer = GetOwner()->GetComponent<MeshRenderer>();
		if (!renderer || !renderer->IsEnabled() || !renderer->GetMesh() || !renderer->GetMaterial())
		{
			return;
		}

		RenderSubsystem* render = context.GetEngineSubsystem<RenderSubsystem>();
		if (!render)
		{
			return;
		}

		GPUCommandBuffer& commands = render->GetGPUCommandBuffer();
		if (commands.GetActiveTargetFormat() != DECAL_TARGET_FORMAT)
		{
			return;
		}

		const ObjectConstants objectConstants{ .world = GetTransform()->GetWorldMatrix() };
		const GPUMesh&        mesh = renderer->GetMesh()->GetGPUMesh();
		commands.SetGPUGraphicsPipeline(*meshDecalPipeline);
		commands.SetPrimitiveTopology(mesh.GetD3DTopology());
		commands.SetVertexBuffer(0, mesh.GetD3DVertexBufferView());
		commands.SetIndexBuffer(mesh.GetD3DIndexBufferView());

		std::array<bool, MAX_MESH_DECALS> rendered{};
		for (U32 firstIndex = 0; firstIndex < MAX_MESH_DECALS; ++firstIndex)
		{
			const TextureAsset* activeTexture = meshDecalTextures[firstIndex];
			if (rendered[firstIndex] || !activeTexture || meshDecals[firstIndex].normalDepth.GetW() <= 0.0f)
			{
				continue;
			}

			std::array<MeshDecal, MAX_MESH_DECALS> batchDecals{};
			for (U32 index = firstIndex; index < MAX_MESH_DECALS; ++index)
			{
				if (meshDecalTextures[index] == activeTexture && meshDecals[index].normalDepth.GetW() > 0.0f)
				{
					batchDecals[index] = meshDecals[index];
					rendered[index] = true;
				}
			}

			const std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> textures{
				&activeTexture->GetGPUTexture2D()
			};
			const auto bound = commands.SetGraphicsConstants(objectConstants)
								   .and_then(
									   [&]()
									   {
										   return commands.SetGraphicsConstants(MESH_DECAL_ROOT_SLOT, batchDecals);
									   })
								   .and_then(
									   [&]()
									   {
										   return commands.BindTextures(textures);
									   });
			if (!bound)
			{
				LOG_ERROR("메시 데칼 렌더링 자원을 바인딩하지 못했습니다: {}", bound.error());
				continue;
			}

			commands.DrawIndexed(mesh.GetIndexCount());
		}
	}
}
