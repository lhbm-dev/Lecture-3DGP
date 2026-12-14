/**
 * @file
 * @brief 스왑 체인의 버퍼 준비, 크기 변경 및 화면 표시 동작을 정의합니다.
 */

#include "Precompiled.hpp"
#include "GPUSwapChain.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

namespace TUK
{
	void GPUSwapChain::Present() const
	{
		ASSERT_FMT(dxgiSwapChain.Get(), "dxgiSwapChain이 nullptr입니다.");

		dxgiSwapChain->Present(1, 0);
	}

	GPUTarget GPUSwapChain::GetGPUCurrentTarget() const noexcept
	{
		ASSERT_FMT(dxgiSwapChain.Get(), "dxgiSwapChain이 nullptr입니다.");
		ASSERT_FMT(rtvHeap.Get(), "rtvHeap이 nullptr입니다.");
		ASSERT_FMT(dsvHeap.Get(), "dsvHeap이 nullptr입니다.");

		const U32                           index = dxgiSwapChain->GetCurrentBackBufferIndex();
		const CD3DX12_CPU_DESCRIPTOR_HANDLE rtvHandle(
			rtvHeap->GetCPUDescriptorHandleForHeapStart(),
			static_cast<INT>(index),
			rtvDescriptorSize);

		const GPUTexture2D& texture = backBuffers[index];
		return GPUTarget(
			GPUTargetCreateInfo{ .texture = &texture,
								 .rtvHandle = rtvHandle,
								 .dsvHandle = dsvHeap->GetCPUDescriptorHandleForHeapStart(),
								 .format = texture.GetD3DResource().GetDesc().Format });
	}
}
