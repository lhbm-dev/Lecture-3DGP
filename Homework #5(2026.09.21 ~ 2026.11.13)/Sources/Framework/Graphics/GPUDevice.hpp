#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

namespace TUK
{
	class Display;
	class GPUBuffer;
	class GPUCommandBuffer;
	class GPUFence;
	class GPUGraphicsPipelineState;
	class GPUMesh;
	class GPUSwapChain;

	/**
	 * @struct GPUDeviceCreateInfo
	 * @brief 디바이스 래퍼에서 사용하는 다이렉트3디 12 객체와 공용 실행 상태를 정의합니다.
	 */
	struct GPUDeviceCreateInfo final
	{
		/**
		 * @brief 디엑스지아이 팩토리.
		 */
		Microsoft::WRL::ComPtr<IDXGIFactory6> dxgiFactory;

		/**
		 * @brief 다이렉트3디 장치.
		 */
		Microsoft::WRL::ComPtr<ID3D12Device> d3dDevice;

		/**
		 * @brief 다이렉트3디 명령 큐.
		 */
		Microsoft::WRL::ComPtr<ID3D12CommandQueue> d3dCommandQueue;

		/**
		 * @brief 다이렉트3디 루트 시그니처.
		 */
		Microsoft::WRL::ComPtr<ID3D12RootSignature> d3dRootSignature;
	};

	/**
	 * @class GPUDevice
	 * @brief 다이렉트3디 12의 버퍼, 명령 버퍼, 스왑 체인 및 파이프라인 생성을 제공합니다.
	 */
	class GPUDevice
	{
	public:
		/**
		 * @brief 지정한 생성 정보로 렌더링 자원과 명령 큐에 사용할 그래픽 장치을 구성합니다.
		 * @param createInfo 렌더링 자원과 명령 큐에 사용할 그래픽 장치을 정할 생성 정보
		 */
		explicit GPUDevice(GPUDeviceCreateInfo&& createInfo) noexcept;

		GPUDevice(const GPUDevice&) = delete;
		GPUDevice& operator=(const GPUDevice&) = delete;

		GPUDevice(GPUDevice&&) noexcept = default;
		GPUDevice& operator=(GPUDevice&&) noexcept = default;

		/**
		 * @brief 버퍼를 생성합니다.
		 * @param heapType 힙 유형
		 * @param sizeInBytes 바이트 단위 크기
		 * @param initialState 초기 상태
		 * @param flags 플래그
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<GPUBuffer, std::string> CreateBuffer(
			D3D12_HEAP_TYPE       heapType,
			U64                   sizeInBytes,
			D3D12_RESOURCE_STATES initialState = D3D12_RESOURCE_STATE_COMMON,
			D3D12_RESOURCE_FLAGS  flags = D3D12_RESOURCE_FLAG_NONE) const;

		/**
		 * @brief 업로드 버퍼를 생성합니다.
		 * @param[in] data 데이터
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<GPUBuffer, std::string> CreateUploadBuffer(std::span<const std::byte> data) const;

		/**
		 * @brief 명령 버퍼를 생성합니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<GPUCommandBuffer, std::string> CreateCommandBuffer() const;

		/**
		 * @brief 펜스를 생성합니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<GPUFence, std::string> CreateFence() const;

		/**
		 * @brief 스왑 체인을 생성합니다.
		 * @param[in] display 디스플레이
		 * @param[in] description `description`
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<GPUSwapChain, std::string> CreateSwapChain(
			const Display*               display,
			const DXGI_SWAP_CHAIN_DESC1& description) const;

		/**
		 * @brief 그래픽 파이프라인 상태를 생성합니다.
		 * @param[in] description `description`
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<GPUGraphicsPipelineState, std::string> CreateGraphicsPipelineState(
			const D3D12_GRAPHICS_PIPELINE_STATE_DESC& description) const;

		/**
		 * @brief 메쉬를 생성합니다.
		 * @param vertexBuffer 정점 버퍼
		 * @param vertexStride 정점 간격
		 * @param indexBuffer 인덱스 버퍼
		 * @param indexFormat 인덱스 형식
		 * @param primitive 프리미티브
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<GPUMesh, std::string> CreateMesh(
			GPUBuffer                vertexBuffer,
			U32                      vertexStride,
			GPUBuffer                indexBuffer,
			DXGI_FORMAT              indexFormat,
			D3D12_PRIMITIVE_TOPOLOGY primitive) const;

		/**
		 * @brief 메쉬를 생성합니다.
		 * @param[in] vertexData 정점 데이터
		 * @param vertexStride 정점 간격
		 * @param[in] indexData 인덱스 데이터
		 * @param indexFormat 인덱스 형식
		 * @param primitive 프리미티브
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<GPUMesh, std::string> CreateMesh(
			std::span<const std::byte> vertexData,
			U32                        vertexStride,
			std::span<const std::byte> indexData,
			DXGI_FORMAT                indexFormat,
			D3D12_PRIMITIVE_TOPOLOGY   primitive) const;

		/**
		 * @brief 디엑스지아이 팩토리를 반환합니다.
		 * @return 디엑스지아이 팩토리 참조
		 */
		[[nodiscard]] IDXGIFactory6& GetDXGIFactory() const noexcept;

