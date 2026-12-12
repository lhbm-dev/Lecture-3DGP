#include "Precompiled.hpp"
#include "WorldSubsystem.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

#include "Entity.hpp"
#include "World.hpp"

namespace TUK
{
	WorldSubsystem::~WorldSubsystem() noexcept
	{
		worlds.clear();
	}

	World* WorldSubsystem::AddWorld(std::unique_ptr<World> world)
	{
		ASSERT_FMT(world, "world이 nullptr입니다.");
		ASSERT_FMT(!currentWorld, "currentWorld가 이미 설정되어 있습니다.");

		World* result = world.get();
		worlds.push_back(std::move(world));
		result->worldSubsystem = this;
		return result;
	}

	bool WorldSubsystem::RequestWorldChange(World* targetWorld)
	{
		if (!CanRequestWorldChange(targetWorld))
		{
			return false;
		}

		nextWorld = targetWorld;
		return true;
	}

	void WorldSubsystem::ExitWorld()
	{
		nextWorld = nullptr;
		if (currentWorld && currentWorld->isRunningPhase)
		{
			currentWorld->Exit();
		}
		else
		{
			ExitCurrentWorld();
		}
		nextWorld = nullptr;
	}

	void WorldSubsystem::PreRender(SystemContext& systemContext)
	{
		if (currentWorld)
		{
			currentWorld->PreRender(systemContext);
		}
	}

	void WorldSubsystem::Render(SystemContext& systemContext)
	{
		if (currentWorld)
		{
			currentWorld->Render(systemContext);
		}
	}

	void WorldSubsystem::PostRender(SystemContext& systemContext)
	{
		if (currentWorld)
		{
			currentWorld->PostRender(systemContext);
		}
	}

	SystemStatus WorldSubsystem::OnStartup([[maybe_unused]] SystemContext& systemContext)
	{
		if (worlds.empty())
		{
			return SystemStatus::FAILURE;
		}

		currentWorld = worlds.front().get();
		return SystemStatus::CONTINUE;
	}

	SystemStatus WorldSubsystem::OnEarlyUpdate(SystemContext& systemContext)
	{
		// 렌더 중 퇴장한 월드의 에셋은 해당 프레임의 GPU 명령 제출 이후에 해제합니다.
		if (currentWorld && currentWorld->context)
		{
			NotifyIfWorldExited(currentWorld);
		}

		std::vector<std::unique_ptr<Entity>> persistentEntities;
		if (nextWorld)
		{
			if (nextWorld != currentWorld)
			{
				if (currentWorld)
				{
					persistentEntities = currentWorld->ExtractPersistentEntities();
				}
				ExitCurrentWorld(!persistentEntities.empty());
			}
			currentWorld = std::exchange(nextWorld, nullptr);
		}

		if (!currentWorld)
		{
			return SystemStatus::SUCCESS;
		}

		if (!persistentEntities.empty())
		{
			currentWorld->AdoptEntities(std::move(persistentEntities));
		}

		if (!currentWorld->IsEntered())
		{
			World* enteringWorld = currentWorld;
			enteringWorld->Enter(systemContext);
			if (currentWorld == enteringWorld)
			{
				if (enteringWorld->IsEntered())
				{
					onEnterWorld.Broadcast(enteringWorld);
				}
				NotifyIfWorldExited(enteringWorld);
			}
		}

		if (currentWorld)
		{
			World* updatingWorld = currentWorld;
			updatingWorld->EarlyUpdate();
			NotifyIfWorldExited(updatingWorld);
		}
		return SystemStatus::CONTINUE;
	}

	SystemStatus WorldSubsystem::OnFixedUpdate([[maybe_unused]] SystemContext& systemContext)
	{
		if (currentWorld)
		{
			World* updatingWorld = currentWorld;
			updatingWorld->FixedUpdate();
			NotifyIfWorldExited(updatingWorld);
		}
		return SystemStatus::CONTINUE;
	}

	SystemStatus WorldSubsystem::OnUpdate([[maybe_unused]] SystemContext& systemContext)
	{
		if (currentWorld)
		{
			World* updatingWorld = currentWorld;
			updatingWorld->Update();
			NotifyIfWorldExited(updatingWorld);
		}
		return SystemStatus::CONTINUE;
	}

	SystemStatus WorldSubsystem::OnLateUpdate([[maybe_unused]] SystemContext& systemContext)
	{
		if (currentWorld)
		{
			World* updatingWorld = currentWorld;
			updatingWorld->LateUpdate();
			NotifyIfWorldExited(updatingWorld);
		}
		return currentWorld || nextWorld ? SystemStatus::CONTINUE : SystemStatus::SUCCESS;
	}

	void WorldSubsystem::OnShutdown([[maybe_unused]] SystemContext& systemContext)
	{
		ExitWorld();
		onEnterWorld.Clear();
		onExitWorld.Clear();
		worlds.clear();
	}

	bool WorldSubsystem::CanRequestWorldChange(const World* targetWorld) const noexcept
	{
		return targetWorld && targetWorld != currentWorld && targetWorld->worldSubsystem == this;
	}

	void WorldSubsystem::ExitCurrentWorld(bool hasPersistentEntities)
	{
		World* exitingWorld = std::exchange(currentWorld, nullptr);
		if (exitingWorld && exitingWorld->IsEntered())
		{
			exitingWorld->Exit();
			isTransferringPersistentEntities = hasPersistentEntities;
			onExitWorld.Broadcast(exitingWorld);
			isTransferringPersistentEntities = false;
		}
	}

	void WorldSubsystem::NotifyIfWorldExited(World* world)
	{
		if (currentWorld == world && !world->IsEntered())
		{
			currentWorld = nullptr;
			onExitWorld.Broadcast(world);
		}
	}
}
