/**
 * @file
 * @brief Win32 메시지 및 지연·즉시 이벤트를 전달하는 `EventSubsystem` 클래스를 선언합니다.
 */

#pragma once

#include <cassert>
#include <concepts>
#include <functional>
#include <memory>
#include <memory_resource>
#include <typeindex>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../Core/EngineSubsystem.hpp"

#include "Event.hpp"

namespace TUK
{
	/**
	 * @class EventSubsystem
	 * @brief 플랫폼 메시지와 지연 이벤트를 타입별 리스너에 전달합니다.
	 */
	class EventSubsystem : public EngineSubsystem
	{
	public:
		/**
		 * @brief 이벤트 전달 시 호출할 콜백 함수 타입을 정의합니다.
		 */
		using EventCallback = std::function<void(const Event&)>;

		explicit EventSubsystem() noexcept;
		~EventSubsystem() noexcept override = default;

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
		 * @brief 지정한 이벤트 객체를 지연 처리 대기열에 추가합니다.
		 * @tparam TEvent 대기열에 추가할 이벤트 형식
		 * @param[in,out] event 대기열에 저장할 이벤트 객체
		 */
		template <std::derived_from<Event> TEvent>
		void PushEvent(TEvent&& event);

		/**
		 * @brief 지정한 인자로 이벤트를 생성해 나중에 처리하도록 대기열에 넣습니다.
		 * @tparam TEvent 대기열에 넣을 이벤트 형식
		 * @tparam TArgs 이벤트 생성자에 전달할 인자 형식 목록
		 * @param[in] args 이벤트 생성자에 전달할 인자 목록
		 */
		template <std::derived_from<Event> TEvent, class... TArgs>
		void PushEvent(TArgs&&... args);

		/**
		 * @brief 지정한 이벤트 객체를 등록된 리스너들에게 즉시 전달합니다.
		 * @tparam TEvent 전달할 이벤트 형식
		 * @param[in] event 즉시 전달할 이벤트 객체
		 */
		template <std::derived_from<Event> TEvent>
		void DispatchEvent(TEvent&& event);

		/**
		 * @brief 지정한 인자로 이벤트를 생성해 등록된 리스너에 즉시 전달합니다.
		 * @tparam TEvent 즉시 전달할 이벤트 형식
		 * @tparam TArgs 이벤트 생성자에 전달할 인자 형식 목록
		 * @param[in] args 이벤트 생성자에 전달할 인자 목록
		 */
		template <std::derived_from<Event> TEvent, class... TArgs>
		void DispatchEvent(TArgs&&... args);

		/**
		 * @brief 지정한 이벤트가 전달될 때 호출할 함수를 등록합니다.
		 * @tparam TEvent 구독할 이벤트 형식
		 * @param[in] callback 해당 이벤트를 받았을 때 호출할 함수
		 */
		template <std::derived_from<Event> TEvent>
		void AddListener(std::function<void(const TEvent&)> callback);

		/**
		 * @brief 지정한 이벤트가 전달될 때 호출할 객체 멤버 함수를 리스너로 등록합니다.
		 * @tparam TEvent 구독할 이벤트 형식
		 * @tparam TInstance 리스너 객체 형식
		 * @tparam TArg 콜백이 받는 이벤트 매개변수 형식
		 * @param[in,out] instance 이벤트를 수신할 객체 포인터
		 * @param[in] callback 이벤트 수신 시 호출할 멤버 함수 포인터
		 */
		template <std::derived_from<Event> TEvent, class TInstance, class TArg>
		requires std::invocable<void (TInstance::*)(TArg), TInstance*, const TEvent&>
		void AddListener(TInstance* instance, void (TInstance::*callback)(TArg));

		/**
		 * @brief 지정한 이벤트가 전달될 때 호출할 상수 객체 멤버 함수를 리스너로 등록합니다.
		 * @tparam TEvent 구독할 이벤트 형식
		 * @tparam TInstance 리스너 객체 형식
		 * @tparam TArg 콜백이 받는 이벤트 매개변수 형식
		 * @param[in] instance 이벤트를 수신할 상수 객체 포인터
		 * @param[in] callback 이벤트 수신 시 호출할 상수 멤버 함수 포인터
		 */
		template <std::derived_from<Event> TEvent, class TInstance, class TArg>
		requires std::invocable<void (TInstance::*)(TArg) const, const TInstance*, const TEvent&>
		void AddListener(const TInstance* instance, void (TInstance::*callback)(TArg) const);

