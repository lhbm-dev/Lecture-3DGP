/**
 * @file
 * @brief 게임의 월드 전환 시점과 화면 페이드 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "MyWorldSubsystem.hpp"

#include "Framework/Core.hpp"

using namespace TUK;

bool MyWorldSubsystem::RequestWorldChange(World* targetWorld)
{
	World* currentWorld = GetCurrentWorld();
	if (!currentWorld || !currentWorld->IsEntered() || !CanRequestWorldChange(targetWorld))
	{
		return false;
	}

	if (worldTransition.IsActive())
	{
		return false;
	}

	fadeTargetWorld = targetWorld;
	worldTransition.Open();
	return true;
}

SystemStatus MyWorldSubsystem::OnStartup(SystemContext& context)
{
	OnWorldEnterCompleted() += std::bind_front(&MyWorldSubsystem::OnWorldEntered, this);
	OnWorldExitCompleted() += std::bind_front(&MyWorldSubsystem::OnWorldExited, this);
	return WorldSubsystem::OnStartup(context);
}

SystemStatus MyWorldSubsystem::OnUpdate(SystemContext& context)
{
	const SystemStatus status = WorldSubsystem::OnUpdate(context);
	if (status != SystemStatus::CONTINUE)
	{
		return status;
	}

	const bool wasCovering = worldTransition.GetState() == TransitionState::OPEN;
	worldTransition.Update(context);
	if (wasCovering && worldTransition.GetState() == TransitionState::OPEN_COMPLETE)
	{
		OnFadeCovered();
	}

	return SystemStatus::CONTINUE;
}

void MyWorldSubsystem::PostRender(SystemContext& context)
{
	WorldSubsystem::PostRender(context);
	worldTransition.Render(context);
}

void MyWorldSubsystem::OnFadeCovered()
{
	World* queuedWorld = std::exchange(fadeTargetWorld, nullptr);
	if (queuedWorld && WorldSubsystem::RequestWorldChange(queuedWorld))
	{
		return;
	}

	if (queuedWorld)
	{
		LOG_ERROR("페이드 후 월드 전환을 예약하지 못했습니다.");
	}

	worldTransition.Close();
}

void MyWorldSubsystem::OnWorldEntered([[maybe_unused]] const World* enteredWorld)
{
	if (worldTransition.GetState() == TransitionState::OPEN_COMPLETE)
	{
		worldTransition.Close();
	}
}

void MyWorldSubsystem::OnWorldExited([[maybe_unused]] const World* exitedWorld) noexcept
{
	fadeTargetWorld = nullptr;
}
