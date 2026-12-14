/**
 * @file
 * @brief 앱의 입력 활성 상태 변경과 관련 디스플레이 이벤트 정보를 선언합니다.
 */

#pragma once

namespace TUK
{
	class Display;

	/**
	 * @struct InputActivationEvent
	 * @brief 앱의 입력 활성 상태 변경과 관련 디스플레이 이벤트 정보를 정의합니다.
	 */
	struct InputActivationEvent
	{
		/**
		 * @brief 입력 활성 상태가 변경된 디스플레이.
		 */
		const Display* display = nullptr;

		/**
		 * @brief 앱의 입력 활성화 여부.
		 */
		bool isActive = false;
	};
}
