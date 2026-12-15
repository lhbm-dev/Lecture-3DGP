/**
 * @file
 * @brief 프레임 경과 시간과 FPS를 측정하는 정적 타이머 클래스를 선언합니다.
 */

#pragma once

#include <chrono>

#include "Vector2D.hpp"

namespace TUK
{
	/**
	 * @class Timer
	 * @brief 프레임 사이의 경과 시간을 측정합니다.
	 */
	class Timer final
	{
		STATIC_CLASS(Timer)
	public:
		/**
		 * @brief 시간 배율을 반영한 누적 시간을 반환합니다.
		 * @return 시간 배율을 반영해 누적한 게임 시간
		 */
		[[nodiscard]] static float GetTime();

		/**
		 * @brief 시간 배율을 적용하지 않은 시간을 반환합니다.
		 * @return 시간 배율을 적용하지 않은 시간
		 */
		[[nodiscard]] static float GetUnscaledTime();

		/**
		 * @brief 시간 배율을 반영한 이번 갱신의 경과 시간을 반환합니다.
		 * @return 직전 갱신부터 경과한 시간에 시간 배율을 적용한 값
		 */
		[[nodiscard]] static float GetDeltaTime();

		/**
		 * @brief 시간 배율을 적용하지 않은 변화량 시간을 반환합니다.
		 * @return 시간 배율을 적용하지 않은 변화량 시간
		 */
		[[nodiscard]] static float GetUnscaledDeltaTime();

		/**
		 * @brief 고정 갱신 한 단계에 사용하는 시간 간격을 반환합니다.
		 * @return 고정 갱신 한 단계의 시간 간격
		 */
		[[nodiscard]] static float GetFixedDeltaTime();

		/**
		 * @brief 시간 배율을 적용하지 않은 고정 간격 변화량 시간을 반환합니다.
		 * @return 시간 배율을 적용하지 않은 고정 간격 변화량 시간
		 */
		[[nodiscard]] static float GetUnscaledFixedDeltaTime();

		/**
		 * @brief 시간 측정을 시작한 뒤 처리한 프레임 수를 반환합니다.
		 * @return 시간 측정 시작 이후 처리한 프레임 수
		 */
		[[nodiscard]] static int GetFrameCount();

		/**
		 * @brief 최근 측정 구간의 초당 프레임 수를 반환합니다.
		 * @return 최근 측정 구간의 초당 프레임 수
		 */
		[[nodiscard]] static float GetFPS();

		/**
		 * @brief 시간 측정을 초기화합니다.
		 */
		static void Initialize();

		/**
		 * @brief 현재 시각을 기준으로 프레임 경과 시간과 초당 프레임 수를 갱신합니다.
		 */
		static void Update();

	private:
		/**
		 * @brief 시간.
		 */
		static float time;

		/**
		 * @brief 시간 배율을 적용하지 않은 시간.
		 */
		static float unscaledTime;

		/**
		 * @brief 이전 갱신 이후 경과 시간.
		 */
		static float deltaTime;

		/**
		 * @brief 시간 배율을 적용하지 않은 변화량 시간.
		 */
		static float unscaledDeltaTime;

		/**
		 * @brief 고정 갱신 단계의 시간 간격.
		 */
		static float fixedDeltaTime;

		/**
		 * @brief 시간 배율을 적용하지 않은 고정 간격 변화량 시간.
		 */
		static float unscaledFixedDeltaTime;

		/**
		 * @brief 시간 스케일.
		 */
		static float timeScale;

		/**
		 * @brief 프레임 개수.
		 */
		static int frameCount;

		/**
		 * @brief 현재 측정 구간에서 집계한 프레임 수.
		 */
		static int frameCounterInCurrentSecond;

		/**
		 * @brief 최근 측정 구간에서 계산한 초당 프레임 수.
		 */
		static float fps;

		/**
		 * @brief 초당 프레임 수를 계산하는 현재 구간의 경과 시간.
		 */
		static float fpsElapsedTime;

		/**
		 * @brief 직전 프레임에서 측정한 시각.
		 */
		static std::chrono::steady_clock::time_point lastTime;

		/**
		 * @brief 타이머가 초기화되었는지 여부.
		 */
		static bool isInitialized;
	};
}
