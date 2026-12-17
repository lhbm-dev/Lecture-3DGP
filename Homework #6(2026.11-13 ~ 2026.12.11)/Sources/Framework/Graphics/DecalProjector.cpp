/**
 * @file
 * @brief 지형 표면에 데칼을 투영하고 타일 텍스처로 합성하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "DecalProjector.hpp"

#include "../Actors/Actor.hpp"
#include "../Actors/Terrain.hpp"
#include "../Actors/Transform.hpp"

#include "../Content/MaterialAsset.hpp"
#include "../Content/TextureAsset.hpp"

#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"

#include "../Math/Vector2D.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUDevice.hpp"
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
}
