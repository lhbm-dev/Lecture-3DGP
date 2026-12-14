/**
 * @file
 * @brief 게임 측 서브시스템 관리와 프레임 갱신 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "App.hpp"

#include "../Platform/TimeSubsystem.hpp"

#include "Engine.hpp"

namespace TUK
{
	SystemStatus App::Startup()
	{
		instance = this;
		return System::Startup();
	}

	SystemStatus App::Routine()
	{
		if (SystemStatus status = EarlyUpdate(); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (TimeSubsystem* timeSubsystem = Engine::GetInstance().GetSubsystem<TimeSubsystem>())
		{
			while (timeSubsystem->ShouldFixedStep())
			{
				if (SystemStatus status = FixedUpdate(); status != SystemStatus::CONTINUE)
				{
					return status;
				}
			}
		}
		else if (SystemStatus status = FixedUpdate(); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (SystemStatus status = Update(); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (SystemStatus status = LateUpdate(); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		return SystemStatus::CONTINUE;
	}

	void App::Shutdown()
	{
		System::Shutdown();
		instance = nullptr;
	}

	SystemStatus App::EarlyUpdate()
	{
		for (AppSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnEarlyUpdate(); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus App::FixedUpdate()
	{
		for (AppSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnFixedUpdate(); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus App::Update()
	{
		for (AppSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnUpdate(); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus App::LateUpdate()
	{
		for (AppSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnLateUpdate(); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}
}
