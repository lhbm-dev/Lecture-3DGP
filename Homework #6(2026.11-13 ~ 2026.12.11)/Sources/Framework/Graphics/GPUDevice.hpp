/**
 * @file
 * @brief Direct3D 12 장치의 생성 정보와 GPU 리소스 생성 인터페이스를 선언합니다.
 */

#pragma once

#include <wrl/client.h>

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

namespace TUK
{
	class Display;
	class GPUBuffer;
	class GPUCommandBuffer;
	class GPUComputePipeline;
	class GPUFence;
	class GPUGraphicsPipeline;
	class GPUMesh;
	class GPUSwapChain;

	/**
	 * @struct GPUDeviceCreateInfo
	 * @brief 장치 래퍼에서 사용하는 Direct3D 12 객체와 공용 실행 상태를 정의합니다.
	 */
	struct GPUDeviceCreateInfo final
	{
		/**
		 * @brief 스왑 체인 생성과 어댑터 열거에 사용하는 DXGI 팩토리.
		 */
		Microsoft::WRL::ComPtr<IDXGIFactory6> dxgiFactory;

		/**
		 * @brief GPU 리소스와 파이프라인을 생성하는 Direct3D 12 장치.
		 */
		Microsoft::WRL::ComPtr<ID3D12Device> d3dDevice;

		/**
		 * @brief 기록된 명령 목록을 제출하는 Direct3D 12 직접 명령 큐.
		 */
		Microsoft::WRL::ComPtr<ID3D12CommandQueue> d3dCommandQueue;

		/**
		 * @brief 그래픽 파이프라인들이 공유하는 Direct3D 12 루트 시그니처.
		 */
		Microsoft::WRL::ComPtr<ID3D12RootSignature> d3dRootSignature;
	};

	/**
	 * @class GPUDevice
	 * @brief Direct3D 12 버퍼, 명령 버퍼, 스왑 체인 및 파이프라인 생성 기능을 제공합니다.
	 */
	class GPUDevice
	{
	public:
		/**
		 * @brief 지정한 생성 정보로 렌더링 자원과 명령 큐를 관리하는 GPU 장치를 초기화합니다.
		 * @param[in] createInfo GPU 장치 구성에 필요한 Direct3D 12 객체 생성 정보
		 */
		explicit GPUDevice(GPUDeviceCreateInfo&& createInfo) noexcept;

		GPUDevice(const GPUDevice&) = delete;
		GPUDevice& operator=(const GPUDevice&) = delete;

		GPUDevice(GPUDevice&&) noexcept = default;
		GPUDevice& operator=(GPUDevice&&) noexcept = default;

