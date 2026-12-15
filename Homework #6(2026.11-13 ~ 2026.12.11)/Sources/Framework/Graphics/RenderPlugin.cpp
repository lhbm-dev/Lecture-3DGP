/**
 * @file
 * @brief 렌더링 서브시스템 등록과 디스플레이 이벤트 연결 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "RenderPlugin.hpp"

#include "../Core/Engine.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"

#include "../Platform/DisplayEvents.hpp"
#include "../Platform/EventSubsystem.hpp"

#include "RenderSubsystem.hpp"

namespace TUK
{
	SystemStatus RenderPlugin::OnInstall(SystemContext& context)
	{
		EventSubsystem* eventSubsystem = context.GetEngineSubsystem<EventSubsystem>();
		if (!eventSubsystem)
		{
			LOG_ERROR("이벤트 서브시스템을 가져오지 못했습니다.");
			return SystemStatus::FAILURE;
		}

		RenderSubsystem* renderSubsystem = context.GetEngine().AddSubsystem<RenderSubsystem>();
		if (!renderSubsystem)
		{
			LOG_ERROR("렌더링 서브시스템을 추가하지 못했습니다.");
			return SystemStatus::FAILURE;
		}

		displayCreateListenerId =
			eventSubsystem->AddListener<DisplayCreateEvent>(renderSubsystem, &RenderSubsystem::OnDisplayCreate);
		displayCloseListenerId =
			eventSubsystem->AddListener<DisplayCloseEvent>(renderSubsystem, &RenderSubsystem::OnDisplayClose);

		return SystemStatus::CONTINUE;
	}

	void RenderPlugin::OnUninstall(SystemContext& context)
	{
		if (EventSubsystem* eventSubsystem = context.GetEngineSubsystem<EventSubsystem>())
		{
			if (displayCreateListenerId != 0)
			{
				eventSubsystem->RemoveListener<DisplayCreateEvent>(displayCreateListenerId);
			}

			if (displayCloseListenerId != 0)
			{
				eventSubsystem->RemoveListener<DisplayCloseEvent>(displayCloseListenerId);
			}
		}

		displayCreateListenerId = 0;
		displayCloseListenerId = 0;
	}
}
