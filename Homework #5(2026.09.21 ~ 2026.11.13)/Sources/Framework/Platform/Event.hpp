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
		 * @brief 디스플레이.
		 */
		const Display* display = nullptr;
	};
}
