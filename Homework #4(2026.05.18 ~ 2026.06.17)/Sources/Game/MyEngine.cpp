/**
 * @file
 * @brief `MyEngine`의 디스플레이·렌더·이벤트 서브시스템 등록 절차를 정의합니다.
 */

#include "Precompiled.hpp"
#include "MyEngine.hpp"

#include "Framework/Platform.hpp"
#include "Framework/Graphics.hpp"

using namespace TUK;

SystemStatus MyEngine::Startup()
{
	AddSubsystem<DisplaySubsystem>();

	EventSubsystem* eventSubsystem = AddSubsystem<EventSubsystem>();

	RenderSubsystem* renderSubsystem = AddSubsystem<RenderSubsystem>();
	eventSubsystem->AddListener<DisplayCreateEvent>(renderSubsystem, &RenderSubsystem::OnDisplayCreated);
	eventSubsystem->AddListener<DisplayCloseEvent>(renderSubsystem, &RenderSubsystem::OnDisplayClosed);

	return Engine::Startup();
}
