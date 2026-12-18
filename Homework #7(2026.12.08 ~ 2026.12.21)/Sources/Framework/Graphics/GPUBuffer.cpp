/**
 * @file
 * @brief Direct3D 12 버퍼 래퍼의 생성과 버퍼 속성 조회를 정의합니다.
 */

#include "Precompiled.hpp"
#include "GPUBuffer.hpp"

namespace TUK
{
	std::expected<void, std::string> GPUBuffer::Write(std::span<const U8> data, U64 offset)
	{
		if (!HasD3DResource() || heapType != D3D12_HEAP_TYPE_UPLOAD)
		{
			return std::unexpected("쓰기에 유효한 UPLOAD 버퍼가 필요합니다.");
		}

		const U64 size = GetSizeInBytes();
		if (offset > size || data.size() > size - offset)
		{
			return std::unexpected("GPU 버퍼 쓰기 범위가 유효 범위를 벗어났습니다.");
		}

		if (data.empty())
		{
			return {};
		}

		const U64 begin = offset;
		void*     mappedData = nullptr;

		const CD3DX12_RANGE readRange{ 0, 0 };
		ID3D12Resource&     resource = GetD3DResource();
		if (FAILED(resource.Map(0, &readRange, &mappedData)))
		{
			return std::unexpected("쓰기를 위한 GPU 버퍼 매핑에 실패했습니다.");
		}

		std::memcpy(static_cast<U8*>(mappedData) + begin, data.data(), data.size());

		const CD3DX12_RANGE writtenRange{ begin, begin + data.size() };
		resource.Unmap(0, &writtenRange);

		return {};
	}

	std::expected<void, std::string> GPUBuffer::Read(std::span<U8> data, U64 offset) const
	{
		if (!HasD3DResource() || heapType != D3D12_HEAP_TYPE_READBACK)
		{
			return std::unexpected("읽기에 유효한 READBACK 버퍼가 필요합니다.");
		}

		const U64 size = GetSizeInBytes();
		if (offset > size || data.size() > size - offset)
		{
			return std::unexpected("GPU 버퍼 읽기 범위가 유효 범위를 벗어났습니다.");
		}

		if (data.empty())
		{
			return {};
		}

		const U64 begin = offset;
		void*     mappedData = nullptr;

		const CD3DX12_RANGE readRange{ begin, begin + data.size() };
		ID3D12Resource&     resource = GetD3DResource();
		if (FAILED(resource.Map(0, &readRange, &mappedData)))
		{
			return std::unexpected("읽기를 위한 GPU 버퍼 매핑에 실패했습니다.");
		}

		std::memcpy(data.data(), static_cast<const U8*>(mappedData) + begin, data.size());

		const CD3DX12_RANGE writtenRange{ 0, 0 };
		resource.Unmap(0, &writtenRange);

		return {};
	}
}
