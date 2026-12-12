#pragma once

namespace TUK
{
	class Display;

	/**
	 * @struct InputActivationEvent
	 * @brief 앱의 입력 활성 상태 변경과 관련 디스플레이를 전달합니다.
	 */
	struct InputActivationEvent
	{
		/**
		 * @brief 디스플레이.
		 */
		const Display* display = nullptr;

		/**
		 * @brief 활성화 여부.
		 */
		bool isActive = false;
	};
}
