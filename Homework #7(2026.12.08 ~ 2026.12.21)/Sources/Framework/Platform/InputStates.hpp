/**
 * @file
 * @brief 키보드 키와 마우스 버튼을 식별하는 열거형을 선언합니다.
 */

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>

#include <gameinput/gameinput.h>

#include "../Core/Types.hpp"

namespace TUK
{
	/**
	 * @enum KeyCode
	 * @brief 키보드 입력을 식별하는 코드 값을 정의합니다.
	 */
	enum class KeyCode : U8
	{
		/**
		 * @brief 지정된 키가 없는 상태를 의미합니다.
		 */
		NONE = 0x00,

		/**
		 * @brief 백스페이스 키를 의미합니다.
		 */
		BACKSPACE = VK_BACK,

		/**
		 * @brief 탭 키를 의미합니다.
		 */
		TAB = VK_TAB,

		/**
		 * @brief 엔터 키를 의미합니다.
		 */
		ENTER = VK_RETURN,

		/**
		 * @brief 좌우를 구분하지 않는 시프트 키를 의미합니다.
		 */
		SHIFT = VK_SHIFT,

		/**
		 * @brief 좌우를 구분하지 않는 컨트롤 키를 의미합니다.
		 */
		CONTROL = VK_CONTROL,

		/**
		 * @brief 좌우를 구분하지 않는 알트 키를 의미합니다.
		 */
		ALT = VK_MENU,

		/**
		 * @brief 일시 정지 키를 의미합니다.
		 */
		PAUSE = VK_PAUSE,

		/**
		 * @brief 대문자 잠금 키를 의미합니다.
		 */
		CAPS_LOCK = VK_CAPITAL,

		/**
		 * @brief 이스케이프 키를 의미합니다.
		 */
		ESCAPE = VK_ESCAPE,

		/**
		 * @brief 스페이스바 키를 의미합니다.
		 */
		SPACE = VK_SPACE,

		/**
		 * @brief 이전 페이지 이동 키를 의미합니다.
		 */
		PAGE_UP = VK_PRIOR,

		/**
		 * @brief 다음 페이지 이동 키를 의미합니다.
		 */
		PAGE_DOWN = VK_NEXT,

		/**
		 * @brief 엔드 키를 의미합니다.
		 */
		END = VK_END,

		/**
		 * @brief 홈 키를 의미합니다.
		 */
		HOME = VK_HOME,

		/**
		 * @brief 왼쪽 방향 키를 의미합니다.
		 */
		LEFT = VK_LEFT,

		/**
		 * @brief 위쪽 방향 키를 의미합니다.
		 */
		UP = VK_UP,

		/**
		 * @brief 오른쪽 방향 키를 의미합니다.
		 */
		RIGHT = VK_RIGHT,

		/**
		 * @brief 아래쪽 방향 키를 의미합니다.
		 */
		DOWN = VK_DOWN,

		/**
		 * @brief 화면 캡처 키를 의미합니다.
		 */
		PRINT_SCREEN = VK_SNAPSHOT,

		/**
		 * @brief 삽입 키를 의미합니다.
		 */
		INSERT = VK_INSERT,

		/**
		 * @brief 삭제 키를 의미합니다.
		 */
		DELETE_KEY = VK_DELETE,

		/**
		 * @brief 키보드 상단의 숫자 0 키를 의미합니다.
		 */
		D0 = '0',

		/**
		 * @brief 키보드 상단의 숫자 1 키를 의미합니다.
		 */
		D1 = '1',

		/**
		 * @brief 키보드 상단의 숫자 2 키를 의미합니다.
		 */
		D2 = '2',

		/**
		 * @brief 키보드 상단의 숫자 3 키를 의미합니다.
		 */
		D3 = '3',

		/**
		 * @brief 키보드 상단의 숫자 4 키를 의미합니다.
		 */
		D4 = '4',

		/**
		 * @brief 키보드 상단의 숫자 5 키를 의미합니다.
		 */
		D5 = '5',

		/**
		 * @brief 키보드 상단의 숫자 6 키를 의미합니다.
		 */
		D6 = '6',

		/**
		 * @brief 키보드 상단의 숫자 7 키를 의미합니다.
		 */
		D7 = '7',

		/**
		 * @brief 키보드 상단의 숫자 8 키를 의미합니다.
		 */
		D8 = '8',

		/**
		 * @brief 키보드 상단의 숫자 9 키를 의미합니다.
		 */
		D9 = '9',

		/**
		 * @brief 알파벳 에이 키를 의미합니다.
		 */
		A = 'A',

		/**
		 * @brief 알파벳 비 키를 의미합니다.
		 */
		B = 'B',

