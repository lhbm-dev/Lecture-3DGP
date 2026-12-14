/**
 * @file
 * @brief `EventSubsystem`의 Win32 메시지 루프와 대기열 이벤트 디스패치 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "EventSubsystem.hpp"

namespace TUK
{
	SystemStatus EventSubsystem::OnStartup()
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus EventSubsystem::OnPreTick()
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

	SystemStatus EventSubsystem::OnTick()
	{
		readBuffer.swap(writeBuffer);

		for (const QueuedEvent& queuedEvent : readBuffer)
		{
			const auto result = listeners.find(queuedEvent.type);
			if (result == listeners.end())
			{
				continue;
			}

			const auto callbacks = result->second;
			for (const EventCallback& callback : callbacks)
			{
				callback(*queuedEvent.event);
			}
		}

		readBuffer.clear();
		return SystemStatus::CONTINUE;
	}

	SystemStatus EventSubsystem::OnPostTick()
	{
		return SystemStatus::CONTINUE;
	}

	void EventSubsystem::OnShutdown()
	{
		writeBuffer.clear();
		readBuffer.clear();
		listeners.clear();
	}
}
