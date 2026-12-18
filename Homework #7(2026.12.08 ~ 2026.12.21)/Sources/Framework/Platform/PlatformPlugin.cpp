/**
 * @file
 * @brief 시간, 디스플레이 및 이벤트 엔진 서브시스템의 일괄 설치 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlatformPlugin.hpp"

#include "../Core/Engine.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"

#include "DisplaySubsystem.hpp"
#include "EventSubsystem.hpp"
#include "TimeSubsystem.hpp"

namespace TUK
{
	SystemStatus PlatformPlugin::OnInstall(SystemContext& context)
	{
		Engine& engine = context.GetEngine();

		if (!engine.AddSubsystem<TimeSubsystem>())
		{
			LOG_ERROR("시간 서브시스템을 추가하지 못했습니다.");
			return SystemStatus::FAILURE;
		}

		if (!engine.AddSubsystem<DisplaySubsystem>())
		{
			LOG_ERROR("디스플레이 서브시스템을 추가하지 못했습니다.");
			return SystemStatus::FAILURE;
		}

		if (!engine.AddSubsystem<EventSubsystem>())
		{
			LOG_ERROR("이벤트 서브시스템을 추가하지 못했습니다.");
			return SystemStatus::FAILURE;
		}

		return SystemStatus::CONTINUE;
	}

	void PlatformPlugin::OnUninstall([[maybe_unused]] SystemContext& context)
	{
	}
}
