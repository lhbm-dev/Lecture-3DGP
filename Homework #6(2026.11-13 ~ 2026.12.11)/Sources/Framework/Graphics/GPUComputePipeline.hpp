/**
 * @file
 * @brief 컴퓨트 파이프라인의 Direct3D 12 파이프라인 상태 객체 소유와 조회 인터페이스를 선언합니다.
 */

#pragma once

#include <wrl/client.h>

#include "../Core/Types.hpp"

namespace TUK
{
	/**
	 * @class GPUComputePipeline
	 * @brief 컴퓨트 파이프라인의 Direct3D 12 파이프라인 상태 객체 소유와 조회 기능을 제공합니다.
	 */
	class GPUComputePipeline
	{
	public:
		/**
		 * @brief 지정한 Direct3D 12 컴퓨트 파이프라인 상태 객체로 인스턴스를 초기화합니다.
		 * @param[in] pipelineState 소유권을 이전할 Direct3D 12 파이프라인 상태 객체
		 */
		explicit GPUComputePipeline(Microsoft::WRL::ComPtr<ID3D12PipelineState> pipelineState) noexcept;

		GPUComputePipeline(const GPUComputePipeline&) = delete;
		GPUComputePipeline& operator=(const GPUComputePipeline&) = delete;

		GPUComputePipeline(GPUComputePipeline&&) noexcept = default;
		GPUComputePipeline& operator=(GPUComputePipeline&&) noexcept = default;

		/**
		 * @brief 내부 Direct3D 12 컴퓨트 파이프라인 상태 객체를 반환합니다.
		 * @return Direct3D 12 파이프라인 상태 객체 참조
		 */
		[[nodiscard]] ID3D12PipelineState& GetD3DPipelineState() const noexcept;

	private:
		/**
		 * @brief 소유 중인 Direct3D 12 컴퓨트 파이프라인 상태 객체.
		 */
		Microsoft::WRL::ComPtr<ID3D12PipelineState> d3dPipelineState;
	};
}
