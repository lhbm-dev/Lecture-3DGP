/**
 * @file
 * @brief `GPUBuffer`의 Direct3D 12 버퍼 생성과 CPU 읽기·쓰기 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "GPUBuffer.hpp"

#include <cstring>
#include <limits>

#include "GPUDevice.hpp"

namespace TUK
{
	std::expected<GPUBuffer, std::string> GPUBuffer::Create(
		const GPUDevice&      device,
		D3D12_HEAP_TYPE       heapType,
		U64                   sizeInBytes,
		D3D12_RESOURCE_STATES initialState,
		D3D12_RESOURCE_FLAGS  flags)
	{
		if (sizeInBytes == 0 || sizeInBytes > std::numeric_limits<USize>::max())
		{
			return std::unexpected("GPUBuffer 크기가 유효하지 않습니다.");
		}

		const CD3DX12_HEAP_PROPERTIES heapProperties(heapType);
		const auto                    description = CD3DX12_RESOURCE_DESC::Buffer(sizeInBytes, flags);

		ComPtr<ID3D12Resource> resource;
		if (FAILED(device.GetD3DDevice().CreateCommittedResource(
				&heapProperties,
				D3D12_HEAP_FLAG_NONE,
				&description,
				initialState,
				nullptr,
				IID_PPV_ARGS(resource.GetAddressOf()))))
		{
			return std::unexpected("GPUBuffer 리소스 생성에 실패했습니다.");
		}

		return GPUBuffer(std::move(resource), heapType);
	}

	std::expected<GPUBuffer, std::string> GPUBuffer::CreateUpload(
		const GPUDevice&           device,
		std::span<const std::byte> data)
	{
		auto buffer = Create(device, D3D12_HEAP_TYPE_UPLOAD, data.size(), D3D12_RESOURCE_STATE_GENERIC_READ);
		if (!buffer)
		{
			return std::unexpected(buffer.error());
		}

		if (auto result = buffer->Write(std::span<const U8>(reinterpret_cast<const U8*>(data.data()), data.size()));
			!result)
		{
			return std::unexpected(result.error());
		}

		return buffer;
	}

	std::expected<void, std::string> GPUBuffer::Write(std::span<const U8> data, U64 offset)
	{
		if (!d3dResource || heapType != D3D12_HEAP_TYPE_UPLOAD)
		{
			return std::unexpected("Write는 유효한 UPLOAD 버퍼에서만 사용할 수 있습니다.");
		}

		const U64 size = GetSizeInBytes();
		if (offset > size || data.size() > size - offset)
		{
			return std::unexpected("GPUBuffer Write 범위를 초과했습니다.");
		}

		if (data.empty())
		{
			return {};
		}

		void*               mappedData = nullptr;
		const CD3DX12_RANGE readRange{ 0, 0 };
		if (FAILED(d3dResource->Map(0, &readRange, &mappedData)))
		{
			return std::unexpected("GPUBuffer Write Map에 실패했습니다.");
		}

		const auto begin = static_cast<USize>(offset);
		std::memcpy(static_cast<U8*>(mappedData) + begin, data.data(), data.size());

		const CD3DX12_RANGE writtenRange{ begin, begin + data.size() };
		d3dResource->Unmap(0, &writtenRange);
		return {};
	}

	std::expected<void, std::string> GPUBuffer::Read(std::span<U8> data, U64 offset) const
	{
		if (!d3dResource || heapType != D3D12_HEAP_TYPE_READBACK)
		{
			return std::unexpected("Read는 유효한 READBACK 버퍼에서만 사용할 수 있습니다.");
		}

		const U64 size = GetSizeInBytes();
		if (offset > size || data.size() > size - offset)
		{
			return std::unexpected("GPUBuffer Read 범위를 초과했습니다.");
		}

		if (data.empty())
		{
			return {};
		}

		const auto          begin = static_cast<USize>(offset);
		const CD3DX12_RANGE readRange{ begin, begin + data.size() };
		void*               mappedData = nullptr;
		if (FAILED(d3dResource->Map(0, &readRange, &mappedData)))
		{
			return std::unexpected("GPUBuffer Read Map에 실패했습니다.");
		}

		std::memcpy(data.data(), static_cast<const U8*>(mappedData) + begin, data.size());

		const CD3DX12_RANGE writtenRange{ 0, 0 };
		d3dResource->Unmap(0, &writtenRange);
		return {};
	}
}
