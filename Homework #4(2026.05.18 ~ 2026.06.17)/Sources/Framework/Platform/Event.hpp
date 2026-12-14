/**
 * @file
 * @brief 플랫폼 이벤트가 공통으로 포함하는 기본 `Event` 구조체를 선언합니다.
 */

#pragma once

namespace TUK
{
	class Display;

	/**
	 * @struct Event
	 * @brief 이벤트 시스템에서 전달할 이벤트의 공통 데이터를 정의합니다.
	 */
	struct Event
	{
		/**
		 * @brief 이벤트가 발생한 대상 디스플레이 참조.
		 */
		const Display& display;
	};
}
