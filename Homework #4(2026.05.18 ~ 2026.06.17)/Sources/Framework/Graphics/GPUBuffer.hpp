/**
 * @file
 * @brief 그래픽 장치 버퍼 자원을 래핑하는 `GPUBuffer` 클래스를 선언합니다.
 */

#pragma once

#include <cstddef>
#include <expected>
#include <span>
#include <string>
#include <utility>

#include <wrl/client.h>

#include <directx/d3d12.h>

#include "../Core/Common.hpp"

namespace TUK
{
	class GPUDevice;

	/**
	 * @class GPUBuffer
	 * @brief 그래픽 장치 버퍼의 크기와 주소를 제공하고 힙 종류에 따라 중앙 처리 장치 읽기 또는 쓰기를 지원합니다.
	 */
	class GPUBuffer
	{
	public:
		~GPUBuffer() noexcept = default;

		GPUBuffer(const GPUBuffer&) = delete;
		GPUBuffer& operator=(const GPUBuffer&) = delete;

		GPUBuffer(GPUBuffer&&) noexcept = default;
		GPUBuffer& operator=(GPUBuffer&&) noexcept = default;

		/**
		 * @brief 버퍼의 지정한 오프셋에 데이터를 기록합니다.
		 * @param[in] data 기록할 바이트 데이터 범위
		 * @param[in] offset 버퍼 내 쓰기 시작 바이트 오프셋
		 * @return 성공 시 빈 결과, 실패 시 오류 메시지
		 */
		[[nodiscard]] std::expected<void, std::string> Write(std::span<const U8> data, U64 offset = 0);

		/**
		 * @brief 버퍼의 지정한 오프셋에서 데이터를 읽습니다.
		 * @param[out] data 읽은 바이트를 저장할 출력 버퍼 범위
		 * @param[in] offset 버퍼 내 읽기 시작 바이트 오프셋
		 * @return 성공 시 빈 결과, 실패 시 오류 메시지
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
		 * @brief Direct3D 12 리소스 참조를 반환합니다.
		 * @return Direct3D 12 리소스 참조
		 */
		[[nodiscard]] ID3D12Resource& GetD3DResource() const noexcept;

		/**
		 * @brief 지정한 힙 유형과 크기로 GPU 버퍼를 생성합니다.
		 * @param[in] device 버퍼를 생성할 그래픽 장치
		 * @param[in] heapType 할당할 Direct3D 12 힙 유형
		 * @param[in] sizeInBytes 생성할 버퍼의 바이트 크기
		 * @param[in] initialState 초기 리소스 상태
		 * @param[in] flags 리소스 생성 플래그
		 * @return 성공 시 생성된 GPU 버퍼, 실패 시 오류 메시지
		 */
		[[nodiscard]] static std::expected<GPUBuffer, std::string> Create(
			const GPUDevice&      device,
			D3D12_HEAP_TYPE       heapType,
			U64                   sizeInBytes,
			D3D12_RESOURCE_STATES initialState = D3D12_RESOURCE_STATE_COMMON,
			D3D12_RESOURCE_FLAGS  flags = D3D12_RESOURCE_FLAG_NONE);

		/**
		 * @brief 초기 데이터를 담은 업로드용 GPU 버퍼를 생성합니다.
		 * @param[in] device 버퍼를 생성할 그래픽 장치
		 * @param[in] data 업로드 버퍼에 복사할 초기 바이트 데이터
		 * @return 성공 시 생성된 업로드 버퍼, 실패 시 오류 메시지
		 */
		[[nodiscard]] static std::expected<GPUBuffer, std::string> CreateUpload(
			const GPUDevice&           device,
			std::span<const std::byte> data);

	private:
		/**
		 * @brief Direct3D 12 리소스와 힙 유형으로 버퍼 객체를 초기화합니다.
		 * @param[in] d3dResource 생성된 Direct3D 12 리소스 포인터
		 * @param[in] heapType 할당된 Direct3D 12 힙 유형
		 */
		GPUBuffer(ComPtr<ID3D12Resource> d3dResource, D3D12_HEAP_TYPE heapType) noexcept;

		/**
		 * @brief 그래픽 장치 메모리 자원을 나타내는 Direct3D 12 리소스.
		 */
		ComPtr<ID3D12Resource> d3dResource;

		/**
		 * @brief 힙 유형.
		 */
		D3D12_HEAP_TYPE heapType;
	};

	inline U64 GPUBuffer::GetSizeInBytes() const noexcept
	{
		return d3dResource->GetDesc().Width;
	}

	inline D3D12_HEAP_TYPE GPUBuffer::GetD3DHeapType() const noexcept
	{
		return heapType;
	}

	inline D3D12_GPU_VIRTUAL_ADDRESS GPUBuffer::GetGPUVirtualAddress() const noexcept
	{
		return d3dResource->GetGPUVirtualAddress();
	}

	inline ID3D12Resource& GPUBuffer::GetD3DResource() const noexcept
	{
		return *d3dResource.Get();
	}

	inline GPUBuffer::GPUBuffer(ComPtr<ID3D12Resource> d3dResource, D3D12_HEAP_TYPE heapType) noexcept
		: d3dResource(std::move(d3dResource))
		, heapType(heapType)
	{
	}
}
