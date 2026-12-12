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
		 * @brief `caption`.
		 */
		LPCTSTR caption;

		/**
		 * @brief 위치.
		 */
		Vector2D<I32> position;

		/**
		 * @brief 크기.
		 */
		Vector2D<I32> size;

		/**
		 * @brief 스타일.
		 */
		DWORD style;

		/**
		 * @brief 확장 스타일.
		 */
		DWORD styleEx;

		/**
		 * @brief `show`.
		 */
		I32 show;
	};
}
