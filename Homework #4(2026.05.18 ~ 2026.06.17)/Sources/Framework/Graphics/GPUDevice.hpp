/**
 * @file
 * @brief Direct3D 12 장치와 명령 큐를 관리하는 `GPUDevice` 클래스를 선언합니다.
 */

#pragma once

#include <expected>
#include <string>
#include <utility>

#include <wrl/client.h>

#include <directx/d3d12.h>
#include <dxgi1_6.h>

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class GPUDevice
	 * @brief Direct3D 12 장치, 명령 큐, DXGI 팩토리 및 기본 루트 시그니처를 제공합니다.
	 */
	class GPUDevice
	{
	public:
		~GPUDevice() noexcept = default;

		GPUDevice(const GPUDevice&) = delete;
		GPUDevice& operator=(const GPUDevice&) = delete;

		GPUDevice(GPUDevice&&) noexcept = default;
		GPUDevice& operator=(GPUDevice&&) noexcept = default;

		/**
		 * @brief DXGI 팩토리 참조를 반환합니다.
		 * @return DXGI 팩토리 참조
		 */
		[[nodiscard]] IDXGIFactory6& GetDXGIFactory() const noexcept;

		/**
		 * @brief Direct3D 12 장치 참조를 반환합니다.
		 * @return Direct3D 12 장치 참조
		 */
		[[nodiscard]] ID3D12Device& GetD3DDevice() const noexcept;

		/**
		 * @brief Direct3D 12 명령 큐 참조를 반환합니다.
		 * @return Direct3D 12 명령 큐 참조
		 */
		[[nodiscard]] ID3D12CommandQueue& GetD3DCommandQueue() const noexcept;

		/**
		 * @brief 공용 Direct3D 12 루트 시그니처 참조를 반환합니다.
		 * @return Direct3D 12 루트 시그니처 참조
		 */
		[[nodiscard]] ID3D12RootSignature& GetD3DRootSignature() const noexcept;

		/**
		 * @brief 하드웨어 어댑터로 Direct3D 12 그래픽 장치를 생성합니다.
		 * @return 성공 시 생성된 그래픽 장치, 실패 시 오류 메시지
		 */
		[[nodiscard]] static std::expected<GPUDevice, std::string> Create();

	private:
		/**
		 * @brief 생성된 Direct3D 12 및 DXGI 객체들로 장치 인스턴스를 초기화합니다.
		 * @param[in] dxgiFactory DXGI 팩토리 포인터
		 * @param[in] d3dDevice Direct3D 12 장치 포인터
		 * @param[in] d3dCommandQueue Direct3D 12 명령 큐 포인터
		 * @param[in] d3dRootSignature 공용 루트 시그니처 포인터
		 */
		explicit GPUDevice(
			ComPtr<IDXGIFactory6>       dxgiFactory,
			ComPtr<ID3D12Device>        d3dDevice,
			ComPtr<ID3D12CommandQueue>  d3dCommandQueue,
			ComPtr<ID3D12RootSignature> d3dRootSignature) noexcept;

		/**
		 * @brief DXGI 팩토리.
		 */
		ComPtr<IDXGIFactory6> dxgiFactory;

		/**
		 * @brief Direct3D 12 장치.
		 */
		ComPtr<ID3D12Device> d3dDevice;

		/**
		 * @brief Direct3D 12 명령 큐.
		 */
		ComPtr<ID3D12CommandQueue> d3dCommandQueue;

		/**
		 * @brief Direct3D 12 루트 시그니처.
		 */
		ComPtr<ID3D12RootSignature> d3dRootSignature;
	};

	inline IDXGIFactory6& GPUDevice::GetDXGIFactory() const noexcept
	{
		return *dxgiFactory.Get();
	}

	inline ID3D12Device& GPUDevice::GetD3DDevice() const noexcept
	{
		return *d3dDevice.Get();
	}

	inline ID3D12CommandQueue& GPUDevice::GetD3DCommandQueue() const noexcept
	{
		return *d3dCommandQueue.Get();
	}

	inline ID3D12RootSignature& GPUDevice::GetD3DRootSignature() const noexcept
	{
		return *d3dRootSignature.Get();
	}

	inline GPUDevice::GPUDevice(
		ComPtr<IDXGIFactory6>       dxgiFactory,
		ComPtr<ID3D12Device>        d3dDevice,
		ComPtr<ID3D12CommandQueue>  d3dCommandQueue,
		ComPtr<ID3D12RootSignature> d3dRootSignature) noexcept
		: dxgiFactory(std::move(dxgiFactory))
		, d3dDevice(std::move(d3dDevice))
		, d3dCommandQueue(std::move(d3dCommandQueue))
		, d3dRootSignature(std::move(d3dRootSignature))
	{
	}
}
