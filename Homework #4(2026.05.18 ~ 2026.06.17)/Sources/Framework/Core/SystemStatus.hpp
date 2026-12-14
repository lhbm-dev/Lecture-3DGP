/**
 * @file
 * @brief 시스템 생명주기 처리 결과를 나타내는 `SystemStatus` 열거형을 선언합니다.
 */

#pragma once

#include "Common.hpp"

namespace TUK
{
	/**
	 * @enum SystemStatus
	 * @brief 생명주기 콜백의 처리 결과와 실행 지속 여부를 정의합니다.
	 */
	enum class SystemStatus : U8
	{
		/**
		 * @brief 시스템 작업이 성공으로 종료되는 상태를 의미합니다.
		 */
		SUCCESS,

		/**
		 * @brief 시스템 작업이 실패하여 계속할 수 없는 상태를 의미합니다.
		 */
		FAILURE,

		/**
		 * @brief 시스템 처리를 계속할 수 있는 상태를 의미합니다.
		 */
		CONTINUE,
	};
}
