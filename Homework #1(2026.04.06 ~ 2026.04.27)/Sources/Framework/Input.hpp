/**
 * @file
 * @brief 키보드·마우스 버튼 입력 상태와 마우스 좌표를 관리하는 정적 입력 클래스를 선언합니다.
 */

#pragma once

#include "Vector2D.hpp"

namespace TUK
{
	/**
	 * @class Input
	 * @brief 키와 마우스의 현재 상태 및 프레임 간 전이를 관리합니다.
	 */
	class Input final
	{
		STATIC_CLASS(Input)
	public:
		/**
		 * @enum InputState
		 * @brief 프레임별 버튼 누름 상태를 정의합니다.
		 */
		enum class InputState : unsigned char
		{
			/**
			 * @brief 누르지 않은 상태를 의미합니다.
			 */
			IDLE,

			/**
			 * @brief 이번 프레임에 처음 눌린 상태를 의미합니다.
			 */
			PRESSED,

			/**
			 * @brief 이전 프레임부터 누르고 있는 상태를 의미합니다.
			 */
			HELD,

			/**
			 * @brief 이번 프레임에 놓은 상태를 의미합니다.
			 */
			RELEASED
		};

		/**
		 * @brief 지정한 키의 입력 상태를 기록합니다.
		 * @param key 상태를 기록할 키
		 * @param state 해당 키에 기록할 눌림 또는 해제 상태
		 */
		static void SetKeyState(int key, InputState state);

		/**
		 * @brief 지정한 마우스 버튼의 입력 상태를 기록합니다.
		 * @param button 상태를 기록할 마우스 버튼
		 * @param state 해당 버튼에 기록할 눌림 또는 해제 상태
		 */
		static void SetMouseButtonState(int button, InputState state);

		/**
		 * @brief 지정한 좌표를 현재 마우스 위치로 기록합니다.
		 * @param[in] position 기록할 마우스의 현재 좌표
		 */
		static void SetMousePosition(const Vector2D& position);

		/**
		 * @brief 이번 갱신에서 해당 키를 처음 눌렀는지 확인합니다.
		 * @param key 이번 프레임의 눌림 시작을 확인할 키
		 * @return 이번 프레임의 지정 키 눌림 여부
		 */
		[[nodiscard]] static bool IsKeyPressed(int key);

		/**
		 * @brief 해당 키를 누르고 있는지 확인합니다.
		 * @param key 계속 누르고 있는지 확인할 키
		 * @return 지정한 키의 현재 눌림 여부
		 */
		[[nodiscard]] static bool IsKeyHeld(int key);

		/**
		 * @brief 이번 갱신에서 해당 키를 뗐는지 확인합니다.
		 * @param key 이번 프레임에 떼었는지 확인할 키
		 * @return 이번 프레임의 지정 키 해제 여부
		 */
		[[nodiscard]] static bool IsKeyReleased(int key);

		/**
		 * @brief 지정한 마우스 버튼을 이번 프레임에 처음 눌렀는지 확인합니다.
		 * @param button 눌림 시작을 확인할 마우스 버튼
		 * @return 이번 프레임의 지정 마우스 버튼 눌림 여부
		 */
		[[nodiscard]] static bool IsMouseButtonPressed(int button);

		/**
		 * @brief 지정한 마우스 버튼을 계속 누르고 있는지 확인합니다.
		 * @param button 유지 중인지 확인할 마우스 버튼
		 * @return 지정한 마우스 버튼의 현재 눌림 여부
		 */
		[[nodiscard]] static bool IsMouseButtonHeld(int button);

		/**
		 * @brief 지정한 마우스 버튼을 이번 프레임에 떼었는지 확인합니다.
		 * @param button 해제 여부를 확인할 마우스 버튼
		 * @return 이번 프레임의 지정 마우스 버튼 해제 여부
		 */
		[[nodiscard]] static bool IsMouseButtonReleased(int button);

		/**
		 * @brief 마우스 위치를 반환합니다.
		 * @return 마우스 위치
		 */
		[[nodiscard]] static Vector2D GetMousePosition();

		/**
		 * @brief 마우스 위치 변화량을 반환합니다.
		 * @return 마우스 위치 변화량
		 */
		[[nodiscard]] static Vector2D GetMousePositionDelta();

		/**
		 * @brief 프레임 종료 시 버튼 입력 상태 전이와 마우스 위치 변화 기준을 갱신합니다.
		 */
		static void Update();

	private:
		/**
		 * @brief 입력 상태를 저장할 키 개수의 상한.
		 */
		static constexpr std::size_t MAX_KEYS = 256;

		/**
		 * @brief 입력 상태를 저장할 마우스 버튼 개수의 상한.
		 */
		static constexpr std::size_t MAX_MOUSE_BUTTONS = 5;

		/**
		 * @brief 키 상태 목록.
		 */
		static std::array<InputState, MAX_KEYS> keyStates;

		/**
		 * @brief 버튼 상태 목록.
		 */
		static std::array<InputState, MAX_MOUSE_BUTTONS> buttonStates;

		/**
		 * @brief 직전 마우스 위치.
		 */
		static Vector2D lastMousePosition;

		/**
		 * @brief 현재 마우스 위치.
		 */
		static Vector2D currentMousePosition;
	};
}
