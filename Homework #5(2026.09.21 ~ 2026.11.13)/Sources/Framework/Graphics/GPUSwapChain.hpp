/**
 * @file
 * @brief 출력 창의 뒷면 버퍼와 깊이 버퍼를 관리하는 스왑 체인 래퍼를 선언합니다.
 */

#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

#include "GPUTarget.hpp"
#include "GPUTexture2D.hpp"

namespace TUK
{
	/**
	 * @struct GPUSwapChainCreateInfo
	 * @brief 스왑 체인의 백 버퍼, 깊이 버퍼 및 디스크립터 관련 생성 정보를 정의합니다.
	 */
	struct GPUSwapChainCreateInfo final
	{
		/**
		 * @brief DXGI 스왑 체인.
		 */
		Microsoft::WRL::ComPtr<IDXGISwapChain4> dxgiSwapChain;

		/**
		 * @brief 각 뒷면 버퍼의 렌더 타깃 뷰를 저장하는 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvHeap;

		/**
		 * @brief 깊이·스텐실 뷰를 저장하는 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvHeap;

		/**
		 * @brief 해당 창의 프레임을 그릴 때 사용할 깊이·스텐실 텍스처.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> depthStencil;

		/**
		 * @brief 화면에 표시할 프레임을 번갈아 그리는 뒷면 버퍼 목록.
		 */
		std::vector<GPUTexture2D> backBuffers;

		/**
		 * @brief 렌더 타깃 뷰 디스크립터 크기.
		 */
		U32 rtvDescriptorSize = 0;
	};

	/**
	 * @class GPUSwapChain
	 * @brief 출력 창의 백 버퍼 및 깊이 버퍼를 관리하고 프레임 표시를 제공합니다.
	 */
	class GPUSwapChain
	{
	public:
		/**
		 * @brief 지정한 생성 정보로 프레임을 출력할 창과 색상·깊이 버퍼를 구성합니다.
		 * @param[in,out] createInfo 프레임을 출력할 창과 색상·깊이 버퍼를 정할 생성 정보
		 */
		explicit GPUSwapChain(GPUSwapChainCreateInfo&& createInfo) noexcept;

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
		 * @brief DXGI 스왑 체인을 반환합니다.
		 * @return DXGI 스왑 체인 참조
		 */
		[[nodiscard]] IDXGISwapChain4& GetDXGISwapChain() const noexcept;

	private:
		/**
		 * @brief DXGI 스왑 체인.
		 */
		Microsoft::WRL::ComPtr<IDXGISwapChain4> dxgiSwapChain;

		/**
		 * @brief 각 뒷면 버퍼의 렌더 타깃 뷰를 저장하는 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvHeap;

		/**
		 * @brief 렌더 타깃 뷰 디스크립터 크기.
		 */
		UINT rtvDescriptorSize;

		/**
		 * @brief 깊이·스텐실 뷰를 저장하는 힙.
		 */
		Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvHeap;

		/**
		 * @brief 해당 창의 프레임을 그릴 때 사용할 깊이·스텐실 텍스처.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> depthStencil;

		/**
		 * @brief 화면에 표시할 프레임을 번갈아 그리는 뒷면 버퍼 목록.
		 */
		std::vector<GPUTexture2D> backBuffers;
	};

	inline GPUSwapChain::GPUSwapChain(GPUSwapChainCreateInfo&& createInfo) noexcept
		: dxgiSwapChain(std::move(createInfo.dxgiSwapChain))
		, rtvHeap(std::move(createInfo.rtvHeap))
		, dsvHeap(std::move(createInfo.dsvHeap))
		, depthStencil(std::move(createInfo.depthStencil))
		, backBuffers(std::move(createInfo.backBuffers))
		, rtvDescriptorSize(createInfo.rtvDescriptorSize)
	{
		ASSERT_FMT(this->dxgiSwapChain.Get(), "dxgiSwapChain이 nullptr입니다.");
		ASSERT_FMT(this->rtvHeap.Get(), "rtvHeap이 nullptr입니다.");
		ASSERT_FMT(this->dsvHeap.Get(), "dsvHeap이 nullptr입니다.");
		ASSERT_FMT(this->depthStencil.Get(), "depthStencil이 nullptr입니다.");
	}

	inline IDXGISwapChain4& GPUSwapChain::GetDXGISwapChain() const noexcept
	{
		ASSERT_FMT(dxgiSwapChain.Get(), "dxgiSwapChain이 nullptr입니다.");
		return *dxgiSwapChain.Get();
	}
}
