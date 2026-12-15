/**
 * @file
 * @brief 플랫폼 메시지와 지연 이벤트의 큐잉 및 타입별 리스너 전달 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "EventSubsystem.hpp"

namespace TUK
{
	SystemStatus EventSubsystem::OnStartup([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus EventSubsystem::OnPreTick([[maybe_unused]] SystemContext& context)
	{
		MSG message{};
		while (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE))
		{
			if (message.message == WM_QUIT)
			{
				return SystemStatus::SUCCESS;
			}

			TranslateMessage(&message);
			DispatchMessage(&message);
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus EventSubsystem::OnTick([[maybe_unused]] SystemContext& context)
	{
		readBuffer.swap(writeBuffer);

		for (const Event& event : readBuffer)
		{
			std::visit(
				[this](const auto& value)
				{
					DispatchEvent(value);
				},
				event);
		}

		readBuffer.clear();
		return SystemStatus::CONTINUE;
	}

	SystemStatus EventSubsystem::OnPostTick([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	void EventSubsystem::OnShutdown([[maybe_unused]] SystemContext& context)
	{
		writeBuffer.clear();
		readBuffer.clear();
		std::apply(
			[](auto&... eventListeners)
			{
				(eventListeners.Clear(), ...);
			},
			listeners);
	}
}
