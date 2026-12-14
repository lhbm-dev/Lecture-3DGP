/**
 * @file
 * @brief 프레임 시간, 시간 배율과 고정 스텝 누적 시간을 관리하는 서브시스템을 선언합니다.
 */

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include "../Core/EngineSubsystem.hpp"

namespace TUK
{
	class App;

	/**
	 * @class TimeSubsystem
	 * @brief 프레임 시간, 시간 배율 및 고정 스텝 누적 시간을 제공합니다.
	 */
	class TimeSubsystem : public EngineSubsystem
	{
		friend class App;

	public:
		TimeSubsystem() noexcept;

		/**
		 * @brief 시간 서브시스템을 시작한 뒤 누적된 시간을 반환합니다.
		 * @return 시작 시점부터 누적한 시간
		 */
		[[nodiscard]] F32 GetTotalTime() const noexcept;

		/**
		 * @brief 프레임 경과 시간에 적용하는 배율을 반환합니다.
		 * @return 프레임 경과 시간에 적용할 배율
		 */
		[[nodiscard]] F32 GetTimeScale() const noexcept;

		/**
		 * @brief 지정한 값으로 프레임 경과 시간에 적용할 배율을 설정합니다.
		 * @param[in] value 프레임 경과 시간에 적용할 배율
		 */
		void SetTimeScale(F32 value) noexcept;

		/**
		 * @brief 한 프레임에서 허용하는 고정 갱신 횟수의 상한을 반환합니다.
		 * @return 프레임당 고정 갱신 최대 횟수
		 */
		[[nodiscard]] U32 GetFixedStep() const noexcept;

		/**
		 * @brief 한 프레임에서 실행할 고정 갱신 횟수의 상한을 지정한 값으로 설정합니다.
		 * @param[in] value 프레임당 고정 갱신 최대 횟수
		 */
		void SetFixedStep(U32 value) noexcept;

		/**
		 * @brief 시간 배율을 적용한 이번 프레임의 경과 시간을 반환합니다.
		 * @return 프레임 경과 시간에 시간 배율을 곱한 값
		 */
		[[nodiscard]] F32 GetDeltaTime() const noexcept;

		/**
		 * @brief 시간 배율을 적용하지 않은 실제 프레임 경과 시간을 반환합니다.
		 * @return 시간 배율을 적용하지 않은 프레임 경과 시간(초)
		 */
		[[nodiscard]] F32 GetUnscaledDeltaTime() const noexcept;

		/**
		 * @brief 고정 갱신 한 단계에 사용하는 시간 간격을 반환합니다.
		 * @return 고정 갱신 한 단계의 시간 간격
		 */
		[[nodiscard]] F32 GetFixedDeltaTime() const noexcept;

		/**
		 * @brief 시간 배율을 적용하지 않은 고정 갱신 단계의 시간 간격을 반환합니다.
		 * @return 시간 배율을 적용하지 않은 고정 간격 시간(초)
		 */
		[[nodiscard]] F32 GetUnscaledFixedDeltaTime() const noexcept;

		/**
		 * @brief 시간 서브시스템이 시작한 이후 처리된 누적 프레임 수를 반환합니다.
		 * @return 누적 렌더링 프레임 수
		 */
		[[nodiscard]] U32 GetFrameCount() const noexcept;

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @return 시계 정보 조회 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus OnStartup() noexcept override;

		/**
		 * @brief 프레임의 엔진 처리 시작 시 호출됩니다.
		 * @return 시각 조회 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus OnPreTick() noexcept override;

		/**
		 * @brief 앱의 프레임 갱신에 앞서 엔진의 일반 처리 단계에서 호출됩니다.
		 * @return 계속 진행 상태
		 */
		SystemStatus OnTick() noexcept override;

		/**
		 * @brief 앱의 프레임 갱신이 끝난 뒤 호출됩니다.
		 * @return 계속 진행 상태
		 */
		SystemStatus OnPostTick() noexcept override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 */
		void OnShutdown() noexcept override;

	private:
		/**
		 * @brief 고정 간격 단계 실행 조건을 충족하는지 확인합니다.
		 * @return 고정 갱신에 필요한 시간의 누적 여부
		 */
		[[nodiscard]] bool ShouldFixedStep() noexcept;

		/**
		 * @brief 시간 서브시스템 초기화 시점의 고해상도 타이머 카운트.
		 */
		LARGE_INTEGER startTime{};

		/**
		 * @brief 직전 프레임 갱신 시점의 고해상도 타이머 카운트.
		 */
		LARGE_INTEGER previousTime{};

		/**
		 * @brief 시작 시점부터 누적된 시간(초).
		 */
		F64 totalTime = 0.0;

		/**
		 * @brief 시계의 계수 한 단위를 초로 환산하는 값.
		 */
		F64 secondsPerCount = 0.0;

		/**
		 * @brief 이전 갱신 이후 경과 시간(초).
		 */
		F64 deltaTime = 0.0;

		/**
		 * @brief 프레임 경과 시간에 곱할 시간 배율.
		 */
		F32 timeScale = 1.0f;

		/**
		 * @brief 고정 갱신 단계의 시간 간격.
		 */
		F64 fixedDeltaTime = 1.0 / 60.0;

		/**
		 * @brief 아직 고정 갱신에 소비되지 않은 누적 시간.
		 */
		F64 fixedAccumulator = 0.0;

		/**
		 * @brief 한 프레임에서 실행할 고정 갱신 최대 횟수.
		 */
		U32 maxFixedStepsPerFrame = 5;

		/**
		 * @brief 이번 프레임에서 남은 고정 갱신 실행 횟수.
		 */
		U32 fixedSteps = 0;

		/**
		 * @brief 시작 이후 누적된 프레임 수.
		 */
		U32 frameCount = 0;
	};
}
