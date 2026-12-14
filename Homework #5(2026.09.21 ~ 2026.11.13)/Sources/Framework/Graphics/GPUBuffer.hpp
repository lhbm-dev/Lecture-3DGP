/**
 * @file
 * @brief Direct3D 12 버퍼 리소스와 CPU 읽기·쓰기 인터페이스를 선언합니다.
 */

#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @struct GPUBufferCreateInfo
	 * @brief 버퍼 래퍼가 인수할 Direct3D 12 리소스와 힙 종류를 정의합니다.
	 */
	struct GPUBufferCreateInfo final
	{
		/**
		 * @brief 그래픽 장치 메모리 자원을 나타내는 Direct3D 12 리소스.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource;

		/**
		 * @brief 힙 유형.
		 */
		D3D12_HEAP_TYPE heapType = D3D12_HEAP_TYPE_DEFAULT;
	};

	/**
	 * @class GPUBuffer
	 * @brief 그래픽 장치 버퍼의 크기와 주소를 제공하고 힙 종류에 따라 중앙 처리 장치 읽기 또는 쓰기를 지원합니다.
	 */
	class GPUBuffer
	{
	public:
		/**
		 * @brief 지정한 생성 정보로 버퍼의 크기와 저장 방식을 구성합니다.
		 * @param[in,out] createInfo 버퍼의 크기와 저장 방식을 정할 생성 정보
		 */
		explicit GPUBuffer(GPUBufferCreateInfo&& createInfo) noexcept;

		GPUBuffer(const GPUBuffer&) = delete;
		GPUBuffer& operator=(const GPUBuffer&) = delete;

		GPUBuffer(GPUBuffer&&) noexcept = default;
		GPUBuffer& operator=(GPUBuffer&&) noexcept = default;

		/**
		 * @brief 중앙 처리 장치 데이터를 그래픽 장치 버퍼의 지정한 오프셋에 기록합니다.
		 * @param[in] data 버퍼에 기록할 바이트 데이터
		 * @param[in] offset 버퍼에서 쓰기를 시작할 바이트 오프셋
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<void, std::string> Write(std::span<const U8> data, U64 offset = 0);

		/**
		 * @brief 그래픽 장치 버퍼의 지정한 오프셋에서 데이터를 읽어옵니다.
		 * @param[out] data 읽어온 데이터를 저장할 대상 버퍼
		 * @param[in] offset 버퍼에서 읽기를 시작할 바이트 오프셋
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<void, std::string> Read(std::span<U8> data, U64 offset = 0) const;

		/**
		 * @brief 바이트 단위 크기를 반환합니다.
		 * @return 바이트 단위 크기
		 */
		[[nodiscard]] U64 GetSizeInBytes() const noexcept;

		/**
		 * @brief Direct3D 12 힙 유형을 반환합니다.
		 * @return Direct3D 12 힙 유형
		 */
		[[nodiscard]] D3D12_HEAP_TYPE GetD3DHeapType() const noexcept;

		/**
		 * @brief 그래픽 장치의 가상 주소를 반환합니다.
		 * @return 그래픽 장치의 가상 주소
		 */
		[[nodiscard]] D3D12_GPU_VIRTUAL_ADDRESS GetGPUVirtualAddress() const noexcept;

		/**
		 * @brief Direct3D 12 리소스를 반환합니다.
		 * @return Direct3D 12 리소스 참조
		 */
		[[nodiscard]] ID3D12Resource& GetD3DResource() const noexcept;

	private:
		/**
		 * @brief 그래픽 장치 메모리 자원을 나타내는 Direct3D 12 리소스.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource;

		/**
		 * @brief 힙 유형.
		 */
		D3D12_HEAP_TYPE heapType;
	};

	inline GPUBuffer::GPUBuffer(GPUBufferCreateInfo&& createInfo) noexcept
		: d3dResource(std::move(createInfo.d3dResource))
		, heapType(createInfo.heapType)
	{
		ASSERT_FMT(this->d3dResource.Get(), "d3dResource가 nullptr입니다.");
	}

	inline U64 GPUBuffer::GetSizeInBytes() const noexcept
	{
		ASSERT_FMT(d3dResource.Get(), "d3dResource가 nullptr입니다.");

		return d3dResource->GetDesc().Width;
	}

	inline D3D12_HEAP_TYPE GPUBuffer::GetD3DHeapType() const noexcept
	{
		return heapType;
	}

	inline D3D12_GPU_VIRTUAL_ADDRESS GPUBuffer::GetGPUVirtualAddress() const noexcept
	{
		ASSERT_FMT(d3dResource.Get(), "d3dResource가 nullptr입니다.");

		return d3dResource->GetGPUVirtualAddress();
	}

	inline ID3D12Resource& GPUBuffer::GetD3DResource() const noexcept
	{
		ASSERT_FMT(d3dResource.Get(), "d3dResource가 nullptr입니다.");

		return *d3dResource.Get();
	}
}
