/**
 * @file
 * @brief Direct3D 12 버퍼 래퍼와 생성 정보를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "GPUResource.hpp"

namespace TUK
{
	/**
	 * @struct GPUBufferCreateInfo
	 * @brief 버퍼 래퍼가 인수할 Direct3D 12 리소스와 힙 종류를 정의합니다.
	 */
	struct GPUBufferCreateInfo final
	{
		/**
		 * @brief GPU 메모리 자원을 나타내는 Direct3D 12 리소스.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource;

		/**
		 * @brief 해당 버퍼가 할당된 Direct3D 12 힙 유형.
		 */
		D3D12_HEAP_TYPE heapType = D3D12_HEAP_TYPE_DEFAULT;
	};

	/**
	 * @class GPUBuffer
	 * @brief GPU 버퍼의 크기·주소 조회와 힙 종류별 CPU 읽기·쓰기 기능을 제공합니다.
	 */
	class GPUBuffer : public GPUResource
	{
	public:
		/**
		 * @brief 지정한 생성 정보로 GPU 버퍼의 리소스와 힙 유형을 초기화합니다.
		 * @param[in] createInfo 버퍼의 리소스와 힙 유형을 담은 생성 정보
		 */
		explicit GPUBuffer(GPUBufferCreateInfo&& createInfo) noexcept;

		GPUBuffer(const GPUBuffer&) = delete;
		GPUBuffer& operator=(const GPUBuffer&) = delete;

		GPUBuffer(GPUBuffer&&) noexcept = default;
		GPUBuffer& operator=(GPUBuffer&&) noexcept = default;

		/**
		 * @brief UPLOAD 힙의 지정 범위를 매핑해 데이터를 복사합니다.
		 * @param[in] data 버퍼에 복사할 바이트
		 * @param[in] offset 버퍼 시작 기준 바이트 오프셋
		 * @return 성공 또는 힙, 범위, 매핑 오류
		 */
		[[nodiscard]] std::expected<void, std::string> Write(std::span<const U8> data, U64 offset = 0);

		/**
		 * @brief READBACK 힙의 지정 범위를 매핑해 CPU 메모리에 복사합니다.
		 * @param[out] data 읽어 온 바이트를 받을 버퍼
		 * @param[in] offset 버퍼 시작 기준 바이트 오프셋
		 * @return 성공 또는 힙, 범위, 매핑 오류
		 */
		[[nodiscard]] std::expected<void, std::string> Read(std::span<U8> data, U64 offset = 0) const;

		/**
		 * @brief 해당 버퍼의 전체 바이트 크기를 반환합니다.
		 * @return 버퍼의 바이트 단위 크기
		 */
		[[nodiscard]] U64 GetSizeInBytes() const noexcept;

		/**
		 * @brief 해당 버퍼가 할당된 Direct3D 12 힙 유형을 반환합니다.
		 * @return 버퍼의 Direct3D 12 힙 유형
		 */
		[[nodiscard]] D3D12_HEAP_TYPE GetD3DHeapType() const noexcept;

		/**
		 * @brief 해당 버퍼의 GPU 가상 메모리 주소를 반환합니다.
		 * @return 버퍼 시작 위치의 GPU 가상 주소
		 */
		[[nodiscard]] D3D12_GPU_VIRTUAL_ADDRESS GetGPUVirtualAddress() const noexcept;

	private:
		/**
		 * @brief 해당 버퍼가 할당된 Direct3D 12 힙 유형.
		 */
		D3D12_HEAP_TYPE heapType;
	};

	inline GPUBuffer::GPUBuffer(GPUBufferCreateInfo&& createInfo) noexcept
		: GPUResource(std::move(createInfo.d3dResource))
		, heapType(createInfo.heapType)
	{
	}

	inline U64 GPUBuffer::GetSizeInBytes() const noexcept
	{
		return GetD3DResource().GetDesc().Width;
	}

	inline D3D12_HEAP_TYPE GPUBuffer::GetD3DHeapType() const noexcept
	{
		return heapType;
	}

	inline D3D12_GPU_VIRTUAL_ADDRESS GPUBuffer::GetGPUVirtualAddress() const noexcept
	{
		return GetD3DResource().GetGPUVirtualAddress();
	}
}
