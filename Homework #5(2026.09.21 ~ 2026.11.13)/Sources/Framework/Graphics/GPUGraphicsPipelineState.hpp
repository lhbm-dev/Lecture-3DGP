#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class GPUGraphicsPipelineState
	 * @brief 그래픽 셰이더와 고정 기능 상태를 묶어 그래픽 장치에 바인딩할 상태를 제공합니다.
	 */
	class GPUGraphicsPipelineState
	{
	public:
		/**
		 * @brief `GPUGraphicsPipelineState` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param d3dPipelineState 다이렉트3디 파이프라인 상태
		 */
		explicit GPUGraphicsPipelineState(Microsoft::WRL::ComPtr<ID3D12PipelineState> d3dPipelineState) noexcept;

		GPUGraphicsPipelineState(const GPUGraphicsPipelineState&) = delete;
		GPUGraphicsPipelineState& operator=(const GPUGraphicsPipelineState&) = delete;

		GPUGraphicsPipelineState(GPUGraphicsPipelineState&&) noexcept = default;
		GPUGraphicsPipelineState& operator=(GPUGraphicsPipelineState&&) noexcept = default;

		/**
		 * @brief 다이렉트3디 파이프라인 상태를 반환합니다.
		 * @return 다이렉트3디 파이프라인 상태 참조
		 */
		[[nodiscard]] ID3D12PipelineState& GetD3DPipelineState() const noexcept;

	private:
		/**
		 * @brief 다이렉트3디 파이프라인 상태.
		 */
		Microsoft::WRL::ComPtr<ID3D12PipelineState> d3dPipelineState;
	};

	inline GPUGraphicsPipelineState::GPUGraphicsPipelineState(
		Microsoft::WRL::ComPtr<ID3D12PipelineState> d3dPipelineState) noexcept
		: d3dPipelineState(std::move(d3dPipelineState))
	{
		ASSERT_FMT(this->d3dPipelineState.Get(), "d3dPipelineState가 nullptr입니다.");
	}

	inline ID3D12PipelineState& GPUGraphicsPipelineState::GetD3DPipelineState() const noexcept
	{
		ASSERT_FMT(d3dPipelineState.Get(), "d3dPipelineState가 nullptr입니다.");
		return *d3dPipelineState.Get();
	}
}
