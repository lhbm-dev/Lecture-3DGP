/**
 * @file
 * @brief 물리 서브시스템을 앱에 설치하는 플러그인 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PhysicsPlugin.hpp"

#include "../Core/App.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"

#include "PhysicsSubsystem.hpp"

namespace TUK
{
	SystemStatus PhysicsPlugin::OnInstall(SystemContext& context)
	{
		if (!context.GetApp().AddSubsystem<PhysicsSubsystem>())
		{
			LOG_ERROR("물리 서브시스템을 추가하지 못했습니다.");
			return SystemStatus::FAILURE;
		}

		return SystemStatus::CONTINUE;
	}

	void PhysicsPlugin::OnUninstall([[maybe_unused]] SystemContext& context)
	{
	}
}
