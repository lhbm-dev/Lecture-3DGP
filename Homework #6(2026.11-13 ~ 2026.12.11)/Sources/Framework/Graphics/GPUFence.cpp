/**
 * @file
 * @brief GPU 명령 실행 완료 동기화를 위한 Direct3D 12 펜스 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "GPUFence.hpp"

#include "../Core/Assert.hpp"

#include "GPUDevice.hpp"

namespace TUK
{
	void GPUFence::Wait() const
	{
		ASSERT_FMT(d3dFence.Get(), "d3dFence가 nullptr입니다.");

		const U64 completedValue = d3dFence->GetCompletedValue();
		if (completedValue < fenceValue)
		{
			d3dFence->SetEventOnCompletion(fenceValue, nullptr);
		}
	}

	void GPUFence::Signal(const GPUDevice& device)
	{
		ASSERT_FMT(d3dFence.Get(), "d3dFence가 nullptr입니다.");

		const U64 nextFenceValue = fenceValue + 1;
		device.GetD3DCommandQueue().Signal(d3dFence.Get(), nextFenceValue);

		fenceValue = nextFenceValue;
	}

	bool GPUFence::IsCompleted() const noexcept
	{
		ASSERT_FMT(d3dFence.Get(), "d3dFence가 nullptr입니다.");

		const U64 completedValue = d3dFence->GetCompletedValue();
		return completedValue != std::numeric_limits<U64>::max() && completedValue >= fenceValue;
	}
}