		/**
		 * @brief 지정한 힙 유형과 크기로 GPU 버퍼를 생성합니다.
		 * @param[in] heapType 버퍼가 할당될 Direct3D 12 힙 유형
		 * @param[in] sizeInBytes 생성할 버퍼의 바이트 단위 크기
		 * @param[in] initialState 생성 직후 버퍼의 초기 리소스 상태
		 * @param[in] flags 버퍼 사용 용도를 지정하는 리소스 플래그
		 * @return 생성한 GPU 버퍼, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<GPUBuffer, std::string> CreateBuffer(
			D3D12_HEAP_TYPE       heapType,
			U64                   sizeInBytes,
			D3D12_RESOURCE_STATES initialState = D3D12_RESOURCE_STATE_COMMON,
			D3D12_RESOURCE_FLAGS  flags = D3D12_RESOURCE_FLAG_NONE) const;

		/**
		 * @brief 지정한 바이트 데이터를 담은 업로드 힙 버퍼를 생성합니다.
		 * @param[in] data 업로드 버퍼에 복사할 초기 바이트 데이터
		 * @return 생성한 업로드 버퍼, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<GPUBuffer, std::string> CreateUploadBuffer(std::span<const std::byte> data) const;

		/**
		 * @brief 명령 기록과 제출에 사용할 새 명령 버퍼를 생성합니다.
		 * @return 생성한 명령 버퍼, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<GPUCommandBuffer, std::string> CreateCommandBuffer() const;

		/**
		 * @brief CPU·GPU 동기화에 사용할 새 펜스를 생성합니다.
		 * @return 생성한 GPU 펜스, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<GPUFence, std::string> CreateFence() const;

		/**
		 * @brief 지정한 디스플레이 창에 연결된 스왑 체인을 생성합니다.
		 * @param[in] display 스왑 체인을 연결할 대상 디스플레이
		 * @param[in] description 생성할 스왑 체인의 설정 정보
		 * @return 생성한 스왑 체인, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<GPUSwapChain, std::string> CreateSwapChain(
			const Display*               display,
			const DXGI_SWAP_CHAIN_DESC1& description) const;

		/**
		 * @brief 지정한 파이프라인 설명으로 그래픽 파이프라인 상태 객체를 생성합니다.
		 * @param[in] description 생성할 그래픽 파이프라인의 상태 설정 정보
		 * @return 생성한 그래픽 파이프라인, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<GPUGraphicsPipeline, std::string> CreateGraphicsPipeline(
			const D3D12_GRAPHICS_PIPELINE_STATE_DESC& description) const;

		/**
		 * @brief 지정한 바인딩 레이아웃으로 Direct3D 12 루트 시그니처를 생성합니다.
		 * @param[in] description 생성할 루트 시그니처의 버전 및 바인딩 레이아웃
		 * @return 생성된 루트 시그니처, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<Microsoft::WRL::ComPtr<ID3D12RootSignature>, std::string> CreateRootSignature(
			const D3D12_VERSIONED_ROOT_SIGNATURE_DESC& description) const;

		/**
		 * @brief 컴퓨트 셰이더와 루트 시그니처로 컴퓨트 파이프라인을 생성합니다.
		 * @param[in] description 컴퓨트 셰이더 바이트코드와 호환되는 루트 시그니처를 포함한 설정 정보
		 * @return 생성된 컴퓨트 파이프라인, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<GPUComputePipeline, std::string> CreateComputePipeline(
			const D3D12_COMPUTE_PIPELINE_STATE_DESC& description) const;

		/**
		 * @brief 기존 정점·인덱스 버퍼로부터 GPU 메시를 생성합니다.
		 * @param[in] vertexBuffer 정점 데이터를 보관하는 GPU 버퍼
		 * @param[in] vertexStride 정점 하나의 바이트 간격
		 * @param[in] indexBuffer 인덱스 데이터를 보관하는 GPU 버퍼
		 * @param[in] indexFormat 인덱스 원소의 DXGI 형식
		 * @param[in] primitive 정점을 해석할 프리미티브 토폴로지
		 * @return 생성한 GPU 메시, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<GPUMesh, std::string> CreateMesh(
			GPUBuffer                vertexBuffer,
			U32                      vertexStride,
			GPUBuffer                indexBuffer,
			DXGI_FORMAT              indexFormat,
			D3D12_PRIMITIVE_TOPOLOGY primitive) const;

		/**
		 * @brief 원시 정점·인덱스 바이트 데이터로부터 GPU 메시를 생성합니다.
		 * @param[in] vertexData 업로드할 정점 바이트 데이터
		 * @param[in] vertexStride 정점 하나의 바이트 간격
		 * @param[in] indexData 업로드할 인덱스 바이트 데이터
		 * @param[in] indexFormat 인덱스 원소의 DXGI 형식
		 * @param[in] primitive 정점을 해석할 프리미티브 토폴로지
		 * @return 생성한 GPU 메시, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<GPUMesh, std::string> CreateMesh(
			std::span<const std::byte> vertexData,
			U32                        vertexStride,
			std::span<const std::byte> indexData,
			DXGI_FORMAT                indexFormat,
			D3D12_PRIMITIVE_TOPOLOGY   primitive) const;

		/**
		 * @brief 내부 DXGI 팩토리 인터페이스를 반환합니다.
		 * @return DXGI 팩토리 참조
		 */
		[[nodiscard]] IDXGIFactory6& GetDXGIFactory() const noexcept;

		/**
		 * @brief 내부 Direct3D 12 장치 인터페이스를 반환합니다.
		 * @return Direct3D 12 장치 참조
		 */
		[[nodiscard]] ID3D12Device& GetD3DDevice() const noexcept;

		/**
		 * @brief 내부 Direct3D 12 명령 큐 인터페이스를 반환합니다.
		 * @return Direct3D 12 명령 큐 참조
		 */
		[[nodiscard]] ID3D12CommandQueue& GetD3DCommandQueue() const noexcept;

		/**
		 * @brief 공용 Direct3D 12 루트 시그니처 인터페이스를 반환합니다.
		 * @return Direct3D 12 루트 시그니처 참조
		 */
		[[nodiscard]] ID3D12RootSignature& GetD3DRootSignature() const noexcept;

	private:
		/**
		 * @brief 스왑 체인 생성과 어댑터 열거에 사용하는 DXGI 팩토리.
		 */
		Microsoft::WRL::ComPtr<IDXGIFactory6> dxgiFactory;

		/**
		 * @brief GPU 리소스와 파이프라인을 생성하는 Direct3D 12 장치.
		 */
		Microsoft::WRL::ComPtr<ID3D12Device> d3dDevice;

		/**
		 * @brief 기록된 명령 목록을 제출하는 Direct3D 12 명령 큐.
		 */
		Microsoft::WRL::ComPtr<ID3D12CommandQueue> d3dCommandQueue;

		/**
		 * @brief 그래픽 파이프라인들이 공유하는 Direct3D 12 루트 시그니처.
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