		/**
		 * @brief 알파벳 씨 키를 의미합니다.
		 */
		C = 'C',

		/**
		 * @brief 알파벳 디 키를 의미합니다.
		 */
		D = 'D',

		/**
		 * @brief 알파벳 이 키를 의미합니다.
		 */
		E = 'E',

		/**
		 * @brief 알파벳 에프 키를 의미합니다.
		 */
		F = 'F',

		/**
		 * @brief 알파벳 지 키를 의미합니다.
		 */
		G = 'G',

		/**
		 * @brief 알파벳 에이치 키를 의미합니다.
		 */
		H = 'H',

		/**
		 * @brief 알파벳 아이 키를 의미합니다.
		 */
		I = 'I',

		/**
		 * @brief 알파벳 제이 키를 의미합니다.
		 */
		J = 'J',

		/**
		 * @brief 알파벳 케이 키를 의미합니다.
		 */
		K = 'K',

		/**
		 * @brief 알파벳 엘 키를 의미합니다.
		 */
		L = 'L',

		/**
		 * @brief 알파벳 엠 키를 의미합니다.
		 */
		M = 'M',

		/**
		 * @brief 알파벳 엔 키를 의미합니다.
		 */
		N = 'N',

		/**
		 * @brief 알파벳 오 키를 의미합니다.
		 */
		O = 'O',

		/**
		 * @brief 알파벳 피 키를 의미합니다.
		 */
		P = 'P',

		/**
		 * @brief 알파벳 큐 키를 의미합니다.
		 */
		Q = 'Q',

		/**
		 * @brief 알파벳 알 키를 의미합니다.
		 */
		R = 'R',

		/**
		 * @brief 알파벳 에스 키를 의미합니다.
		 */
		S = 'S',

		/**
		 * @brief 알파벳 티 키를 의미합니다.
		 */
		T = 'T',

		/**
		 * @brief 알파벳 유 키를 의미합니다.
		 */
		U = 'U',

		/**
		 * @brief 알파벳 브이 키를 의미합니다.
		 */
		V = 'V',

		/**
		 * @brief 알파벳 더블유 키를 의미합니다.
		 */
		W = 'W',

		/**
		 * @brief 알파벳 엑스 키를 의미합니다.
		 */
		X = 'X',

		/**
		 * @brief 알파벳 와이 키를 의미합니다.
		 */
		Y = 'Y',

		/**
		 * @brief 알파벳 제트 키를 의미합니다.
		 */
		Z = 'Z',

		/**
		 * @brief 왼쪽 운영체제 로고 키를 의미합니다.
		 */
		LEFT_SUPER = VK_LWIN,

		/**
		 * @brief 오른쪽 운영체제 로고 키를 의미합니다.
		 */
		RIGHT_SUPER = VK_RWIN,

		/**
		 * @brief 숫자 키패드의 0 키를 의미합니다.
		 */
		NUMPAD0 = VK_NUMPAD0,

		/**
		 * @brief 숫자 키패드의 1 키를 의미합니다.
		 */
		NUMPAD1 = VK_NUMPAD1,

		/**
		 * @brief 숫자 키패드의 2 키를 의미합니다.
		 */
		NUMPAD2 = VK_NUMPAD2,

		/**
		 * @brief 숫자 키패드의 3 키를 의미합니다.
		 */
		NUMPAD3 = VK_NUMPAD3,

		/**
		 * @brief 숫자 키패드의 4 키를 의미합니다.
		 */
		NUMPAD4 = VK_NUMPAD4,

		/**
		 * @brief 숫자 키패드의 5 키를 의미합니다.
		 */
		NUMPAD5 = VK_NUMPAD5,

		/**
		 * @brief 숫자 키패드의 6 키를 의미합니다.
		 */
		NUMPAD6 = VK_NUMPAD6,

		/**
		 * @brief 숫자 키패드의 7 키를 의미합니다.
		 */
		NUMPAD7 = VK_NUMPAD7,

		/**
		 * @brief 숫자 키패드의 8 키를 의미합니다.
		 */
		NUMPAD8 = VK_NUMPAD8,

		/**
		 * @brief 숫자 키패드의 9 키를 의미합니다.
		 */
		NUMPAD9 = VK_NUMPAD9,

		/**
		 * @brief 숫자 키패드의 곱하기 키를 의미합니다.
		 */
		MULTIPLY = VK_MULTIPLY,

		/**
		 * @brief 숫자 키패드의 더하기 키를 의미합니다.
		 */
		ADD = VK_ADD,

