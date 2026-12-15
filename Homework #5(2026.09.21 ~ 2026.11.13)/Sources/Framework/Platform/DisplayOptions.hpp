/**
 * @file
 * @brief 디스플레이 창 생성에 사용하는 초기 옵션 구조체를 선언합니다.
 */

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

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
		 * @brief 생성할 창의 제목 표시줄 문자열.
		 */
		LPCWSTR caption;

		/**
		 * @brief 생성할 창의 화면 좌표 위치(픽셀).
		 */
		Vector2D<I32> position;

		/**
		 * @brief 생성할 창의 클라이언트 영역 크기(픽셀).
		 */
		Vector2D<I32> size;

		/**
		 * @brief Win32 기본 창 스타일 플래그.
		 */
		DWORD style;

		/**
		 * @brief Win32 확장 창 스타일 플래그.
		 */
		DWORD styleEx;

		/**
		 * @brief 생성 직후 창을 표시하는 방식(`ShowWindow` 명령 값).
		 */
		I32 show;
	};
}
