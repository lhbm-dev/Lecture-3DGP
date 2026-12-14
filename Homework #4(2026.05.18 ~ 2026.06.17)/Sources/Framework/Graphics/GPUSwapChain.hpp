/**
 * @file
 * @brief 창 뒷면 버퍼와 깊이 버퍼를 관리하는 `GPUSwapChain` 클래스를 선언합니다.
 */

#pragma once

#include <expected>
#include <memory_resource>
#include <string>
#include <utility>
#include <vector>

#include <wrl/client.h>

#include <directx/d3d12.h>
#include <dxgi1_6.h>

#include "../Core/Common.hpp"

#include "GPUTarget.hpp"
#include "GPUTexture.hpp"

namespace TUK
{
	class Display;
	class GPUDevice;

	/**
	 * @class GPUSwapChain
	 * @brief 출력 창의 백 버퍼 및 깊이 버퍼를 관리하고 프레임 표시를 제공합니다.
	 */
	class GPUSwapChain
	{
	public:
		~GPUSwapChain() noexcept = default;

		GPUSwapChain(const GPUSwapChain&) = delete;
		GPUSwapChain& operator=(const GPUSwapChain&) = delete;

		GPUSwapChain(GPUSwapChain&&) noexcept = default;
		GPUSwapChain& operator=(GPUSwapChain&&) noexcept = default;

		/**
		 * @brief 현재 그리기가 끝난 뒷면 버퍼를 화면에 표시합니다.
		 */
		void Present() const;

		/**
		 * @brief 현재 프레임을 그릴 뒷면 버퍼의 렌더링 대상을 반환합니다.
		 * @return 현재 뒷면 버퍼와 해당 깊이·스텐실 자원을 사용하는 렌더링 대상
		 */
		[[nodiscard]] GPUTarget GetCurrentBackBufferTarget() const noexcept;

		/**
		 * @brief DXGI 스왑 체인 참조를 반환합니다.
		 * @return DXGI 스왑 체인 참조
		 */
		[[nodiscard]] IDXGISwapChain4& GetDXGISwapChain() const noexcept;

		/**
		 * @brief 디스플레이 창에 연결된 스왑 체인과 깊이·스텐실 버퍼를 생성합니다.
		 * @param[in] device 스왑 체인 리소스를 생성할 그래픽 장치
		 * @param[in] display 출력 대상 윈도우를 보유한 디스플레이
		 * @param[in] description 스왑 체인 생성 서술 구조체
		 * @return 성공 시 생성된 GPU 스왑 체인, 실패 시 오류 메시지
		 */
		[[nodiscard]] static std::expected<GPUSwapChain, std::string> Create(
			const GPUDevice&             device,
			const Display&               display,
			const DXGI_SWAP_CHAIN_DESC1& description);

	private:
		/**
		 * @brief DXGI 스왑 체인과 서술자 힙·뒷면 버퍼 목록으로 인스턴스를 초기화합니다.
		 * @param[in] dxgiSwapChain DXGI 스왑 체인 포인터
		 * @param[in] rtvHeap 렌더 타깃 뷰 서술자 힙 포인터
		 * @param[in] dsvHeap 깊이·스텐실 뷰 서술자 힙 포인터
		 * @param[in] depthStencil 깊이·스텐실 리소스 포인터
		 * @param[in,out] backBuffers 뒷면 버퍼 텍스처 목록
		 * @param[in] rtvDescriptorSize 렌더 타깃 뷰 서술자 크기
		 */
		GPUSwapChain(
			ComPtr<IDXGISwapChain4>      dxgiSwapChain,
			ComPtr<ID3D12DescriptorHeap> rtvHeap,
			ComPtr<ID3D12DescriptorHeap> dsvHeap,
			ComPtr<ID3D12Resource>       depthStencil,
			std::vector<GPUTexture>&&    backBuffers,
			U32                          rtvDescriptorSize) noexcept;

		/**
		 * @brief DXGI 스왑 체인.
		 */
		ComPtr<IDXGISwapChain4> dxgiSwapChain;

		/**
		 * @brief 각 뒷면 버퍼의 렌더 타깃 뷰를 저장하는 서술자 힙.
		 */
		ComPtr<ID3D12DescriptorHeap> rtvHeap;

		/**
		 * @brief 깊이·스텐실 뷰를 저장하는 서술자 힙.
		 */
		ComPtr<ID3D12DescriptorHeap> dsvHeap;

		/**
		 * @brief 해당 창의 프레임을 그릴 때 사용할 깊이·스텐실 텍스처.
		 */
		ComPtr<ID3D12Resource> depthStencil;

		/**
		 * @brief 화면에 표시할 프레임을 번갈아 그리는 뒷면 버퍼 목록.
		 */
		std::vector<GPUTexture> backBuffers;

		/**
		 * @brief 렌더 타깃 뷰 디스크립터 크기.
		 */
		U32 rtvDescriptorSize;
	};

	inline IDXGISwapChain4& GPUSwapChain::GetDXGISwapChain() const noexcept
	{
		return *dxgiSwapChain.Get();
	}

	inline GPUSwapChain::GPUSwapChain(
		ComPtr<IDXGISwapChain4>      dxgiSwapChain,
		ComPtr<ID3D12DescriptorHeap> rtvHeap,
		ComPtr<ID3D12DescriptorHeap> dsvHeap,
		ComPtr<ID3D12Resource>       depthStencil,
		std::vector<GPUTexture>&&    backBuffers,
		U32                          rtvDescriptorSize) noexcept
		: dxgiSwapChain(std::move(dxgiSwapChain))
		, rtvHeap(std::move(rtvHeap))
		, dsvHeap(std::move(dsvHeap))
		, depthStencil(std::move(depthStencil))
		, backBuffers(std::move(backBuffers))
		, rtvDescriptorSize(rtvDescriptorSize)
	{
	}
}