		/**
		 * @brief 숫자 키패드의 구분 기호 키를 의미합니다.
		 */
		SEPARATOR = VK_SEPARATOR,

		/**
		 * @brief 숫자 키패드의 빼기 키를 의미합니다.
		 */
		SUBTRACT = VK_SUBTRACT,

		/**
		 * @brief 숫자 키패드의 소수점 키를 의미합니다.
		 */
		DECIMAL = VK_DECIMAL,

		/**
		 * @brief 숫자 키패드의 나누기 키를 의미합니다.
		 */
		DIVIDE = VK_DIVIDE,

		/**
		 * @brief 1번 기능 키를 의미합니다.
		 */
		F1 = VK_F1,

		/**
		 * @brief 2번 기능 키를 의미합니다.
		 */
		F2 = VK_F2,

		/**
		 * @brief 3번 기능 키를 의미합니다.
		 */
		F3 = VK_F3,

		/**
		 * @brief 4번 기능 키를 의미합니다.
		 */
		F4 = VK_F4,

		/**
		 * @brief 5번 기능 키를 의미합니다.
		 */
		F5 = VK_F5,

		/**
		 * @brief 6번 기능 키를 의미합니다.
		 */
		F6 = VK_F6,

		/**
		 * @brief 7번 기능 키를 의미합니다.
		 */
		F7 = VK_F7,

		/**
		 * @brief 8번 기능 키를 의미합니다.
		 */
		F8 = VK_F8,

		/**
		 * @brief 9번 기능 키를 의미합니다.
		 */
		F9 = VK_F9,

		/**
		 * @brief 10번 기능 키를 의미합니다.
		 */
		F10 = VK_F10,

		/**
		 * @brief 11번 기능 키를 의미합니다.
		 */
		F11 = VK_F11,

		/**
		 * @brief 12번 기능 키를 의미합니다.
		 */
		F12 = VK_F12,

		/**
		 * @brief 숫자 키패드 잠금 키를 의미합니다.
		 */
		NUM_LOCK = VK_NUMLOCK,

		/**
		 * @brief 스크롤 잠금 키를 의미합니다.
		 */
		SCROLL_LOCK = VK_SCROLL,

		/**
		 * @brief 왼쪽 시프트 키를 의미합니다.
		 */
		LEFT_SHIFT = VK_LSHIFT,

		/**
		 * @brief 오른쪽 시프트 키를 의미합니다.
		 */
		RIGHT_SHIFT = VK_RSHIFT,

		/**
		 * @brief 왼쪽 컨트롤 키를 의미합니다.
		 */
		LEFT_CONTROL = VK_LCONTROL,

		/**
		 * @brief 오른쪽 컨트롤 키를 의미합니다.
		 */
		RIGHT_CONTROL = VK_RCONTROL,

		/**
		 * @brief 왼쪽 알트 키를 의미합니다.
		 */
		LEFT_ALT = VK_LMENU,

		/**
		 * @brief 오른쪽 알트 키를 의미합니다.
		 */
		RIGHT_ALT = VK_RMENU
	};

	/**
	 * @enum ButtonCode
	 * @brief 마우스 버튼 입력을 식별하는 코드 값을 정의합니다.
	 */
	enum class ButtonCode : U32
	{
		/**
		 * @brief 지정된 마우스 버튼이 없는 상태를 의미합니다.
		 */
		NONE = GameInput::v3::GameInputMouseNone,

		/**
		 * @brief 마우스 왼쪽 버튼을 의미합니다.
		 */
		LEFT = GameInput::v3::GameInputMouseLeftButton,

		/**
		 * @brief 마우스 오른쪽 버튼을 의미합니다.
		 */
		RIGHT = GameInput::v3::GameInputMouseRightButton,

		/**
		 * @brief 마우스 가운데 버튼을 의미합니다.
		 */
		MIDDLE = GameInput::v3::GameInputMouseMiddleButton,

		/**
		 * @brief 마우스의 첫 번째 보조 버튼을 의미합니다.
		 */
		X1 = GameInput::v3::GameInputMouseButton4,

		/**
		 * @brief 마우스의 두 번째 보조 버튼을 의미합니다.
		 */
		X2 = GameInput::v3::GameInputMouseButton5,

		/**
		 * @brief 마우스 휠을 왼쪽으로 기울이는 입력을 의미합니다.
		 */
		WHEEL_TILT_LEFT = GameInput::v3::GameInputMouseWheelTiltLeft,

		/**
		 * @brief 마우스 휠을 오른쪽으로 기울이는 입력을 의미합니다.
		 */
		WHEEL_TILT_RIGHT = GameInput::v3::GameInputMouseWheelTiltRight
	};
}
