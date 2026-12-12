#include "Precompiled.hpp"
#include "PhysicsPlugin.hpp"

#include "../Core/App.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"

#include "PhysicsSubsystem.hpp"

namespace TUK
{
	SystemStatus PhysicsPlugin::OnInstall(SystemContext& systemContext)
	{
		if (!systemContext.GetApp().AddSubsystem<PhysicsSubsystem>())
		{
			LOG_ERROR("물리 서브시스템을 추가하지 못했습니다.");
			return SystemStatus::FAILURE;
		}

		return SystemStatus::CONTINUE;
	}

	void PhysicsPlugin::OnUninstall([[maybe_unused]] SystemContext& systemContext)
	{
	}
}
