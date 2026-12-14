/**
 * @file
 * @brief GPU 명령 실행 완료 동기화를 위한 Direct3D 12 펜스 제어 인터페이스를 선언합니다.
 */

#pragma once

#include <wrl/client.h>

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

namespace TUK
{
	class GPUDevice;

	/**
	 * @class GPUFence
	 * @brief GPU 명령 실행 완료 동기화를 위한 Direct3D 12 펜스 제어 기능을 제공합니다.
	 */
	class GPUFence
	{
	public:
		/**
		 * @brief 지정한 Direct3D 12 펜스 객체로 동기화 인스턴스를 초기화합니다.
		 * @param[in] fence 소유권을 이전할 Direct3D 12 펜스 객체
		 */
		explicit GPUFence(Microsoft::WRL::ComPtr<ID3D12Fence> fence) noexcept;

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
		 * @brief CPU·GPU 동기화에 사용하는 Direct3D 12 펜스 객체.
		 */
		Microsoft::WRL::ComPtr<ID3D12Fence> d3dFence;

		/**
		 * @brief 완료 여부를 판정할 마지막 신호 값.
		 */
		U64 fenceValue;
	};

	inline GPUFence::GPUFence(Microsoft::WRL::ComPtr<ID3D12Fence> fence) noexcept
		: d3dFence(std::move(fence))
		, fenceValue(0)
	{
		ASSERT_FMT(this->d3dFence.Get(), "d3dFence가 nullptr입니다.");
	}
}
