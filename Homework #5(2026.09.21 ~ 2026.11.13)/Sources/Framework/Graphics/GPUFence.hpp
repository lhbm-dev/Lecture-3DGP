#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

namespace TUK
{
	class GPUDevice;

	/**
	 * @class GPUFence
	 * @brief 그래픽 장치 제출 완료를 기다리는 데 필요한 다이렉트3디 12 펜스 상태를 관리합니다.
	 */
	class GPUFence
	{
	public:
		/**
		 * @brief `GPUFence` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param d3dFence 다이렉트3디 펜스
		 */
		explicit GPUFence(Microsoft::WRL::ComPtr<ID3D12Fence> d3dFence) noexcept;

		GPUFence(const GPUFence&) = delete;
		GPUFence& operator=(const GPUFence&) = delete;

		GPUFence(GPUFence&&) noexcept = default;
		GPUFence& operator=(GPUFence&&) noexcept = default;

		/**
		 * @brief 마지막으로 요청한 펜스 값에 도달할 때까지 기다립니다.
		 */
		void Wait() const;

		/**
		 * @brief 지정한 장치의 명령 큐에 다음 펜스 값을 기록하도록 요청합니다.
		 * @param[in] device 펜스 신호를 예약할 명령 큐가 있는 장치
		 */
		void Signal(const GPUDevice& device);

		/**
		 * @brief 마지막으로 요청한 펜스 값에 도달했는지 확인합니다.
		 * @return 장치의 펜스 완료 값이 마지막 요청 값에 도달했는지 여부
		 */
		[[nodiscard]] bool IsCompleted() const noexcept;

	private:
		/**
		 * @brief 다이렉트3디 펜스.
		 */
		Microsoft::WRL::ComPtr<ID3D12Fence> d3dFence;

		/**
		 * @brief 완료 여부를 판정할 마지막 신호 값.
		 */
		U64 fenceValue;
	};

	inline GPUFence::GPUFence(Microsoft::WRL::ComPtr<ID3D12Fence> d3dFence) noexcept
		: d3dFence(std::move(d3dFence))
		, fenceValue(0)
	{
		ASSERT_FMT(this->d3dFence.Get(), "d3dFence가 nullptr입니다.");
	}
}
