/**
 * @file
 * @brief 초기 창의 제목, 위치, 크기, 스타일 및 표시 상태를 지정하는 옵션 형식을 선언합니다.
 */

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include "../Core/Types.hpp"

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
		 * @brief 창 제목 표시줄에 출력할 문자열.
		 */
		LPCWSTR caption;

		/**
		 * @brief 창을 만들 때 사용할 초기 화면 위치.
		 */
		Vector2D<I32> position;

		/**
		 * @brief 창을 만들 때 사용할 초기 클라이언트 영역 크기.
		 */
		Vector2D<I32> size;

		/**
		 * @brief 창에 적용할 Win32 스타일 플래그.
		 */
		DWORD style;

		/**
		 * @brief 창에 적용할 Win32 확장 스타일 플래그.
		 */
		DWORD styleEx;

		/**
		 * @brief 창을 처음 표시할 때 적용할 표시 명령.
		 */
		I32 show;
	};
}
