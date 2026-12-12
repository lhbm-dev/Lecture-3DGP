/**
 * @file
 * @brief 게임에서 사용하는 프레임 시간 정보에 대한 접근을 제공합니다.
 */

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"

namespace Time
{
	void Initialize(const TUK::TimeSubsystem* subsystem) noexcept;
	void Release() noexcept;

	[[nodiscard]] const TUK::TimeSubsystem* GetSubsystem() noexcept;

	[[nodiscard]] TUK::F32 GetTimeScale() noexcept;

	[[nodiscard]] TUK::F32 GetDeltaTime() noexcept;
	[[nodiscard]] TUK::F32 GetUnscaledDeltaTime() noexcept;

	[[nodiscard]] TUK::F32 GetFixedDeltaTime() noexcept;
	[[nodiscard]] TUK::F32 GetUnscaledFixedDeltaTime() noexcept;
}
