/**
 * @file
 * @brief Direct3D 12 명령 버퍼의 초기화, 리소스 상태 전환과 GPU 명령 기록을 정의합니다.
 */

#include "Precompiled.hpp"
#include "GPUCommandBuffer.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

#include "GPUBuffer.hpp"
#include "GPUDevice.hpp"
#include "GPUGraphicsPipeline.hpp"
#include "GPUTarget.hpp"
#include "GPUTexture2D.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 텍스처 디스크립터 테이블을 바인딩하는 루트 매개변수 번호.
		 */
		constexpr U32 TEXTURE_ROOT_SLOT = 3;
	}

	std::expected<void, std::string> GPUCommandBuffer::Reset()
	{
		ASSERT_FMT(d3dCommandAllocator.Get(), "d3dCommandAllocator가 nullptr입니다.");
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		if (FAILED(d3dCommandAllocator->Reset()))
		{
			return std::unexpected("D3D12 명령 할당자 초기화에 실패했습니다.");
		}

		if (FAILED(d3dCommandList->Reset(d3dCommandAllocator.Get(), nullptr)))
		{
			return std::unexpected("D3D12 명령 리스트 초기화에 실패했습니다.");
		}

		constantBufferPageIndex = 0;
		constantBufferOffset = 0;
		textureDescriptorCount = 0;
		activeTargetFormat = DXGI_FORMAT_UNKNOWN;
		activeRTV = {};
		activeDSV = {};
		activeTargetBounds = {};
		activeViewport = {};
		d3dCommandList->SetGraphicsRootSignature(&device->GetD3DRootSignature());
		return {};
	}

	std::expected<void, std::string> GPUCommandBuffer::Submit()
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		if (FAILED(d3dCommandList->Close()))
		{
			return std::unexpected("D3D12 명령 리스트 닫기에 실패했습니다.");
		}

		ID3D12CommandList* commandLists[] = { d3dCommandList.Get() };
		device->GetD3DCommandQueue().ExecuteCommandLists(1, commandLists);
		return {};
	}

	std::expected<void, std::string> GPUCommandBuffer::SetGraphicsConstants(
		U32                        rootSlot,
		std::span<const std::byte> bytes)
	{
		auto allocation = UploadConstants(bytes);
		if (!allocation)
		{
			return std::unexpected(allocation.error());
		}

		const D3D12_GPU_VIRTUAL_ADDRESS address = allocation->first->GetGPUVirtualAddress() + allocation->second;
		d3dCommandList->SetGraphicsRootConstantBufferView(rootSlot, address);
		return {};
	}

	void GPUCommandBuffer::SetGraphicsRootConstants(U32 rootSlot, std::span<const std::byte> bytes, U32 offset) noexcept
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");
		ASSERT_FMT(rootSlot == ROOT_CONSTANT_SLOT, "루트 상수 슬롯이 아닙니다.");
		ASSERT_FMT(bytes.size() % sizeof(U32) == 0, "루트 상수 데이터는 32비트 단위여야 합니다.");
		ASSERT_FMT(offset <= ROOT_CONSTANT_COUNT, "루트 상수 오프셋이 범위를 초과합니다.");
		ASSERT_FMT(bytes.size() / sizeof(U32) <= ROOT_CONSTANT_COUNT - offset, "루트 상수 데이터가 범위를 초과합니다.");

		d3dCommandList->SetGraphicsRoot32BitConstants(
			rootSlot,
			static_cast<U32>(bytes.size() / sizeof(U32)),
			bytes.data(),
			offset);
	}

	void GPUCommandBuffer::Transition(
		const GPUTexture2D&   texture,
		D3D12_RESOURCE_STATES stateBefore,
		D3D12_RESOURCE_STATES stateAfter)
	{
		TransitionResource(texture, stateBefore, stateAfter);
	}

	void GPUCommandBuffer::Transition(
		const GPUBuffer&      buffer,
		D3D12_RESOURCE_STATES stateBefore,
		D3D12_RESOURCE_STATES stateAfter)
	{
		ASSERT_FMT(buffer.GetD3DHeapType() == D3D12_HEAP_TYPE_DEFAULT, "buffer는 DEFAULT 힙에 있어야 합니다.");

		TransitionResource(buffer, stateBefore, stateAfter);
	}

	void GPUCommandBuffer::TransitionResource(
		const GPUResource&    resource,
		D3D12_RESOURCE_STATES stateBefore,
		D3D12_RESOURCE_STATES stateAfter)
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		if (stateBefore == stateAfter)
		{
			return;
		}

		const auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(&resource.GetD3DResource(), stateBefore, stateAfter);
		d3dCommandList->ResourceBarrier(1, &barrier);
	}

	void GPUCommandBuffer::CopyGPUBuffer(
		const GPUBuffer& destination,
		U64              destinationOffset,
		const GPUBuffer& source,
		U64              sourceOffset,
		U64              sizeInBytes)
	{
		ASSERT_FMT(
			&destination.GetD3DResource() != &source.GetD3DResource(),
			"destination과 source가 같은 리소스를 가리킵니다.");
		ASSERT_FMT(
			destination.GetD3DHeapType() != D3D12_HEAP_TYPE_UPLOAD,
			"destination은 UPLOAD 힙에 있을 수 없습니다.");
		ASSERT_FMT(source.GetD3DHeapType() != D3D12_HEAP_TYPE_READBACK, "source는 READBACK 힙에 있을 수 없습니다.");
		ASSERT_FMT(
			destinationOffset <= destination.GetSizeInBytes(),
			"destinationOffset이 destination 크기를 초과합니다.");
		ASSERT_FMT(
			sizeInBytes <= destination.GetSizeInBytes() - destinationOffset,
			"sizeInBytes가 destination의 남은 범위를 초과합니다.");
		ASSERT_FMT(sourceOffset <= source.GetSizeInBytes(), "sourceOffset이 source 크기를 초과합니다.");
		ASSERT_FMT(
			sizeInBytes <= source.GetSizeInBytes() - sourceOffset,
			"sizeInBytes가 source의 남은 범위를 초과합니다.");

		if (sizeInBytes == 0)
		{
			return;
		}

		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		d3dCommandList->CopyBufferRegion(
			&destination.GetD3DResource(),
			destinationOffset,
			&source.GetD3DResource(),
			sourceOffset,
			sizeInBytes);
	}

	void GPUCommandBuffer::SetGPUGraphicsPipeline(const GPUGraphicsPipeline& pipeline) noexcept
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		d3dCommandList->SetPipelineState(&pipeline.GetD3DPipelineState());
	}

	void GPUCommandBuffer::BindTerrainHeights(const GPUBuffer& buffer) noexcept
	{
		d3dCommandList->SetGraphicsRootShaderResourceView(TERRAIN_HEIGHT_ROOT_SLOT, buffer.GetGPUVirtualAddress());
	}

	void GPUCommandBuffer::SetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY primitive) noexcept
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		d3dCommandList->IASetPrimitiveTopology(primitive);
	}

	void GPUCommandBuffer::SetViewport(const D3D12_VIEWPORT& viewport) noexcept
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		activeViewport = viewport;
		d3dCommandList->RSSetViewports(1, &viewport);
	}

	void GPUCommandBuffer::SetScissorRect(const D3D12_RECT& scissorRect) noexcept
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		d3dCommandList->RSSetScissorRects(1, &scissorRect);
	}

	void GPUCommandBuffer::SetVertexBuffer(U32 slot, const D3D12_VERTEX_BUFFER_VIEW& view) noexcept
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		d3dCommandList->IASetVertexBuffers(slot, 1, &view);
	}

	void GPUCommandBuffer::SetIndexBuffer(const D3D12_INDEX_BUFFER_VIEW& view) noexcept
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		d3dCommandList->IASetIndexBuffer(&view);
	}

	void GPUCommandBuffer::Draw(U32 vertexCount, U32 firstVertex)
	{
		DrawInstanced(vertexCount, 1, firstVertex, 0);
	}

	void GPUCommandBuffer::DrawIndexed(U32 indexCount, U32 firstIndex, I32 baseVertex)
	{
		DrawIndexedInstanced(indexCount, 1, firstIndex, baseVertex, 0);
	}

	void GPUCommandBuffer::DrawInstanced(
		U32 vertexCountPerInstance,
		U32 instanceCount,
		U32 firstVertex,
		U32 firstInstance)
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		d3dCommandList->DrawInstanced(vertexCountPerInstance, instanceCount, firstVertex, firstInstance);
	}

	void GPUCommandBuffer::DrawIndexedInstanced(
		U32 indexCountPerInstance,
		U32 instanceCount,
		U32 firstIndex,
		I32 baseVertex,
		U32 firstInstance)
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		d3dCommandList
			->DrawIndexedInstanced(indexCountPerInstance, instanceCount, firstIndex, baseVertex, firstInstance);
	}

	void GPUCommandBuffer::ClearRenderTarget(const F32 (&color)[4], const D3D12_RECT& rect) noexcept
	{
		ASSERT_FMT(activeRTV.ptr, "렌더 타깃이 설정되지 않았습니다.");

		d3dCommandList->ClearRenderTargetView(activeRTV, color, 1, &rect);
	}

	void GPUCommandBuffer::ClearDepthStencil(F32 depth, const D3D12_RECT& rect) noexcept
	{
		ASSERT_FMT(activeDSV.ptr, "깊이 버퍼가 설정되지 않았습니다.");

		d3dCommandList->ClearDepthStencilView(activeDSV, D3D12_CLEAR_FLAG_DEPTH, depth, 0, 1, &rect);
	}

	void GPUCommandBuffer::SetGPUTarget(const GPUTarget& target) noexcept
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		const auto description = target.GetGPUTexture2D().GetD3DResource().GetDesc();
		activeTargetFormat = description.Format;
		activeRTV = target.GetD3DRTVHandle();
		activeDSV = target.GetD3DDSVHandle();
		activeTargetBounds = { 0, 0, static_cast<LONG>(description.Width), static_cast<LONG>(description.Height) };
		activeViewport = {};
		RestoreGPUTarget();
	}

	void GPUCommandBuffer::RestoreGPUTarget() noexcept
	{
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		d3dCommandList->OMSetRenderTargets(1, &activeRTV, FALSE, &activeDSV);
	}

	std::expected<void, std::string> GPUCommandBuffer::BindTextures(
		std::span<const GPUTexture2D* const, TEXTURE_SLOT_COUNT> textures,
		const D3D12_SHADER_RESOURCE_VIEW_DESC*                   firstView,
		const TerrainDecalResources*                            terrainDecals,
		const GPUTexture2D*                                      directionalShadowMap)
	{
		ID3D12Device& d3dDevice = device->GetD3DDevice();

		constexpr U32  DECAL_TABLE_SIZE = 1 + TerrainDecalResources::MAX_GROUPS;
		constexpr U32  DESCRIPTORS_PER_PAGE = 8192;
		constexpr auto HEAP_TYPE = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
		constexpr U32  NULL_SHADOW_SLOT = DECAL_TABLE_SIZE;
		const U32      decalCount = terrainDecals ? DECAL_TABLE_SIZE : 0;
		const U32      usedDescriptors = TEXTURE_SLOT_COUNT + decalCount + (directionalShadowMap ? 1u : 0u);
		const UINT     descriptorStride = d3dDevice.GetDescriptorHandleIncrementSize(HEAP_TYPE);

		USize pageIndex = textureDescriptorCount / DESCRIPTORS_PER_PAGE;
		USize slot = textureDescriptorCount % DESCRIPTORS_PER_PAGE;
		if (slot + usedDescriptors > DESCRIPTORS_PER_PAGE)
		{
			++pageIndex;
			slot = 0;
		}

		const bool STARTS_PAGE = slot == 0;
		if (STARTS_PAGE)
		{
			// 데칼이나 그림자 맵을 사용하지 않는 드로우는 페이지의 널 SRV를 공유합니다.
			slot = NULL_SHADOW_SLOT + 1;
		}

		const auto writeDecalTable =
			[&](D3D12_CPU_DESCRIPTOR_HANDLE handle, const TerrainDecalResources* resources)
			{
				D3D12_SHADER_RESOURCE_VIEW_DESC lookupView{};
				lookupView.ViewDimension = D3D12_SRV_DIMENSION_BUFFER;
				lookupView.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
				lookupView.Buffer.NumElements = TerrainDecalResources::TILE_COUNT;
				lookupView.Buffer.StructureByteStride = sizeof(U32);
				d3dDevice.CreateShaderResourceView(
					resources ? &resources->tileLookup->GetD3DResource() : nullptr, &lookupView, handle);

				D3D12_SHADER_RESOURCE_VIEW_DESC groupView{};
				groupView.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
				groupView.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2DARRAY;
				groupView.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
				groupView.Texture2DArray.MipLevels = 1;
				groupView.Texture2DArray.ArraySize = TerrainDecalResources::TILES_PER_GROUP;
				const auto groups = resources ? resources->tileGroups : std::span<const GPUTexture2D* const>{};

				for (U32 group = 0; group < TerrainDecalResources::MAX_GROUPS; ++group)
				{
					handle.ptr += descriptorStride;
					d3dDevice.CreateShaderResourceView(
						group < groups.size() ? &groups[group]->GetD3DResource() : nullptr, &groupView, handle);
				}
			};

		D3D12_SHADER_RESOURCE_VIEW_DESC shadowView{};
		shadowView.Format = DXGI_FORMAT_R32_FLOAT;
		shadowView.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
		shadowView.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
		shadowView.Texture2D.MipLevels = 1;

		if (pageIndex == textureDescriptorPages.size())
		{
			D3D12_DESCRIPTOR_HEAP_DESC description{};
			description.Type = HEAP_TYPE;
			description.NumDescriptors = DESCRIPTORS_PER_PAGE;
			description.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;

			Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> heap;
			if (FAILED(d3dDevice.CreateDescriptorHeap(&description, IID_PPV_ARGS(heap.GetAddressOf()))))
			{
				return std::unexpected("텍스처 디스크립터 힙 생성에 실패했습니다.");
			}

			auto firstHandle = heap->GetCPUDescriptorHandleForHeapStart();
			writeDecalTable(firstHandle, nullptr);
			firstHandle.ptr += NULL_SHADOW_SLOT * descriptorStride;
			d3dDevice.CreateShaderResourceView(nullptr, &shadowView, firstHandle);
			textureDescriptorPages.push_back(std::move(heap));
		}

		ID3D12DescriptorHeap* heap = textureDescriptorPages[pageIndex].Get();
		const USize           OFFSET = slot * descriptorStride;
		auto                  cpuHandle = heap->GetCPUDescriptorHandleForHeapStart();
		cpuHandle.ptr += OFFSET;

		D3D12_SHADER_RESOURCE_VIEW_DESC nullView{};
		nullView.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		nullView.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
		nullView.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
		nullView.Texture2D.MipLevels = 1;

		for (USize index = 0; index < textures.size(); ++index)
		{
			const GPUTexture2D*                    texture = textures[index];
			const D3D12_SHADER_RESOURCE_VIEW_DESC* view = texture ? nullptr : &nullView;
			if (index == 0 && firstView)
			{
				view = firstView;
			}

			d3dDevice.CreateShaderResourceView(texture ? &texture->GetD3DResource() : nullptr, view, cpuHandle);
			cpuHandle.ptr += descriptorStride;
		}

		auto decalHandle = heap->GetGPUDescriptorHandleForHeapStart();
		if (terrainDecals)
		{
			writeDecalTable(cpuHandle, terrainDecals);
			decalHandle.ptr += OFFSET + TEXTURE_SLOT_COUNT * descriptorStride;
		}

		auto shadowHandle = heap->GetGPUDescriptorHandleForHeapStart();
		shadowHandle.ptr += NULL_SHADOW_SLOT * descriptorStride;
		if (directionalShadowMap)
		{
			cpuHandle.ptr += decalCount * descriptorStride;
			d3dDevice.CreateShaderResourceView(&directionalShadowMap->GetD3DResource(), &shadowView, cpuHandle);
			shadowHandle = heap->GetGPUDescriptorHandleForHeapStart();
			shadowHandle.ptr += OFFSET + (TEXTURE_SLOT_COUNT + decalCount) * descriptorStride;
		}

		if (STARTS_PAGE)
		{
			d3dCommandList->SetDescriptorHeaps(1, &heap);
		}

		auto gpuHandle = heap->GetGPUDescriptorHandleForHeapStart();
		gpuHandle.ptr += OFFSET;

		d3dCommandList->SetGraphicsRootDescriptorTable(TEXTURE_ROOT_SLOT, gpuHandle);
		d3dCommandList->SetGraphicsRootDescriptorTable(TERRAIN_DECAL_ROOT_SLOT, decalHandle);
		d3dCommandList->SetGraphicsRootDescriptorTable(DIRECTIONAL_SHADOW_ROOT_SLOT, shadowHandle);
		textureDescriptorCount = pageIndex * DESCRIPTORS_PER_PAGE + slot + usedDescriptors;

		return {};
	}

	std::expected<std::pair<const GPUBuffer*, U64>, std::string> GPUCommandBuffer::UploadConstants(
		std::span<const std::byte> bytes)
	{
		ASSERT_FMT(device, "GPU 디바이스가 nullptr입니다.");
		ASSERT_FMT(d3dCommandList.Get(), "d3dCommandList가 nullptr입니다.");

		constexpr U64 CONSTANT_BUFFER_PAGE_SIZE = 64 * 1024;
		constexpr U64 ALIGNMENT = D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT;

		if (bytes.empty() || bytes.size() > CONSTANT_BUFFER_PAGE_SIZE)
		{
			return std::unexpected("GPU 디바이스 또는 상수 버퍼 데이터가 유효하지 않습니다.");
		}

		const U64 alignedSize = (bytes.size() + ALIGNMENT - 1) / ALIGNMENT * ALIGNMENT;
		if (constantBufferOffset + alignedSize > CONSTANT_BUFFER_PAGE_SIZE)
		{
			++constantBufferPageIndex;
			constantBufferOffset = 0;
		}

		if (constantBufferPageIndex == constantBufferPages.size())
		{
			auto page = device->CreateBuffer(
				D3D12_HEAP_TYPE_UPLOAD,
				CONSTANT_BUFFER_PAGE_SIZE,
				D3D12_RESOURCE_STATE_GENERIC_READ);
			if (!page)
			{
				return std::unexpected(page.error());
			}

			constantBufferPages.emplace_back(std::move(*page));
		}

		const U64  offset = constantBufferOffset;
		GPUBuffer& page = constantBufferPages[constantBufferPageIndex];

		if (auto result =
				page.Write(std::span<const U8>(reinterpret_cast<const U8*>(bytes.data()), bytes.size()), offset);
			!result)
		{
			return std::unexpected(result.error());
		}

		constantBufferOffset += alignedSize;
		return std::pair<const GPUBuffer*, U64>{ &page, offset };
	}
}