		/**
		 * @brief 다이렉트3디 장치를 반환합니다.
		 * @return 다이렉트3디 장치 참조
		 */
		[[nodiscard]] ID3D12Device& GetD3DDevice() const noexcept;

		/**
		 * @brief 다이렉트3디 명령 큐를 반환합니다.
		 * @return 다이렉트3디 명령 큐 참조
		 */
		[[nodiscard]] ID3D12CommandQueue& GetD3DCommandQueue() const noexcept;

		/**
		 * @brief 다이렉트3디 루트 시그니처를 반환합니다.
		 * @return 다이렉트3디 루트 시그니처 참조
		 */
		[[nodiscard]] ID3D12RootSignature& GetD3DRootSignature() const noexcept;

	private:
		/**
		 * @brief 디엑스지아이 팩토리.
		 */
		Microsoft::WRL::ComPtr<IDXGIFactory6> dxgiFactory;

		/**
		 * @brief 다이렉트3디 장치.
		 */
		Microsoft::WRL::ComPtr<ID3D12Device> d3dDevice;

		/**
		 * @brief 다이렉트3디 명령 큐.
		 */
		Microsoft::WRL::ComPtr<ID3D12CommandQueue> d3dCommandQueue;

		/**
		 * @brief 다이렉트3디 루트 시그니처.
		 */
		Microsoft::WRL::ComPtr<ID3D12RootSignature> d3dRootSignature;
	};

	inline GPUDevice::GPUDevice(GPUDeviceCreateInfo&& createInfo) noexcept
		: dxgiFactory(std::move(createInfo.dxgiFactory))
		, d3dDevice(std::move(createInfo.d3dDevice))
		, d3dCommandQueue(std::move(createInfo.d3dCommandQueue))
		, d3dRootSignature(std::move(createInfo.d3dRootSignature))
	{
		ASSERT_FMT(this->dxgiFactory.Get(), "dxgiFactory가 nullptr입니다.");
		ASSERT_FMT(this->d3dDevice.Get(), "d3dDevice가 nullptr입니다.");
		ASSERT_FMT(this->d3dCommandQueue.Get(), "d3dCommandQueue가 nullptr입니다.");
		ASSERT_FMT(this->d3dRootSignature.Get(), "d3dRootSignature가 nullptr입니다.");
	}

	inline IDXGIFactory6& GPUDevice::GetDXGIFactory() const noexcept
	{
		ASSERT_FMT(dxgiFactory.Get(), "dxgiFactory가 nullptr입니다.");

		return *dxgiFactory.Get();
	}

	inline ID3D12Device& GPUDevice::GetD3DDevice() const noexcept
	{
		ASSERT_FMT(d3dDevice.Get(), "d3dDevice가 nullptr입니다.");

		return *d3dDevice.Get();
	}

	inline ID3D12CommandQueue& GPUDevice::GetD3DCommandQueue() const noexcept
	{
		ASSERT_FMT(d3dCommandQueue.Get(), "d3dCommandQueue가 nullptr입니다.");

		return *d3dCommandQueue.Get();
	}

	inline ID3D12RootSignature& GPUDevice::GetD3DRootSignature() const noexcept
	{
		ASSERT_FMT(d3dRootSignature.Get(), "d3dRootSignature가 nullptr입니다.");

		return *d3dRootSignature.Get();
	}
}
