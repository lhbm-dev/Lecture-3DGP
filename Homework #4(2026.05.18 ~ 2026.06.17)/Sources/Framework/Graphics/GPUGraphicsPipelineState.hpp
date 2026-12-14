/**
 * @file
 * @brief 그래픽 파이프라인 상태 객체를 래핑하는 `GPUGraphicsPipelineState` 클래스를 선언합니다.
 */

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
		 * @brief Direct3D 12 파이프라인 상태 참조를 반환합니다.
		 * @return Direct3D 12 파이프라인 상태 참조
		 */
		[[nodiscard]] ID3D12PipelineState& GetD3DPipelineState() const noexcept;

		/**
		 * @brief 그래픽 파이프라인 상태 서술자로 파이프라인 객체를 생성합니다.
		 * @param[in] device 파이프라인 상태를 생성할 그래픽 장치
		 * @param[in] description 그래픽 파이프라인 상태 서술 구조체
		 * @return 성공 시 생성된 그래픽 파이프라인 상태, 실패 시 오류 메시지
		 */
		[[nodiscard]] static std::expected<GPUGraphicsPipelineState, std::string> Create(
			const GPUDevice&                          device,
			const D3D12_GRAPHICS_PIPELINE_STATE_DESC& description);

	private:
		/**
		 * @brief Direct3D 12 파이프라인 상태 포인터로 인스턴스를 초기화합니다.
		 * @param[in] d3dPipelineState 생성된 Direct3D 12 파이프라인 상태 포인터
		 */
		explicit GPUGraphicsPipelineState(ComPtr<ID3D12PipelineState> d3dPipelineState) noexcept;

		/**
		 * @brief Direct3D 12 파이프라인 상태.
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
