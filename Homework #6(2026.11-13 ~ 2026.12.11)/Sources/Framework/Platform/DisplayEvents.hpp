/**
 * @file
 * @brief 창 생성, 닫기, 파괴, 포커스, 이동 및 크기 변경 이벤트 형식을 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Math/Vector2D.hpp"

#include "Display.hpp"

namespace TUK
{
	/**
	 * @struct DisplayCreateEvent
	 * @brief 창이 생성되었을 때 전달하는 디스플레이 이벤트 정보를 정의합니다.
	 */
	struct DisplayCreateEvent
	{
		/**
		 * @brief 새로 생성된 디스플레이.
		 */
		const Display* display = nullptr;
	};

	/**
	 * @struct DisplayCloseEvent
	 * @brief 창 닫기가 요청되었을 때 전달하는 디스플레이 이벤트 정보를 정의합니다.
	 */
	struct DisplayCloseEvent
	{
		/**
		 * @brief 닫기가 요청된 디스플레이.
		 */
		const Display* display = nullptr;
	};

	/**
	 * @struct DisplayDestroyEvent
	 * @brief 창 파괴 뒤에도 참조할 수 있는 디스플레이 식별자 이벤트 정보를 정의합니다.
	 */
	struct DisplayDestroyEvent
	{
		/**
		 * @brief 파괴된 디스플레이의 고유 식별자.
		 */
		Display::ID displayId{};
	};

	/**
	 * @struct DisplayFocusEvent
	 * @brief 창의 포커스 획득·상실 상태 변경 이벤트 정보를 정의합니다.
	 */
	struct DisplayFocusEvent
	{
		/**
		 * @brief 포커스 상태가 변경된 디스플레이.
		 */
		const Display* display = nullptr;

		/**
		 * @brief 창의 포커스 획득 여부.
		 */
		bool isFocused = false;
	};

	/**
	 * @struct DisplayMoveEvent
	 * @brief 창 위치 이동에 따른 화면 좌표 변경 이벤트 정보를 정의합니다.
	 */
	struct DisplayMoveEvent
	{
		/**
		 * @brief 위치가 변경된 디스플레이.
		 */
		const Display* display = nullptr;

		/**
		 * @brief 이동 후 창의 화면 좌표.
		 */
		Vector2D<I32> position{ 0, 0 };
	};

	/**
	 * @struct DisplayResizeEvent
	 * @brief 창의 클라이언트 영역 크기 변경 이벤트 정보를 정의합니다.
	 */
	struct DisplayResizeEvent
	{
		/**
		 * @brief 크기가 변경된 디스플레이.
		 */
		const Display* display = nullptr;

		/**
		 * @brief 크기 변경 이후의 클라이언트 영역 크기.
		 */
		Vector2D<I32> size{ 0, 0 };
	};
}
