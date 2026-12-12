#pragma once

#include <expected>
#include <string>
#include <utility>

#include <wrl/client.h>

#include <directx/d3d12.h>

#include "../Core/Common.hpp"

namespace TUK
{
	class GPUDevice;

	/**
	 * @class GPUGraphicsPipelineState
	 * @brief 그래픽 셰이더와 고정 기능 상태를 묶어 그래픽 장치에 바인딩할 상태를 제공합니다.
	 */
	class GPUGraphicsPipelineState
	{
	public:
		~GPUGraphicsPipelineState() noexcept = default;

		GPUGraphicsPipelineState(const GPUGraphicsPipelineState&) = delete;
		GPUGraphicsPipelineState& operator=(const GPUGraphicsPipelineState&) = delete;

		GPUGraphicsPipelineState(GPUGraphicsPipelineState&&) noexcept = default;
		GPUGraphicsPipelineState& operator=(GPUGraphicsPipelineState&&) noexcept = default;

		/**
		 * @brief 다이렉트3디 파이프라인 상태를 반환합니다.
		 * @return 다이렉트3디 파이프라인 상태 참조
		 */
		[[nodiscard]] ID3D12PipelineState& GetD3DPipelineState() const noexcept;

		/**
		 * @brief `GPUGraphicsPipelineState`를 생성합니다.
		 * @param[in] device 장치
		 * @param[in] description `description`
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] static std::expected<GPUGraphicsPipelineState, std::string> Create(
			const GPUDevice&                          device,
			const D3D12_GRAPHICS_PIPELINE_STATE_DESC& description);

	private:
		/**
		 * @brief `GPUGraphicsPipelineState` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param d3dPipelineState 다이렉트3디 파이프라인 상태
		 */
		explicit GPUGraphicsPipelineState(ComPtr<ID3D12PipelineState> d3dPipelineState) noexcept;

		/**
		 * @brief 다이렉트3디 파이프라인 상태.
		 */
		ComPtr<ID3D12PipelineState> d3dPipelineState;
	};

	inline ID3D12PipelineState& GPUGraphicsPipelineState::GetD3DPipelineState() const noexcept
	{
		return *d3dPipelineState.Get();
	}

	inline GPUGraphicsPipelineState::GPUGraphicsPipelineState(ComPtr<ID3D12PipelineState> d3dPipelineState) noexcept
		: d3dPipelineState(std::move(d3dPipelineState))
	{
	}
}
