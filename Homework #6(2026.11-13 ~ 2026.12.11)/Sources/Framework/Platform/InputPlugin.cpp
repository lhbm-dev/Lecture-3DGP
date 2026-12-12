#include "Precompiled.hpp"
#include "InputPlugin.hpp"

#include "../Core/App.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"

#include "DisplayEvents.hpp"
#include "EventSubsystem.hpp"
#include "InputEvents.hpp"
#include "InputSubsystem.hpp"

namespace TUK
{
	SystemStatus InputPlugin::OnInstall(SystemContext& systemContext)
	{
		EventSubsystem* eventSubsystem = systemContext.GetEngineSubsystem<EventSubsystem>();
		if (!eventSubsystem)
		{
			LOG_ERROR("이벤트 서브시스템을 가져오지 못했습니다.");
			return SystemStatus::FAILURE;
		}

		InputSubsystem* inputSubsystem = systemContext.GetApp().AddSubsystem<InputSubsystem>();
		if (!inputSubsystem)
		{
			LOG_ERROR("입력 서브시스템을 추가하지 못했습니다.");
			return SystemStatus::FAILURE;
		}

		inputActivationListenerId =
			eventSubsystem->AddListener<InputActivationEvent>(inputSubsystem, &InputSubsystem::OnInputActivation);
		displayCreateListenerId =
			eventSubsystem->AddListener<DisplayCreateEvent>(inputSubsystem, &InputSubsystem::OnDisplayCreate);
		displayCloseListenerId =
			eventSubsystem->AddListener<DisplayCloseEvent>(inputSubsystem, &InputSubsystem::OnDisplayClose);
		displayFocusListenerId =
			eventSubsystem->AddListener<DisplayFocusEvent>(inputSubsystem, &InputSubsystem::OnDisplayFocus);

		return SystemStatus::CONTINUE;
	}

	void InputPlugin::OnUninstall(SystemContext& systemContext)
	{
		if (EventSubsystem* eventSubsystem = systemContext.GetEngineSubsystem<EventSubsystem>())
		{
			if (inputActivationListenerId != 0)
			{
				eventSubsystem->RemoveListener<InputActivationEvent>(inputActivationListenerId);
			}
			if (displayCreateListenerId != 0)
			{
				eventSubsystem->RemoveListener<DisplayCreateEvent>(displayCreateListenerId);
			}
			if (displayCloseListenerId != 0)
			{
				eventSubsystem->RemoveListener<DisplayCloseEvent>(displayCloseListenerId);
			}
			if (displayFocusListenerId != 0)
			{
				eventSubsystem->RemoveListener<DisplayFocusEvent>(displayFocusListenerId);
			}
		}

		inputActivationListenerId = 0;
		displayCreateListenerId = 0;
		displayCloseListenerId = 0;
		displayFocusListenerId = 0;
	}
}
