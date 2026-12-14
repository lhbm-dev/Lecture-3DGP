/**
 * @file
 * @brief 모든 플랫폼 이벤트가 공유하는 기반 이벤트 구조체를 선언합니다.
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
		 * @brief 이벤트가 발생한 디스플레이 포인터.
		 */
		const Display* display = nullptr;
	};
}
