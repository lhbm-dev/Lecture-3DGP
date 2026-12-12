#pragma once

#include "../Core/Common.hpp"

#include "../Math/Vector2D.hpp"

#include "Event.hpp"

namespace TUK
{
	/**
	 * @struct DisplayCreateEvent
	 * @brief 창이 만들어졌을 때 전달할 디스플레이 참조를 정의합니다.
	 */
	struct DisplayCreateEvent : Event
	{};

	/**
	 * @struct DisplayCloseEvent
	 * @brief 창 닫기가 요청됐을 때 전달할 디스플레이 참조를 정의합니다.
	 */
	struct DisplayCloseEvent : Event
	{};

	/**
	 * @struct DisplayDestroyEvent
	 * @brief 창 파괴 뒤에도 사용할 수 있는 디스플레이 식별자를 전달합니다.
	 */
	struct DisplayDestroyEvent : Event
	{};

	/**
	 * @struct DisplayFocusEvent
	 * @brief 창이 포커스를 얻었는지 잃었는지와 해당 디스플레이를 전달합니다.
	 */
	struct DisplayFocusEvent : Event
	{
		/**
		 * @brief `Focused` 여부.
		 */
		bool isFocused = false;
	};

	/**
	 * @struct DisplayMoveEvent
	 * @brief 창의 이동으로 갱신된 위치와 해당 디스플레이를 전달합니다.
	 */
	struct DisplayMoveEvent : Event
	{
		/**
		 * @brief 위치.
		 */
		Vector2D<I32> position{ 0, 0 };
	};

	/**
	 * @struct DisplayResizeEvent
	 * @brief 창의 클라이언트 영역 크기와 해당 디스플레이를 전달합니다.
	 */
	struct DisplayResizeEvent : Event
	{
		/**
		 * @brief 크기.
		 */
		Vector2D<I32> size{ 0, 0 };
	};
}
