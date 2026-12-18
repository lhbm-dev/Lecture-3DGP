/**
 * @file
 * @brief 컴퓨트 파이프라인의 Direct3D 12 파이프라인 상태 객체 소유와 조회 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "GPUComputePipeline.hpp"

#include "../Core/Assert.hpp"

namespace TUK
{
	GPUComputePipeline::GPUComputePipeline(Microsoft::WRL::ComPtr<ID3D12PipelineState> pipelineState) noexcept
		: d3dPipelineState(std::move(pipelineState))
	{
		ASSERT_FMT(this->d3dPipelineState.Get(), "d3dPipelineState가 nullptr입니다.");
	}

	ID3D12PipelineState& GPUComputePipeline::GetD3DPipelineState() const noexcept
	{
		ASSERT_FMT(d3dPipelineState.Get(), "d3dPipelineState가 nullptr입니다.");

		return *d3dPipelineState.Get();
	}
}
