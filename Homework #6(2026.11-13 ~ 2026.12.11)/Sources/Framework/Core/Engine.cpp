/**
 * @file
 * @brief 앱 실행과 엔진 프레임 생명주기 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Engine.hpp"

#include "App.hpp"
#include "Assert.hpp"
#include "SystemContext.hpp"

namespace TUK
{
	I32 Engine::Run(App* target)
	{
		ASSERT_FMT(target, "실행할 App이 nullptr입니다.");

		app = target;
		SystemContext systemContext(*this, *app);

		const SystemStatus engineStartupStatus = Startup(systemContext);
		if (engineStartupStatus != SystemStatus::CONTINUE)
		{
			Shutdown(systemContext);
			app = nullptr;
			return std::to_underlying(engineStartupStatus);
		}

		const SystemStatus appStartupStatus = app->Startup(systemContext);
		if (appStartupStatus != SystemStatus::CONTINUE)
		{
			app->Shutdown(systemContext);
			Shutdown(systemContext);
			app = nullptr;
			return std::to_underlying(appStartupStatus);
		}

		while (true)
		{
			const SystemStatus routineStatus = Routine(systemContext);
			if (routineStatus != SystemStatus::CONTINUE)
			{
				app->Shutdown(systemContext);
				Shutdown(systemContext);

				app = nullptr;
				return std::to_underlying(routineStatus);
			}
		}

		std::unreachable();
	}

	SystemStatus Engine::Startup(SystemContext& context)
	{
		return System::Startup(context);
	}

	SystemStatus Engine::Routine(SystemContext& context)
	{
		const SystemStatus preTickStatus = PreTick(context);
		if (preTickStatus != SystemStatus::CONTINUE)
		{
			return preTickStatus;
		}

		const SystemStatus tickStatus = Tick(context);
		if (tickStatus != SystemStatus::CONTINUE)
		{
			return tickStatus;
		}

		const SystemStatus appStatus = app->Routine(context);
		if (appStatus != SystemStatus::CONTINUE)
		{
			return appStatus;
		}

		const SystemStatus postTickStatus = PostTick(context);
		if (postTickStatus != SystemStatus::CONTINUE)
		{
			return postTickStatus;
		}

		return SystemStatus::CONTINUE;
	}

	void Engine::Shutdown(SystemContext& context)
	{
		System::Shutdown(context);
	}

	SystemStatus Engine::PreTick(SystemContext& context)
	{
		return RunSubsystemStep(context, &EngineSubsystem::OnPreTick);
	}

	SystemStatus Engine::Tick(SystemContext& context)
	{
		return RunSubsystemStep(context, &EngineSubsystem::OnTick);
	}

	SystemStatus Engine::PostTick(SystemContext& context)
	{
		return RunSubsystemStep(context, &EngineSubsystem::OnPostTick);
	}
}
