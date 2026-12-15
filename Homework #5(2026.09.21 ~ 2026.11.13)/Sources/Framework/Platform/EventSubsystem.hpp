/**
 * @file
 * @brief 플랫폼 메시지 수집과 타입별 이벤트 구독·전달 서브시스템을 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"
#include "../Core/EngineSubsystem.hpp"

#include "Event.hpp"

namespace TUK
{
	/**
	 * @class EventSubsystem
	 * @brief 플랫폼 메시지 수집과 타입별 이벤트 구독·전달 기능을 제공합니다.
	 */
	class EventSubsystem : public EngineSubsystem
	{
	public:
		explicit EventSubsystem() noexcept;

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @return 계속 진행 상태
		 */
		SystemStatus OnStartup() override;

		/**
		 * @brief 프레임의 엔진 처리 시작 시 호출됩니다.
		 * @return 종료 메시지를 받으면 정상 종료, 아니면 계속 진행
		 */
		SystemStatus OnPreTick() override;

		/**
		 * @brief 앱의 프레임 갱신에 앞서 엔진의 일반 처리 단계에서 호출됩니다.
		 * @return 계속 진행 상태
		 */
		SystemStatus OnTick() override;

		/**
		 * @brief 앱의 프레임 갱신이 끝난 뒤 호출됩니다.
		 * @return 계속 진행 상태
		 */
		SystemStatus OnPostTick() override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 */
		void OnShutdown() override;

		/**
		 * @brief 지정한 이벤트를 다음 프레임 처리 대기열에 추가합니다.
		 * @tparam TEvent 대기열에 추가할 이벤트 타입
		 * @param[in] event 복사해 대기열에 보관할 이벤트 객체
		 */
		template <std::derived_from<Event> TEvent>
		void PushEvent(const TEvent& event);

		/**
		 * @brief 지정한 인자로 이벤트를 생성해 나중에 처리하도록 대기열에 넣습니다.
		 * @tparam TEvent 대기열에 넣을 이벤트의 타입
		 * @tparam TArgs 이벤트 생성에 전달할 인자의 타입 목록
		 * @param[in] args 대기열에 넣을 이벤트의 생성 인자
		 */
		template <std::derived_from<Event> TEvent, class... TArgs>
		void PushEvent(TArgs&&... args);

		/**
		 * @brief 지정한 이벤트를 등록된 리스너에 즉시 전달합니다.
		 * @tparam TEvent 즉시 전달할 이벤트 타입
		 * @param[in] event 리스너에 전달할 이벤트 객체
		 */
		template <std::derived_from<Event> TEvent>
		void DispatchEvent(const TEvent& event);

		/**
		 * @brief 지정한 인자로 이벤트를 생성해 등록된 리스너에 즉시 전달합니다.
		 * @tparam TEvent 즉시 전달할 이벤트의 타입
		 * @tparam TArgs 이벤트 생성에 전달할 인자의 타입 목록
		 * @param[in] args 즉시 전달할 이벤트의 생성 인자
		 */
		template <std::derived_from<Event> TEvent, class... TArgs>
		void DispatchEvent(TArgs&&... args);

		/**
		 * @brief 지정한 타입의 이벤트를 구독할 콜백 리스너를 등록합니다.
		 * @tparam TEvent 구독할 이벤트 타입
		 * @param[in] callback 이벤트 발생 시 호출할 콜백
		 * @return 구독 해제에 사용할 리스너 식별자
		 */
		template <std::derived_from<Event> TEvent>
		Delegate<const Event&>::ListenerId Subscribe(Action<const TEvent&> callback);

		/**
		 * @brief 지정한 타입의 이벤트를 구독할 멤버 함수 리스너를 등록합니다.
		 * @tparam TEvent 구독할 이벤트 타입
		 * @tparam TObject 멤버 함수를 호출할 대상 객체 타입
		 * @param[in] object 멤버 함수를 호출할 대상 객체
		 * @param[in] method 이벤트 발생 시 호출할 멤버 함수 포인터
		 * @return 구독 해제에 사용할 리스너 식별자
		 */
		template <std::derived_from<Event> TEvent, class TObject>
		Delegate<const Event&>::ListenerId Subscribe(TObject* object, void (TObject::*method)(const TEvent&));

		/**
		 * @brief 지정한 식별자의 이벤트 구독을 해제합니다.
		 * @tparam TEvent 구독을 해제할 이벤트 타입
		 * @param[in] id 등록 시 반환받은 리스너 식별자
		 */
		template <std::derived_from<Event> TEvent>
		void Unsubscribe(Delegate<const Event&>::ListenerId id) noexcept;

	private:
		/**
		 * @brief 아직 전달하지 않은 새 이벤트를 쌓는 버퍼.
		 */
		std::vector<Action<>> writeBuffer;

		/**
		 * @brief 현재 처리 단계에 전달할 이벤트를 담은 버퍼.
		 */
		std::vector<Action<>> readBuffer;

		/**
		 * @brief 이벤트 타입별로 등록된 리스너 목록.
		 */
		std::unordered_map<std::type_index, Delegate<const Event&>> listeners;
	};

	inline EventSubsystem::EventSubsystem() noexcept
		: EngineSubsystem(0)
	{
	}

	template <std::derived_from<Event> TEvent>
	void EventSubsystem::PushEvent(const TEvent& event)
	{
		writeBuffer.push_back(
			[this, event]()
			{
				DispatchEvent(event);
			});
	}

	template <std::derived_from<Event> TEvent, class... TArgs>
	void EventSubsystem::PushEvent(TArgs&&... args)
	{
		writeBuffer.push_back(
			[this, storedEvent = TEvent(std::forward<TArgs>(args)...)]()
			{
				DispatchEvent(storedEvent);
			});
	}

	template <std::derived_from<Event> TEvent>
	void EventSubsystem::DispatchEvent(const TEvent& event)
	{
		const auto result = listeners.find(std::type_index(typeid(TEvent)));
		if (result == listeners.end())
		{
			return;
		}

		result->second.Broadcast(event);
	}

	template <std::derived_from<Event> TEvent, class... TArgs>
	void EventSubsystem::DispatchEvent(TArgs&&... args)
	{
		const auto result = listeners.find(std::type_index(typeid(TEvent)));
		if (result == listeners.end())
		{
			return;
		}

		const TEvent event(std::forward<TArgs>(args)...);
		result->second.Broadcast(event);
	}

	template <std::derived_from<Event> TEvent>
	Delegate<const Event&>::ListenerId EventSubsystem::Subscribe(Action<const TEvent&> callback)
	{
		return listeners[std::type_index(typeid(TEvent))].AddListener(
			[callback = std::move(callback)](const Event& event)
			{
				if (callback)
				{
					callback(static_cast<const TEvent&>(event));
				}
			});
	}

	template <std::derived_from<Event> TEvent, class TObject>
	Delegate<const Event&>::ListenerId EventSubsystem::Subscribe(
		TObject* object,
		void (TObject::*method)(const TEvent&))
	{
		return Subscribe<TEvent>(std::bind_front(method, object));
	}

	template <std::derived_from<Event> TEvent>
	void EventSubsystem::Unsubscribe(Delegate<const Event&>::ListenerId id) noexcept
	{
		const auto result = listeners.find(std::type_index(typeid(TEvent)));
		if (result != listeners.end())
		{
			result->second.RemoveListener(id);
		}
	}
}
