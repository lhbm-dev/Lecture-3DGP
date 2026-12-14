/**
 * @file
 * @brief 게임 코드용 프레임 시간 및 배율 조회 래퍼 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Time.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 게임 시간 조회에 사용할 시간 서브시스템.
	 */
	const TimeSubsystem* timeSubsystem = nullptr;
}

void Time::Initialize(const TimeSubsystem* subsystem) noexcept
{
	timeSubsystem = subsystem;
}

void Time::Release() noexcept
{
	timeSubsystem = nullptr;
}

const TimeSubsystem* Time::GetSubsystem() noexcept
{
	return timeSubsystem;
}

F32 Time::GetTimeScale() noexcept
{
	return timeSubsystem->GetTimeScale();
}

F32 Time::GetDeltaTime() noexcept
{
	return timeSubsystem->GetDeltaTime();
}

F32 Time::GetUnscaledDeltaTime() noexcept
{
	return timeSubsystem->GetUnscaledDeltaTime();
}

F32 Time::GetFixedDeltaTime() noexcept
{
	return timeSubsystem->GetFixedDeltaTime();
}

F32 Time::GetUnscaledFixedDeltaTime() noexcept
{
	return timeSubsystem->GetUnscaledFixedDeltaTime();
}
