#pragma once

#include <wrl/client.h>

#include "../Core/Types.hpp"

namespace TUK
{
	/**
	 * @class GPUComputePipeline
	 * @brief 컴퓨트 파이프라인의 다이렉트3디 12 파이프라인 상태 객체 소유권을 관리합니다.
	 */
	class GPUComputePipeline
	{
	public:
		explicit GPUComputePipeline(Microsoft::WRL::ComPtr<ID3D12PipelineState> pipelineState) noexcept;

		GPUComputePipeline(const GPUComputePipeline&) = delete;
		GPUComputePipeline& operator=(const GPUComputePipeline&) = delete;

		GPUComputePipeline(GPUComputePipeline&&) noexcept = default;
		GPUComputePipeline& operator=(GPUComputePipeline&&) noexcept = default;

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
}
