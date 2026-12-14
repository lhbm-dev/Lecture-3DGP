/**
 * @file
 * @brief 새 창 생성 시 초기 속성을 지정하는 `DisplayOptions` 구조체를 선언합니다.
 */

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>

#include "../Core/Common.hpp"

#include "../Math/Vector2D.hpp"

namespace TUK
{
	/**
	 * @struct DisplayOptions
	 * @brief 초기 창의 제목, 위치, 크기, 스타일 및 표시 상태를 정의합니다.
	 */
	struct DisplayOptions final
	{
		/**
		 * @brief 초기 창 제목 문자열.
		 */
		LPCTSTR caption;

		/**
		 * @brief 초기 창 좌상단 위치.
		 */
		Vector2D<I32> position;

		/**
		 * @brief 초기 창 전체 크기.
		 */
		Vector2D<I32> size;

		/**
		 * @brief 기본 Win32 창 스타일 플래그.
		 */
		DWORD style;

		/**
		 * @brief 확장 Win32 창 스타일 플래그.
		 */
		DWORD styleEx;

		/**
		 * @brief 초기 창 표시 명령 (`SW_*` 상수).
		 */
		I32 show;
	};
}
