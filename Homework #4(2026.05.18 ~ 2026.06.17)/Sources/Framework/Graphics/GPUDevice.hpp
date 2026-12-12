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
	 * @brief 다이렉트3디 12의 버퍼, 명령 버퍼, 스왑 체인 및 파이프라인 생성을 제공합니다.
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

		/**
		 * @brief `GPUDevice`를 생성합니다.
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] static std::expected<GPUDevice, std::string> Create();

	private:
		/**
		 * @brief `GPUDevice` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param dxgiFactory 디엑스지아이 팩토리
		 * @param d3dDevice 다이렉트3디 장치
		 * @param d3dCommandQueue 다이렉트3디 명령 큐
		 * @param d3dRootSignature 다이렉트3디 루트 시그니처
		 */
		explicit GPUDevice(
			ComPtr<IDXGIFactory6>       dxgiFactory,
			ComPtr<ID3D12Device>        d3dDevice,
			ComPtr<ID3D12CommandQueue>  d3dCommandQueue,
			ComPtr<ID3D12RootSignature> d3dRootSignature) noexcept;

		/**
		 * @brief 디엑스지아이 팩토리.
		 */
		ComPtr<IDXGIFactory6> dxgiFactory;

		/**
		 * @brief 다이렉트3디 장치.
		 */
		ComPtr<ID3D12Device> d3dDevice;

		/**
		 * @brief 다이렉트3디 명령 큐.
		 */
		ComPtr<ID3D12CommandQueue> d3dCommandQueue;

		/**
		 * @brief 다이렉트3디 루트 시그니처.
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
