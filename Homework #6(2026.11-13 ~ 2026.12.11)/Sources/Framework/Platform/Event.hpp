/**
 * @file
 * @brief 이벤트 서브시스템에서 지원하는 페이로드와 타입 제약을 정의합니다.
 */

#pragma once

#include <concepts>
#include <variant>

#include "DisplayEvents.hpp"
#include "InputEvents.hpp"

namespace TUK
{
	/**
	 * @brief 플랫폼과 입력 이벤트를 하나로 보관하는 공용 이벤트 타입을 정의합니다.
	 */
	using Event = std::variant<
		DisplayCreateEvent,
		DisplayCloseEvent,
		DisplayDestroyEvent,
		DisplayFocusEvent,
		DisplayMoveEvent,
		DisplayResizeEvent,
		InputActivationEvent>;

	template <class TEvent>
	concept EventType = []<class... TEvents>(const std::variant<TEvents...>*)
	{
		return (std::same_as<TEvent, TEvents> || ...);
	}(static_cast<const Event*>(nullptr));
}
