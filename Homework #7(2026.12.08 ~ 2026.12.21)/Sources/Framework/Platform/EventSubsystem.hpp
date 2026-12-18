/**
 * @file
 * @brief 플랫폼 메시지와 지연 이벤트의 큐잉 및 타입별 리스너 전달 인터페이스를 선언합니다.
 */

#pragma once

#include <functional>
#include <tuple>
#include <utility>
#include <vector>

#include "../Core/Delegate.hpp"
#include "../Core/EngineSubsystem.hpp"

#include "Event.hpp"

namespace TUK
{
	/**
	 * @class EventSubsystem
	 * @brief 플랫폼 메시지와 지연 이벤트의 큐잉 및 타입별 리스너 전달 기능을 제공합니다.
	 */
	class EventSubsystem : public EngineSubsystem
	{
	public:
		/**
		 * @brief 등록된 리스너를 구분하는 식별자 타입을 정의합니다.
		 */
		using ListenerId = Delegate<>::ListenerId;

		explicit EventSubsystem() noexcept;

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 계속 진행 상태
		 */
		SystemStatus OnStartup([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 프레임의 엔진 처리 시작 시 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 종료 메시지를 받으면 정상 종료, 아니면 계속 진행
		 */
		SystemStatus OnPreTick([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 앱의 프레임 갱신에 앞서 엔진의 일반 처리 단계에서 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 계속 진행 상태
		 */
		SystemStatus OnTick([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 앱의 프레임 갱신이 끝난 뒤 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 계속 진행 상태
		 */
		SystemStatus OnPostTick([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnShutdown([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 이벤트 값을 지연 큐에 복사합니다. 전달 중 추가된 이벤트는 다음 틱에서 처리합니다.
		 * @tparam TEvent 큐가 지원하는 이벤트 구조체 타입
		 * @param[in] event 복사할 이벤트 페이로드
		 */
		template <EventType TEvent>
		void PushEvent(const TEvent& event);

		/**
		 * @brief 지정한 인자로 이벤트를 생성해 나중에 처리하도록 대기열에 넣습니다.
		 * @tparam TEvent 대기열에 넣을 이벤트의 타입
		 * @tparam TArgs 이벤트 생성에 전달할 인자의 타입 목록
		 * @param[in] args 대기열에 넣을 이벤트의 생성 인자
		 */
		template <EventType TEvent, class... TArgs>
		requires std::constructible_from<TEvent, TArgs...> void PushEvent(TArgs&&... args);

		/**
		 * @brief 이벤트를 큐에 넣지 않고 해당 타입의 리스너를 동기 호출합니다.
		 * @tparam TEvent 디스패치할 이벤트 구조체 타입
		 * @param[in] event 즉시 전달할 이벤트 페이로드
		 */
		template <EventType TEvent>
		void DispatchEvent(const TEvent& event);

		/**
		 * @brief 지정한 인자로 이벤트를 생성해 등록된 리스너에 즉시 전달합니다.
		 * @tparam TEvent 즉시 전달할 이벤트의 타입
		 * @tparam TArgs 이벤트 생성에 전달할 인자의 타입 목록
		 * @param[in] args 즉시 전달할 이벤트의 생성 인자
		 */
		template <EventType TEvent, class... TArgs>
		requires std::constructible_from<TEvent, TArgs...> void DispatchEvent(TArgs&&... args);

		/**
		 * @brief 지정한 이벤트가 전달될 때 호출할 함수를 등록합니다.
		 * @tparam TEvent 구독할 이벤트 타입
		 * @param[in] callback 해당 이벤트를 받았을 때 호출할 함수
		 * @return 등록한 리스너를 식별하는 값
		 */
		template <EventType TEvent>
		ListenerId AddListener(Action<const TEvent&> callback);

		/**
		 * @brief 지정한 객체의 멤버 함수를 이벤트 리스너로 등록합니다.
		 * @tparam TEvent 구독할 이벤트 타입
		 * @tparam TObject 멤버 함수를 호출할 객체의 타입
		 * @param[in] object 이벤트를 받으면 멤버 함수를 호출할 객체
		 * @param[in] method 해당 이벤트를 받을 멤버 함수
		 * @return 등록한 리스너를 식별하는 값
		 */
		template <EventType TEvent, class TObject>
		ListenerId AddListener(TObject* object, void (TObject::*method)(const TEvent&));

		/**
		 * @brief 해당 이벤트 타입에 등록된 식별자의 연결을 해제합니다.
		 * @tparam TEvent 등록 시 사용한 이벤트 타입
		 * @param[in] id 해제할 리스너 식별자
		 */
		template <EventType TEvent>
		void RemoveListener(ListenerId id) noexcept;

	private:
		/**
		 * @brief 이벤트 형식별 리스너 목록 튜플을 생성합니다.
		 * @tparam TEvents 리스너 목록을 생성할 이벤트 형식 목록
		 * @return 이벤트 형식별 리스너 목록을 담은 튜플
		 */
		template <class... TEvents>
		static auto MakeListenerTuple(const std::variant<TEvents...>*) -> std::tuple<Delegate<const TEvents&>...>;

		/**
		 * @brief 이벤트 타입별로 등록된 리스너 목록.
		 */
		decltype(MakeListenerTuple(static_cast<const Event*>(nullptr))) listeners;

		/**
		 * @brief 아직 전달하지 않은 새 이벤트를 쌓는 버퍼.
		 */
		std::vector<Event> writeBuffer;

		/**
		 * @brief 현재 처리 단계에 전달할 이벤트를 담은 버퍼.
		 */
		std::vector<Event> readBuffer;
	};

	inline EventSubsystem::EventSubsystem() noexcept
		: EngineSubsystem(0)
	{
	}

	template <EventType TEvent>
	void EventSubsystem::PushEvent(const TEvent& event)
	{
		writeBuffer.emplace_back(std::in_place_type<TEvent>, event);
	}

	template <EventType TEvent, class... TArgs>
	requires std::constructible_from<TEvent, TArgs...> void EventSubsystem::PushEvent(TArgs&&... args)
	{
		writeBuffer.emplace_back(std::in_place_type<TEvent>, std::forward<TArgs>(args)...);
	}

	template <EventType TEvent>
	void EventSubsystem::DispatchEvent(const TEvent& event)
	{
		std::get<Delegate<const TEvent&>>(listeners).Broadcast(event);
	}

	template <EventType TEvent, class... TArgs>
	requires std::constructible_from<TEvent, TArgs...> void EventSubsystem::DispatchEvent(TArgs&&... args)
	{
		const TEvent event(std::forward<TArgs>(args)...);
		DispatchEvent(event);
	}

	template <EventType TEvent>
	EventSubsystem::ListenerId EventSubsystem::AddListener(Action<const TEvent&> callback)
	{
		return std::get<Delegate<const TEvent&>>(listeners).AddListener(std::move(callback));
	}

	template <EventType TEvent, class TObject>
	EventSubsystem::ListenerId EventSubsystem::AddListener(TObject* object, void (TObject::*method)(const TEvent&))
	{
		return AddListener<TEvent>(std::bind_front(method, object));
	}

	template <EventType TEvent>
	void EventSubsystem::RemoveListener(ListenerId id) noexcept
	{
		std::get<Delegate<const TEvent&>>(listeners).RemoveListener(id);
	}
}
