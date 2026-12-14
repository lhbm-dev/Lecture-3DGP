/**
 * @file
 * @brief Direct3D 12 그래픽 파이프라인 상태 보관 래퍼를 선언합니다.
 */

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
		 * @brief 지정한 Direct3D 12 파이프라인 상태 객체를 보관하는 래퍼를 생성합니다.
		 * @param[in] d3dPipelineState 래핑할 Direct3D 12 파이프라인 상태 포인터
		 */
		explicit GPUGraphicsPipelineState(Microsoft::WRL::ComPtr<ID3D12PipelineState> d3dPipelineState) noexcept;

		GPUGraphicsPipelineState(const GPUGraphicsPipelineState&) = delete;
		GPUGraphicsPipelineState& operator=(const GPUGraphicsPipelineState&) = delete;

		GPUGraphicsPipelineState(GPUGraphicsPipelineState&&) noexcept = default;
		GPUGraphicsPipelineState& operator=(GPUGraphicsPipelineState&&) noexcept = default;

		/**
		 * @brief Direct3D 12 파이프라인 상태를 반환합니다.
		 * @return Direct3D 12 파이프라인 상태 참조
		 */
		[[nodiscard]] ID3D12PipelineState& GetD3DPipelineState() const noexcept;

	private:
		/**
		 * @brief Direct3D 12 파이프라인 상태.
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
