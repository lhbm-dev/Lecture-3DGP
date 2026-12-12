#pragma once

#include "../Core/Types.hpp"

#include "../Math/Vector2D.hpp"

#include "Display.hpp"

namespace TUK
{
	/**
	 * @struct DisplayCreateEvent
	 * @brief 창이 만들어졌을 때 전달할 디스플레이 참조를 정의합니다.
	 */
	struct DisplayCreateEvent
	{
		/**
		 * @brief 디스플레이.
		 */
		const Display* display = nullptr;
	};

	/**
	 * @struct DisplayCloseEvent
	 * @brief 창 닫기가 요청됐을 때 전달할 디스플레이 참조를 정의합니다.
	 */
	struct DisplayCloseEvent
	{
		/**
		 * @brief 디스플레이.
		 */
		const Display* display = nullptr;
	};

	/**
	 * @struct DisplayDestroyEvent
	 * @brief 창 파괴 뒤에도 사용할 수 있는 디스플레이 식별자를 전달합니다.
	 */
	struct DisplayDestroyEvent
	{
		/**
		 * @brief 디스플레이 식별자.
		 */
		Display::ID displayId{};
	};

	/**
	 * @struct DisplayFocusEvent
	 * @brief 창이 포커스를 얻었는지 잃었는지와 해당 디스플레이를 전달합니다.
	 */
	struct DisplayFocusEvent
	{
		/**
		 * @brief 디스플레이.
		 */
		const Display* display = nullptr;

		/**
		 * @brief 창의 포커스 획득 여부.
		 */
		bool isFocused = false;
	};

	/**
	 * @struct DisplayMoveEvent
	 * @brief 창의 이동으로 갱신된 위치와 해당 디스플레이를 전달합니다.
	 */
	struct DisplayMoveEvent
	{
		/**
		 * @brief 디스플레이.
		 */
		const Display* display = nullptr;

		/**
		 * @brief 이동 후 창의 화면 좌표.
		 */
		Vector2D<I32> position{ 0, 0 };
	};

	/**
	 * @struct DisplayResizeEvent
	 * @brief 창의 클라이언트 영역 크기와 해당 디스플레이를 전달합니다.
	 */
	struct DisplayResizeEvent
	{
		/**
		 * @brief 디스플레이.
		 */
		const Display* display = nullptr;

		/**
		 * @brief 크기 변경 이후의 클라이언트 영역 크기.
		 */
		Vector2D<I32> size{ 0, 0 };
	};
}
