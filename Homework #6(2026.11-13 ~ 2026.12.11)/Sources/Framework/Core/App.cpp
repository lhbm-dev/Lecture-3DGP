/**
 * @file
 * @brief 게임 측 서브시스템 관리와 프레임 갱신 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "App.hpp"

#include "../Platform/TimeSubsystem.hpp"

#include "Engine.hpp"
#include "SystemContext.hpp"

namespace TUK
{
	SystemStatus App::Startup(SystemContext& context)
	{
		return System::Startup(context);
	}

	SystemStatus App::Routine(SystemContext& context)
	{
		if (SystemStatus status = EarlyUpdate(context); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>())
		{
			while (timeSubsystem->ShouldFixedStep())
			{
				if (SystemStatus status = FixedUpdate(context); status != SystemStatus::CONTINUE)
				{
					return status;
				}
			}
		}
		else if (SystemStatus status = FixedUpdate(context); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (SystemStatus status = Update(context); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (SystemStatus status = LateUpdate(context); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		return SystemStatus::CONTINUE;
	}

	void App::Shutdown(SystemContext& context)
	{
		System::Shutdown(context);
	}

	SystemStatus App::EarlyUpdate(SystemContext& context)
	{
		for (AppSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnEarlyUpdate(context); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus App::FixedUpdate(SystemContext& context)
	{
		for (AppSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnFixedUpdate(context); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus App::Update(SystemContext& context)
	{
		for (AppSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnUpdate(context); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus App::LateUpdate(SystemContext& context)
	{
		for (AppSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnLateUpdate(context); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}
}
