/**
 * @file
 * @brief 프레임 시간 측정, 시간 배율 적용 및 고정 스텝 시간 누적 동작을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TimeSubsystem.hpp"

namespace TUK
{
	TimeSubsystem::TimeSubsystem() noexcept
		: EngineSubsystem(0)
	{
	}

	F32 TimeSubsystem::GetTotalTime() const noexcept
	{
		return static_cast<F32>(totalTime);
	}

	F32 TimeSubsystem::GetTimeScale() const noexcept
	{
		return timeScale;
	}

	void TimeSubsystem::SetTimeScale(F32 value) noexcept
	{
		timeScale = value;
	}

	U32 TimeSubsystem::GetFixedStep() const noexcept
	{
		return maxFixedStepsPerFrame;
	}

	void TimeSubsystem::SetFixedStep(U32 value) noexcept
	{
		maxFixedStepsPerFrame = value;
	}

	F32 TimeSubsystem::GetDeltaTime() const noexcept
	{
		return static_cast<F32>(deltaTime) * timeScale;
	}

	F32 TimeSubsystem::GetUnscaledDeltaTime() const noexcept
	{
		return static_cast<F32>(deltaTime);
	}

	F32 TimeSubsystem::GetFixedDeltaTime() const noexcept
	{
		return static_cast<F32>(fixedDeltaTime) * timeScale;
	}

	F32 TimeSubsystem::GetUnscaledFixedDeltaTime() const noexcept
	{
		return static_cast<F32>(fixedDeltaTime);
	}

	U32 TimeSubsystem::GetFrameCount() const noexcept
	{
		return frameCount;
	}

	SystemStatus TimeSubsystem::OnStartup([[maybe_unused]] SystemContext& context) noexcept
	{
		LARGE_INTEGER frequency{};
		if (!QueryPerformanceFrequency(&frequency) || frequency.QuadPart <= 0 || !QueryPerformanceCounter(&startTime))
		{
			return SystemStatus::FAILURE;
		}

		secondsPerCount = 1.0 / static_cast<F64>(frequency.QuadPart);

		previousTime = startTime;

		deltaTime = 0.0;
		totalTime = 0.0;

		frameCount = 0;

		fixedAccumulator = 0.0;
		fixedSteps = 0;

		return SystemStatus::CONTINUE;
	}

	SystemStatus TimeSubsystem::OnPreTick([[maybe_unused]] SystemContext& context) noexcept
	{
		LARGE_INTEGER now{};
		if (!QueryPerformanceCounter(&now))
		{
			return SystemStatus::FAILURE;
		}

		deltaTime = (frameCount == 0 || now.QuadPart < previousTime.QuadPart)
						? 0.0
						: static_cast<F64>(now.QuadPart - previousTime.QuadPart) * secondsPerCount;
		totalTime = static_cast<F64>(now.QuadPart - startTime.QuadPart) * secondsPerCount;
		previousTime = now;

		++frameCount;

		if (timeScale > 0.0f)
		{
			fixedAccumulator += deltaTime;
		}

		fixedSteps = 0;

		return SystemStatus::CONTINUE;
	}

	SystemStatus TimeSubsystem::OnTick([[maybe_unused]] SystemContext& context) noexcept
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus TimeSubsystem::OnPostTick([[maybe_unused]] SystemContext& context) noexcept
	{
		return SystemStatus::CONTINUE;
	}

	void TimeSubsystem::OnShutdown([[maybe_unused]] SystemContext& context) noexcept
	{
	}

	bool TimeSubsystem::ShouldFixedStep() noexcept
	{
		if (timeScale <= 0.0f)
		{
			return false;
		}

		if (fixedSteps >= maxFixedStepsPerFrame)
		{
			fixedAccumulator = std::fmod(fixedAccumulator, fixedDeltaTime);
			return false;
		}

		if (fixedAccumulator < fixedDeltaTime)
		{
			return false;
		}

		fixedAccumulator -= fixedDeltaTime;
		++fixedSteps;

		return true;
	}
}
