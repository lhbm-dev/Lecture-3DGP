/**
 * @file
 * @brief `System`의 우선순위 기반 서브시스템 시작·실행·종료 로직을 정의합니다.
 */

#include "Precompiled.hpp"
#include "System.hpp"

namespace TUK
{
	SystemStatus System::Startup()
	{
		std::ranges::sort(subsystems, std::ranges::less{}, &Subsystem::GetPriority);

		for (const std::unique_ptr<Subsystem>& subsystem : subsystems)
		{
			if (subsystem->OnStartup() == SystemStatus::FAILURE)
			{
				return SystemStatus::FAILURE;
			}
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus System::Routine()
	{
		return SystemStatus::CONTINUE;
	}

	void System::Shutdown()
	{
		for (const std::unique_ptr<Subsystem>& subsystem : subsystems | std::views::reverse)
		{
			subsystem->OnShutdown();
		}

		subsystems.clear();
		subsystemsByType.clear();
	}
}
