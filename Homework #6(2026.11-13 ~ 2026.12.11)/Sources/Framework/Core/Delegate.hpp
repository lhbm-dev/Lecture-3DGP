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
	 * @brief 리스너 식별자를 이용해 콜백을 등록하고 호출 도중의 해제를 안전하게 반영합니다.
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
		 * @brief 리스너를 추가합니다.
		 * @param callback 콜백
		 * @return 추가한 리스너를 해제할 때 사용할 식별자
		 */
		ListenerId AddListener(Listener callback);

		/**
		 * @brief 리스너를 제거합니다.
		 * @param id 식별자
		 */
		void RemoveListener(ListenerId id) noexcept;

		/**
		 * @brief 현재 등록된 리스너 목록을 복사해 호출 중 추가 및 해제가 진행 중인 순회를 무효화하지 않도록 합니다.
		 * @param[in] args 리스너에 전달할 인자
		 */
		void Broadcast(TArgs... args) const;

		/**
		 * @brief 등록된 모든 리스너를 제거합니다.
		 */
		void Clear() noexcept;

	private:
		/**
		 * @struct Subscription
		 * @brief 리스너 식별자, 콜백과 연결 상태를 함께 보관합니다.
		 */
		struct Subscription final
		{
			/**
			 * @brief 등록된 리스너를 제거할 때 사용하는 식별자.
			 */
			ListenerId id;

			/**
			 * @brief 델리게이트가 브로드캐스트할 때 호출할 리스너 함수.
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
		 * @brief 다음 리스너 식별자.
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
