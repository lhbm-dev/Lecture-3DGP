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
		const SystemStatus earlyStatus = EarlyUpdate(context);
		if (earlyStatus != SystemStatus::CONTINUE)
		{
			return earlyStatus;
		}

		if (TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>())
		{
			while (timeSubsystem->ShouldFixedStep())
			{
				const SystemStatus fixedStatus = FixedUpdate(context);
				if (fixedStatus != SystemStatus::CONTINUE)
				{
					return fixedStatus;
				}
			}
		}
		else
		{
			const SystemStatus fixedStatus = FixedUpdate(context);
			if (fixedStatus != SystemStatus::CONTINUE)
			{
				return fixedStatus;
			}
		}

		const SystemStatus updateStatus = Update(context);
		if (updateStatus != SystemStatus::CONTINUE)
		{
			return updateStatus;
		}

		const SystemStatus lateStatus = LateUpdate(context);
		if (lateStatus != SystemStatus::CONTINUE)
		{
			return lateStatus;
		}

		return SystemStatus::CONTINUE;
	}

	void App::Shutdown(SystemContext& context)
	{
		System::Shutdown(context);
	}

	SystemStatus App::EarlyUpdate(SystemContext& context)
	{
		return RunSubsystemStep(context, &AppSubsystem::OnEarlyUpdate);
	}

	SystemStatus App::FixedUpdate(SystemContext& context)
	{
		return RunSubsystemStep(context, &AppSubsystem::OnFixedUpdate);
	}

	SystemStatus App::Update(SystemContext& context)
	{
		return RunSubsystemStep(context, &AppSubsystem::OnUpdate);
	}

	SystemStatus App::LateUpdate(SystemContext& context)
	{
		return RunSubsystemStep(context, &AppSubsystem::OnLateUpdate);
	}
}