	private:
		/**
		 * @brief 큐에 저장된 이벤트 객체를 해제하는 함수 포인터 타입을 정의합니다.
		 */
		using EventDeleter = void (*)(const Event*) noexcept;

		/**
		 * @struct QueuedEvent
		 * @brief 디스패치 전까지 보관할 이벤트 데이터를 정의합니다.
		 */
		struct QueuedEvent
		{
			/**
			 * @brief 저장된 이벤트의 실제 형식 정보.
			 */
			std::type_index type;

			/**
			 * @brief 대기열이 소유하는 이벤트 객체 포인터.
			 */
			std::unique_ptr<const Event, EventDeleter> event;
		};

		/**
		 * @brief 아직 전달하지 않은 새 이벤트를 쌓는 버퍼.
		 */
		std::vector<QueuedEvent> writeBuffer;

		/**
		 * @brief 현재 처리 단계에 전달할 이벤트를 담은 버퍼.
		 */
		std::vector<QueuedEvent> readBuffer;

		/**
		 * @brief 이벤트 타입별로 등록된 리스너 목록.
		 */
		std::unordered_map<std::type_index, std::vector<EventCallback>> listeners;
	};

	inline EventSubsystem::EventSubsystem() noexcept
		: EngineSubsystem(0)
	{
	}

	template <std::derived_from<Event> TEvent>
	void EventSubsystem::PushEvent(TEvent&& event)
	{
		/**
		 * @brief 한정자와 참조를 제거한 정규화 이벤트 타입을 정의합니다.
		 */
		using EventType = std::remove_cvref_t<TEvent>;
		std::unique_ptr<const Event, EventDeleter> storedEvent(
			new const EventType(std::forward<TEvent>(event)),
			[](const Event* value) noexcept
			{
				delete static_cast<const EventType*>(value);
			});
		writeBuffer.push_back(QueuedEvent{ std::type_index(typeid(EventType)), std::move(storedEvent) });
	}

	template <std::derived_from<Event> TEvent, class... TArgs>
	void EventSubsystem::PushEvent(TArgs&&... args)
	{
		std::unique_ptr<const Event, EventDeleter> storedEvent(
			new const TEvent(std::forward<TArgs>(args)...),
			[](const Event* value) noexcept
			{
				delete static_cast<const TEvent*>(value);
			});
		writeBuffer.push_back(QueuedEvent{ std::type_index(typeid(TEvent)), std::move(storedEvent) });
	}

	template <std::derived_from<Event> TEvent>
	void EventSubsystem::DispatchEvent(TEvent&& event)
	{
		/**
		 * @brief 한정자와 참조를 제거한 정규화 이벤트 타입을 정의합니다.
		 */
		using EventType = std::remove_cvref_t<TEvent>;
		const auto result = listeners.find(std::type_index(typeid(EventType)));
		if (result == listeners.end())
		{
			return;
		}

		const auto callbacks = result->second;
		for (const EventCallback& callback : callbacks)
		{
			callback(event);
		}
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
		const auto callbacks = result->second;
		for (const EventCallback& callback : callbacks)
		{
			callback(event);
		}
	}

	template <std::derived_from<Event> TEvent>
	void EventSubsystem::AddListener(std::function<void(const TEvent&)> callback)
	{
		assert(callback);

		listeners[std::type_index(typeid(TEvent))].push_back(
			[cb = std::move(callback)](const Event& event)
			{
				cb(static_cast<const TEvent&>(event));
			});
	}

	template <std::derived_from<Event> TEvent, class TInstance, class TArg>
	requires std::invocable<void (TInstance::*)(TArg), TInstance*, const TEvent&>
	void EventSubsystem::AddListener(TInstance* instance, void (TInstance::*callback)(TArg))
	{
		assert(instance && callback);

		AddListener<TEvent>(
			[instance, callback](const TEvent& event)
			{
				(instance->*callback)(event);
			});
	}

	template <std::derived_from<Event> TEvent, class TInstance, class TArg>
	requires std::invocable<void (TInstance::*)(TArg) const, const TInstance*, const TEvent&>
	void EventSubsystem::AddListener(const TInstance* instance, void (TInstance::*callback)(TArg) const)
	{
		assert(instance && callback);

		AddListener<TEvent>(
			[instance, callback](const TEvent& event)
			{
				(instance->*callback)(event);
			});
	}
}
