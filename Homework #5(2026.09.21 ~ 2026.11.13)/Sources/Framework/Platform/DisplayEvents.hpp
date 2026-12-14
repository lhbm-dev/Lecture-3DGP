/**
 * @file
 * @brief 디스플레이 생성, 닫힘, 포커스, 이동과 크기 변경 이벤트 구조체를 선언합니다.
 */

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
	 * @brief 창이 파괴된 직후 전달할 디스플레이 이벤트 정보를 정의합니다.
	 */
	struct DisplayDestroyEvent : Event
	{};

	/**
	 * @struct DisplayFocusEvent
	 * @brief 창이 포커스를 얻었거나 잃었을 때 전달할 이벤트 정보를 정의합니다.
	 */
	struct DisplayFocusEvent : Event
	{
		/**
		 * @brief 해당 디스플레이의 입력 포커스 보유 여부.
		 */
		bool isFocused = false;
	};

	/**
	 * @struct DisplayMoveEvent
	 * @brief 창의 화면 좌표가 이동했을 때 전달할 위치 이벤트 정보를 정의합니다.
	 */
	struct DisplayMoveEvent : Event
	{
		/**
		 * @brief 이동 후 창의 화면 좌표(픽셀).
		 */
		Vector2D<I32> position{ 0, 0 };
	};

	/**
	 * @struct DisplayResizeEvent
	 * @brief 창의 클라이언트 영역 크기가 변경됐을 때 전달할 이벤트 정보를 정의합니다.
	 */
	struct DisplayResizeEvent : Event
	{
		/**
		 * @brief 변경 후 창의 클라이언트 영역 크기(픽셀).
		 */
		Vector2D<I32> size{ 0, 0 };
	};
}
