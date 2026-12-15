/**
 * @file
 * @brief 프레임 경과 시간과 시간 배율을 관리하는 시간 시스템을 선언합니다.
 */

#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "Singleton.hpp"

namespace TUK
{
	/**
	 * @class TimeSystem
	 * @brief 갱신에 사용할 프레임 경과 시간을 제공합니다.
	 */
	class TimeSystem : public Singleton<TimeSystem>
	{
	public:
		TimeSystem() noexcept = default;
		~TimeSystem() noexcept override = default;

		/**
		 * @brief 누적 시간과 프레임 시간 상태를 초기 상태로 되돌립니다.
		 */
		void Reset();

		/**
		 * @brief 이전 갱신 이후의 경과 시간과 누적 시간을 갱신합니다.
		 */
		void Tick();

		/**
		 * @brief 게임 시간에 적용하는 배율을 반환합니다.
		 * @return 게임 시간의 진행 속도를 정하는 배율
		 */
		[[nodiscard]] float GetTimeScale() const noexcept;

		/**
		 * @brief 지정한 값으로 게임 시간에 적용할 배율을 설정합니다.
		 * @param newTimeScale 게임 시간의 진행 속도를 정할 배율
		 */
		void SetTimeScale(float newTimeScale) noexcept;

		/**
		 * @brief 경과 시간을 반환합니다.
		 * @return 경과 시간
		 */
		[[nodiscard]] float GetElapseTime() const noexcept;

		/**
		 * @brief 이번 프레임의 게임 시간 경과량을 반환합니다.
		 * @return 시간 배율을 적용한 이번 프레임의 경과 시간
		 */
		[[nodiscard]] float GetDeltaTime() const noexcept;

		/**
		 * @brief 시간 배율을 적용하지 않은 변화량 시간을 반환합니다.
		 * @return 시간 배율을 적용하지 않은 변화량 시간
		 */
		[[nodiscard]] float GetUnscaledDeltaTime() const noexcept;

		/**
		 * @brief 고정 간격 시간을 반환합니다.
		 * @return 고정 간격 시간
		 */
		[[nodiscard]] float GetFixedTime() const noexcept;

		/**
		 * @brief 고정 간격 시간을 반환합니다.
		 * @return 고정 간격 시간 참조
		 */
		[[nodiscard]] float& GetFixedTime() noexcept;

		/**
		 * @brief 고정 갱신 한 단계에 사용하는 시간 간격을 반환합니다.
		 * @return 고정 갱신 한 단계의 시간 간격
		 */
		[[nodiscard]] float GetFixedDeltaTime() const noexcept;

		/**
		 * @brief 시간 배율을 적용하지 않은 고정 간격 변화량 시간을 반환합니다.
		 * @return 시간 배율을 적용하지 않은 고정 간격 변화량 시간
		 */
		[[nodiscard]] float GetUnscaledFixedDeltaTime() const noexcept;

	private:
		/**
		 * @brief 고정 갱신 한 단계에 사용하는 시간 간격.
		 */
		static constexpr float fixedStep{ 1.0f / 60.0f };

		/**
		 * @brief 한 프레임의 경과 시간으로 반영할 수 있는 상한.
		 */
		static constexpr float maxDeltaTime{ 0.25f };

		/**
		 * @brief 고해상도 시계의 초당 계수 횟수.
		 */
		LARGE_INTEGER frequency{};

		/**
		 * @brief 이번 경과 시간을 계산할 때 기준으로 삼는 이전 시각.
		 */
		LARGE_INTEGER lastTime{};

		/**
		 * @brief 시간 스케일.
		 */
		float timeScale{ 1.0f };

		/**
		 * @brief 경과 시간.
		 */
		float elapseTime{ 0.0f };

		/**
		 * @brief 이전 갱신 이후 경과 시간.
		 */
		float deltaTime{ 0.0f };

		/**
		 * @brief 시간 배율을 적용하지 않은 변화량 시간.
		 */
		float unscaledDeltaTime{ 0.0f };

		/**
		 * @brief 고정 간격 시간.
		 */
		float fixedTime{ 0.0f };
	};
}
