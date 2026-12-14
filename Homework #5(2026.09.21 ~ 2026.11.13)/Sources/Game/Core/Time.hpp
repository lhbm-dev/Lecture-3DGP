/**
 * @file
 * @brief 게임에서 사용하는 프레임 시간 정보 조회 함수를 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"

namespace Time
{
	/**
	 * @brief 게임 코드에서 사용할 시간 서브시스템을 연결합니다.
	 * @param[in] subsystem 연결할 시간 서브시스템 포인터
	 */
	void Initialize(const TUK::TimeSubsystem* subsystem) noexcept;

	/**
	 * @brief 연결된 시간 서브시스템 참조를 해제합니다.
	 */
	void Release() noexcept;

	/**
	 * @brief 현재 연결된 시간 서브시스템을 반환합니다.
	 * @return 시간 서브시스템 포인터
	 * @retval nullptr 초기화되지 않았거나 해제된 경우
	 */
	[[nodiscard]] const TUK::TimeSubsystem* GetSubsystem() noexcept;

	/**
	 * @brief 현재 적용 중인 시간 배율을 반환합니다.
	 * @return 시간 진행 배율
	 */
	[[nodiscard]] TUK::F32 GetTimeScale() noexcept;

	/**
	 * @brief 시간 배율이 반영된 현재 프레임 경과 시간을 반환합니다.
	 * @return 스케일이 적용된 프레임 델타 시간(초)
	 */
	[[nodiscard]] TUK::F32 GetDeltaTime() noexcept;

	/**
	 * @brief 시간 배율을 무시한 실제 현재 프레임 경과 시간을 반환합니다.
	 * @return 스케일을 적용하지 않은 프레임 델타 시간(초)
	 */
	[[nodiscard]] TUK::F32 GetUnscaledDeltaTime() noexcept;

	/**
	 * @brief 시간 배율이 반영된 고정 갱신 시간 간격을 반환합니다.
	 * @return 스케일이 적용된 고정 갱신 간격(초)
	 */
	[[nodiscard]] TUK::F32 GetFixedDeltaTime() noexcept;

	/**
	 * @brief 시간 배율을 무시한 실제 고정 갱신 시간 간격을 반환합니다.
	 * @return 스케일을 적용하지 않은 고정 갱신 간격(초)
	 */
	[[nodiscard]] TUK::F32 GetUnscaledFixedDeltaTime() noexcept;
}
