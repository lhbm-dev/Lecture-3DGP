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

		if (const SystemStatus status = Startup(systemContext); status != SystemStatus::CONTINUE)
		{
			Shutdown(systemContext);
			app = nullptr;
			return std::to_underlying(status);
		}

		if (const SystemStatus status = app->Startup(systemContext); status != SystemStatus::CONTINUE)
		{
			app->Shutdown(systemContext);
			Shutdown(systemContext);
			app = nullptr;
			return std::to_underlying(status);
		}

		while (true)
		{
			if (SystemStatus status = Routine(systemContext); status != SystemStatus::CONTINUE)
			{
				app->Shutdown(systemContext);
				Shutdown(systemContext);

				app = nullptr;
				return std::to_underlying(status);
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
		if (SystemStatus status = PreTick(context); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (SystemStatus status = Tick(context); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (SystemStatus status = app->Routine(context); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		if (SystemStatus status = PostTick(context); status != SystemStatus::CONTINUE)
		{
			return status;
		}

		return SystemStatus::CONTINUE;
	}

	void Engine::Shutdown(SystemContext& context)
	{
		System::Shutdown(context);
	}

	SystemStatus Engine::PreTick(SystemContext& context)
	{
		for (EngineSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnPreTick(context); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus Engine::Tick(SystemContext& context)
	{
		for (EngineSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnTick(context); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus Engine::PostTick(SystemContext& context)
	{
		for (EngineSubsystem* subsystem : GetSubsystems())
		{
			if (const SystemStatus status = subsystem->OnPostTick(context); status != SystemStatus::CONTINUE)
			{
				return status;
			}
		}

		return SystemStatus::CONTINUE;
	}
}
