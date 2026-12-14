/**
 * @file
 * @brief 그래픽 파이프라인의 Direct3D 12 파이프라인 상태 객체 소유 및 조회 인터페이스를 선언합니다.
 */

#pragma once

#include <wrl/client.h>

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

namespace TUK
{
	/**
	 * @class GPUGraphicsPipeline
	 * @brief 그래픽 파이프라인의 Direct3D 12 파이프라인 상태 객체 소유 및 조회 기능을 제공합니다.
	 */
	class GPUGraphicsPipeline
	{
	public:
		/**
		 * @brief 지정한 Direct3D 12 파이프라인 상태로 해당 그래픽 파이프라인을 생성합니다.
		 * @param[in] pipelineState 소유할 Direct3D 12 파이프라인 상태 객체
		 */
		explicit GPUGraphicsPipeline(Microsoft::WRL::ComPtr<ID3D12PipelineState> pipelineState) noexcept;

		GPUGraphicsPipeline(const GPUGraphicsPipeline&) = delete;
		GPUGraphicsPipeline& operator=(const GPUGraphicsPipeline&) = delete;

		GPUGraphicsPipeline(GPUGraphicsPipeline&&) noexcept = default;
		GPUGraphicsPipeline& operator=(GPUGraphicsPipeline&&) noexcept = default;

		/**
		 * @brief 소유 중인 Direct3D 12 파이프라인 상태 객체를 반환합니다.
		 * @return Direct3D 12 파이프라인 상태 객체 참조
		 */
		[[nodiscard]] ID3D12PipelineState& GetD3DPipelineState() const noexcept;

	private:
		/**
		 * @brief 그래픽 파이프라인의 Direct3D 12 파이프라인 상태 객체.
		 */
		Microsoft::WRL::ComPtr<ID3D12PipelineState> d3dPipelineState;
	};

	inline GPUGraphicsPipeline::GPUGraphicsPipeline(Microsoft::WRL::ComPtr<ID3D12PipelineState> pipelineState) noexcept
		: d3dPipelineState(std::move(pipelineState))
	{
		ASSERT_FMT(this->d3dPipelineState.Get(), "d3dPipelineState가 nullptr입니다.");
	}

	inline ID3D12PipelineState& GPUGraphicsPipeline::GetD3DPipelineState() const noexcept
	{
		ASSERT_FMT(d3dPipelineState.Get(), "d3dPipelineState가 nullptr입니다.");
		return *d3dPipelineState.Get();
	}
}
