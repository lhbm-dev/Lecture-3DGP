/**
 * @file
 * @brief 월드 등록·전환 관리와 현재 월드의 프레임 진행 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "WorldSubsystem.hpp"

#include <utility>

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

#include "Entity.hpp"
#include "World.hpp"

namespace TUK
{
	World* WorldSubsystem::AddWorld(std::unique_ptr<World> world)
	{
		ASSERT_FMT(world, "world이 nullptr입니다.");
		ASSERT_FMT(!currentWorld, "currentWorld가 이미 설정되어 있습니다.");

		World* result = world.get();
		worlds.push_back(std::move(world));
		result->AttachToSubsystem(this);
		return result;
	}

	bool WorldSubsystem::RequestWorldChange(World* targetWorld)
	{
		if (!CanRequestWorldChange(targetWorld))
		{
			return false;
		}

		pendingWorldChange = targetWorld;
		return true;
	}

	void WorldSubsystem::ExitWorld()
	{
		pendingWorldChange.emplace(nullptr);
	}

	void WorldSubsystem::PreRender(SystemContext& context)
	{
		if (currentWorld)
		{
			currentWorld->PreRender(context);
		}
	}

	void WorldSubsystem::Render(SystemContext& context)
	{
		if (currentWorld)
		{
			currentWorld->Render(context);
		}
	}

	void WorldSubsystem::PostRender(SystemContext& context)
	{
		if (currentWorld)
		{
			currentWorld->PostRender(context);
		}
	}

	SystemStatus WorldSubsystem::OnStartup([[maybe_unused]] SystemContext& context)
	{
		if (worlds.empty())
		{
			return SystemStatus::FAILURE;
		}

		currentWorld = worlds.front().get();
		return SystemStatus::CONTINUE;
	}

	SystemStatus WorldSubsystem::OnEarlyUpdate(SystemContext& context)
	{
		// 직전 프레임의 렌더 명령이 제출된 뒤에만 월드 자원을 정리합니다.
		std::vector<std::unique_ptr<Entity>> persistentEntities;
		const bool                           canRunEarlyUpdate = ApplyPendingWorldChange(persistentEntities);
		if (!canRunEarlyUpdate)
		{
			return SystemStatus::CONTINUE;
		}

		if (!currentWorld)
		{
			return pendingWorldChange ? SystemStatus::CONTINUE : SystemStatus::SUCCESS;
		}

		if (!currentWorld->IsEntered())
		{
			World* enteringWorld = currentWorld;
			onWorldEntered.Broadcast(enteringWorld);

			if (!persistentEntities.empty())
			{
				enteringWorld->AdoptEntities(std::move(persistentEntities));
			}

			const bool completedEnter = enteringWorld->Enter(context);
			if (completedEnter)
			{
				onWorldEnterCompleted.Broadcast(enteringWorld);
			}
		}

		currentWorld->EarlyUpdate();
		return SystemStatus::CONTINUE;
	}

	SystemStatus WorldSubsystem::OnFixedUpdate([[maybe_unused]] SystemContext& context)
	{
		if (currentWorld)
		{
			currentWorld->FixedUpdate();
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus WorldSubsystem::OnUpdate([[maybe_unused]] SystemContext& context)
	{
		if (currentWorld)
		{
			currentWorld->Update();
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus WorldSubsystem::OnLateUpdate([[maybe_unused]] SystemContext& context)
	{
		if (currentWorld)
		{
			currentWorld->LateUpdate();
		}

		return currentWorld || pendingWorldChange ? SystemStatus::CONTINUE : SystemStatus::SUCCESS;
	}

	void WorldSubsystem::OnShutdown([[maybe_unused]] SystemContext& context)
	{
		pendingWorldChange.reset();
		ExitCurrentWorld();
		pendingWorldChange.reset();
		onWorldEntered.Clear();
		onWorldEnterCompleted.Clear();
		onWorldExited.Clear();
		onWorldExitCompleted.Clear();
		worlds.clear();
	}

	bool WorldSubsystem::CanRequestWorldChange(const World* targetWorld) const noexcept
	{
		const bool isOtherWorld = targetWorld && targetWorld != currentWorld;
		return isOtherWorld && targetWorld->IsRegisteredWith(this);
	}

	bool WorldSubsystem::ApplyPendingWorldChange(std::vector<std::unique_ptr<Entity>>& persistentEntities)
	{
		if (!pendingWorldChange)
		{
			return true;
		}

		World* targetWorld = *pendingWorldChange;
		if (targetWorld == currentWorld)
		{
			pendingWorldChange.reset();
			return true;
		}

		if (targetWorld && currentWorld)
		{
			const bool startedExit = BeginWorldExit(currentWorld);
			if (startedExit)
			{
				return false;
			}

			persistentEntities = currentWorld->ExtractPersistentEntities();
		}

		pendingWorldChange.reset();
		ExitCurrentWorld(!persistentEntities.empty());
		currentWorld = targetWorld;
		return true;
	}

	bool WorldSubsystem::BeginWorldExit(World* world)
	{
		const bool startedExit = world->Exit();
		if (startedExit)
		{
			onWorldExited.Broadcast(world);
		}

		return startedExit;
	}

	void WorldSubsystem::ExitCurrentWorld(bool hasPersistentEntities)
	{
		World* exitingWorld = std::exchange(currentWorld, nullptr);
		if (!exitingWorld || !exitingWorld->IsEntered())
		{
			return;
		}

		static_cast<void>(BeginWorldExit(exitingWorld));
		exitingWorld->ExitComplete();

		isTransferringPersistentEntities = hasPersistentEntities;
		onWorldExitCompleted.Broadcast(exitingWorld);
		isTransferringPersistentEntities = false;
	}
}
