/**
 * @file
 * @brief 창 입력 활성화 상태 변경 이벤트 구조체 `InputActivationEvent`를 선언합니다.
 */

#pragma once

#include "Event.hpp"

namespace TUK
{
	/**
	 * @struct InputActivationEvent
	 * @brief 앱의 입력 활성 상태 변경과 관련 디스플레이를 전달합니다.
	 */
	struct InputActivationEvent : Event
	{
		/**
		 * @brief 활성화 여부.
		 */
		bool isActive = false;
	};
}
