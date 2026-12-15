/**
 * @file
 * @brief 리스너 식별자 기반의 콜백 등록과 안전한 브로드캐스트 인터페이스를 선언합니다.
 */

#pragma once

#include <algorithm>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

#include "Types.hpp"

namespace TUK
{
	/**
	 * @brief 결과를 반환하는 범용 콜백 함수 타입을 정의합니다.
	 * @tparam TResult 콜백 반환값 타입
	 * @tparam TArgs 콜백 매개변수 타입 목록
	 */
	template <class TResult, class... TArgs>
	using Func = std::function<TResult(TArgs...)>;

	/**
	 * @brief 반환값이 없는 범용 콜백 함수 타입을 정의합니다.
	 * @tparam TArgs 콜백 매개변수 타입 목록
	 */
	template <class... TArgs>
	using Action = std::function<void(TArgs...)>;

	/**
	 * @brief 참·거짓 조건을 판정하는 콜백 함수 타입을 정의합니다.
	 * @tparam TArgs 조건 판정에 전달할 매개변수 타입 목록
	 */
	template <class... TArgs>
	using Predicate = std::function<bool(TArgs...)>;

	/**
	 * @class Delegate
	 * @brief 리스너 식별자 기반의 콜백 등록과 안전한 브로드캐스트 기능을 제공합니다.
	 */
	template <class... TArgs>
	class Delegate
	{
	public:
		/**
		 * @brief 델리게이트에 등록할 리스너 콜백 타입을 정의합니다.
		 */
		using Listener = Action<TArgs...>;

		/**
		 * @brief 등록된 리스너를 구분하는 식별자 타입을 정의합니다.
		 */
		using ListenerId = I32;

		Delegate() noexcept = default;
		virtual ~Delegate() noexcept = default;

		Delegate(const Delegate&) noexcept = delete;
		Delegate& operator=(const Delegate&) noexcept = delete;

		Delegate(Delegate&&) noexcept = default;
		Delegate& operator=(Delegate&&) noexcept = default;

		Delegate& operator+=(Listener callback) noexcept;

		/**
		 * @brief 지정한 콜백을 해당 델리게이트의 리스너로 등록합니다.
		 * @param[in] callback 브로드캐스트 시 호출할 리스너 콜백
		 * @return 등록한 리스너를 해제할 때 사용할 식별자
		 */
		ListenerId AddListener(Listener callback);

		/**
		 * @brief 지정한 식별자에 해당하는 리스너의 등록을 해제합니다.
		 * @param[in] id 등록을 해제할 리스너 식별자
		 */
		void RemoveListener(ListenerId id) noexcept;

		/**
		 * @brief 등록된 모든 활성 리스너에 지정한 인자를 전달해 호출합니다.
		 * @param[in] args 리스너에 전달할 인자 목록
		 * @note 호출 도중 리스너가 추가되거나 해제되어도 현재 순회는 안전하게 유지됩니다.
		 */
		void Broadcast(TArgs... args) const;

		/**
		 * @brief 등록된 모든 리스너를 제거합니다.
		 */
		void Clear() noexcept;

	private:
		/**
		 * @struct Subscription
		 * @brief 등록된 리스너의 식별자, 콜백, 연결 상태를 담는 구독 정보를 정의합니다.
		 */
		struct Subscription final
		{
			/**
			 * @brief 등록된 리스너를 제거할 때 사용하는 식별자.
			 */
			ListenerId id;

			/**
			 * @brief 브로드캐스트 시 호출할 리스너 콜백.
			 */
			Listener callback;

			/**
			 * @brief 리스너의 활성 연결 여부.
			 */
			bool isConnected = true;
		};

		/**
		 * @brief 등록된 리스너 구독 목록.
		 */
		std::vector<std::shared_ptr<Subscription>> subscriptions;

		/**
		 * @brief 새로 등록할 리스너에 부여할 다음 식별자 값.
		 */
		ListenerId nextListenerId = 1;
	};

	template <class... TArgs>
	Delegate<TArgs...>& Delegate<TArgs...>::operator+=(Listener callback) noexcept
	{
		AddListener(std::move(callback));
		return *this;
	}

	template <class... TArgs>
	typename Delegate<TArgs...>::ListenerId Delegate<TArgs...>::AddListener(Listener callback)
	{
		const ListenerId id = nextListenerId++;
		subscriptions.push_back(std::make_shared<Subscription>(Subscription{ id, std::move(callback) }));
		return id;
	}

	template <class... TArgs>
	void Delegate<TArgs...>::RemoveListener(ListenerId id) noexcept
	{
		const auto subscription = std::ranges::find(subscriptions, id, &Subscription::id);
		if (subscription != subscriptions.end())
		{
			(*subscription)->isConnected = false;
			subscriptions.erase(subscription);
		}
	}

	template <class... TArgs>
	void Delegate<TArgs...>::Clear() noexcept
	{
		for (const auto& subscription : subscriptions)
		{
			subscription->isConnected = false;
		}

		subscriptions.clear();
	}

	template <class... TArgs>
	void Delegate<TArgs...>::Broadcast(TArgs... args) const
	{
		const auto snapshot = subscriptions;
		for (const auto& subscription : snapshot)
		{
			if (subscription->isConnected && subscription->callback)
			{
				subscription->callback(args...);
			}
		}
	}
}
