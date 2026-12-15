/**
 * @file
 * @brief 키보드·마우스 입력 코드 열거형과 프레임별 입력 상태 시스템을 선언합니다.
 */

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>

#include "Singleton.hpp"
#include "Vector2D.hpp"

namespace TUK
{
	/**
	 * @enum KeyCode
	 * @brief 키보드 입력을 식별하는 코드 값을 정의합니다.
	 */
	enum class KeyCode : std::uint8_t
	{
		/**
		 * @brief 지정된 키가 없는 상태를 의미합니다.
		 */
		NONE = 0,

		/**
		 * @brief 백스페이스 키를 의미합니다.
		 */
		BACKSPACE = 0x08,

		/**
		 * @brief 탭 키를 의미합니다.
		 */
		TAB = 0x09,

		/**
		 * @brief 엔터 키를 의미합니다.
		 */
		ENTER = 0x0D,

		/**
		 * @brief 좌우를 구분하지 않는 시프트 키를 의미합니다.
		 */
		SHIFT = 0x10,

		/**
		 * @brief 좌우를 구분하지 않는 컨트롤 키를 의미합니다.
		 */
		CONTROL = 0x11,

		/**
		 * @brief 좌우를 구분하지 않는 알트 키를 의미합니다.
		 */
		ALT = 0x12,

		/**
		 * @brief 이스케이프 키를 의미합니다.
		 */
		ESCAPE = 0x1B,

		/**
		 * @brief 스페이스바 키를 의미합니다.
		 */
		SPACE = 0x20,

		/**
		 * @brief 왼쪽 방향 키를 의미합니다.
		 */
		LEFT = 0x25,

		/**
		 * @brief 위쪽 방향 키를 의미합니다.
		 */
		UP = 0x26,

		/**
		 * @brief 오른쪽 방향 키를 의미합니다.
		 */
		RIGHT = 0x27,

		/**
		 * @brief 아래쪽 방향 키를 의미합니다.
		 */
		DOWN = 0x28,

		/**
		 * @brief 키보드 상단의 숫자 0 키를 의미합니다.
		 */
		ALPHA_0 = '0',

		/**
		 * @brief 키보드 상단의 숫자 1 키를 의미합니다.
		 */
		ALPHA_1 = '1',

		/**
		 * @brief 키보드 상단의 숫자 2 키를 의미합니다.
		 */
		ALPHA_2 = '2',

		/**
		 * @brief 키보드 상단의 숫자 3 키를 의미합니다.
		 */
		ALPHA_3 = '3',

		/**
		 * @brief 키보드 상단의 숫자 4 키를 의미합니다.
		 */
		ALPHA_4 = '4',

		/**
		 * @brief 키보드 상단의 숫자 5 키를 의미합니다.
		 */
		ALPHA_5 = '5',

		/**
		 * @brief 키보드 상단의 숫자 6 키를 의미합니다.
		 */
		ALPHA_6 = '6',

		/**
		 * @brief 키보드 상단의 숫자 7 키를 의미합니다.
		 */
		ALPHA_7 = '7',

		/**
		 * @brief 키보드 상단의 숫자 8 키를 의미합니다.
		 */
		ALPHA_8 = '8',

		/**
		 * @brief 키보드 상단의 숫자 9 키를 의미합니다.
		 */
		ALPHA_9 = '9',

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
	};

	/**
	 * @enum ButtonCode
	 * @brief 마우스 버튼 입력을 식별하는 코드 값을 정의합니다.
	 */
	enum class ButtonCode : std::uint8_t
	{
		/**
		 * @brief 마우스 왼쪽 버튼을 의미합니다.
		 */
		LEFT = 0,

		/**
		 * @brief 마우스 오른쪽 버튼을 의미합니다.
		 */
		RIGHT = 1,

		/**
		 * @brief 마우스 가운데 버튼을 의미합니다.
		 */
		MIDDLE = 2,

		/**
		 * @brief 마우스의 첫 번째 보조 버튼을 의미합니다.
		 */
		XBUTTON_1 = 3,

		/**
		 * @brief 마우스의 두 번째 보조 버튼을 의미합니다.
		 */
		XBUTTON_2 = 4,
	};

	/**
	 * @class InputSystem
	 * @brief 프레임별 키보드·마우스 상태를 수집하고 입력을 조회합니다.
	 */
	class InputSystem final : public Singleton<InputSystem>
	{
	public:
		InputSystem() = default;
		~InputSystem() override = default;

		/**
		 * @brief 입력 상태와 커서 잠금 정보를 초기 상태로 되돌립니다.
		 */
		void Reset();

		/**
		 * @brief 현재 프레임의 키보드 및 마우스 입력 상태를 갱신합니다.
		 */
		void Update();

		/**
		 * @brief 이번 갱신에서 해당 키를 처음 눌렀는지 확인합니다.
		 * @param key 눌림 시작을 확인할 키
		 * @return 이번 갱신에서 해당 입력이 눌렸는지 여부
		 */
		[[nodiscard]] bool IsKeyPressed(KeyCode key) const;

		/**
		 * @brief 지정한 키가 현재 눌려 있는지 확인합니다.
		 * @param key 현재 눌림을 확인할 키
		 * @return 지정한 키의 현재 눌림 여부
		 */
		[[nodiscard]] bool IsKeyDown(KeyCode key) const;

		/**
		 * @brief 지정한 키를 이번 갱신에서 뗐는지 확인합니다.
		 * @param key 해제 여부를 확인할 키
		 * @return 이번 갱신에서 해당 입력이 해제되었는지 여부
		 */
		[[nodiscard]] bool IsKeyUp(KeyCode key) const;

		/**
		 * @brief 이번 갱신에서 해당 버튼을 처음 눌렀는지 확인합니다.
		 * @param button 눌림 시작을 확인할 마우스 버튼
		 * @return 이번 갱신에서 해당 입력이 눌렸는지 여부
		 */
		[[nodiscard]] bool IsButtonPressed(ButtonCode button) const;

		/**
		 * @brief 지정한 마우스 버튼이 현재 눌려 있는지 확인합니다.
		 * @param button 현재 눌림을 확인할 마우스 버튼
		 * @return 지정한 버튼의 현재 눌림 여부
		 */
		[[nodiscard]] bool IsButtonDown(ButtonCode button) const;

		/**
		 * @brief 지정한 마우스 버튼을 이번 갱신에서 뗐는지 확인합니다.
		 * @param button 해제 여부를 확인할 마우스 버튼
		 * @return 이번 갱신에서 해당 입력이 해제되었는지 여부
		 */
		[[nodiscard]] bool IsButtonUp(ButtonCode button) const;

		/**
		 * @brief 마우스 위치를 반환합니다.
		 * @return 마우스 위치 참조
		 */
		[[nodiscard]] const Vector2D& GetMousePosition() const;

		/**
		 * @brief 마우스 변화량을 반환합니다.
		 * @return 마우스 변화량
		 */
		[[nodiscard]] Vector2D GetMouseDelta() const;

		/**
		 * @brief 지정한 값에 따라 마우스 커서의 잠금을 설정합니다.
		 * @param isLocked 커서를 잠그려면 true, 잠금을 풀려면 false
		 */
		void SetCursorLock(bool isLocked);

		/**
		 * @brief 마우스 커서가 잠겨 있는지 확인합니다.
		 * @return 마우스 커서 잠금 여부
		 */
		[[nodiscard]] bool IsCursorLocked() const noexcept;

	private:
		/**
		 * @brief 입력 상태를 기록할 키의 개수.
		 */
		static constexpr std::size_t KeyCount{ 256 };

		/**
		 * @brief 입력 상태를 기록할 마우스 버튼의 개수.
		 */
		static constexpr std::size_t ButtonCount{ 5 };

		/**
		 * @brief 이번 갱신에서 수집한 키별 눌림 상태.
		 */
		std::array<bool, KeyCount> keyStates;

		/**
		 * @brief 직전 키 상태 목록.
		 */
		std::array<bool, KeyCount> prevKeyStates;

		/**
		 * @brief 이번 갱신에서 수집한 마우스 버튼별 눌림 상태.
		 */
		std::array<bool, ButtonCount> buttonStates;

		/**
		 * @brief 직전 버튼 상태 목록.
		 */
		std::array<bool, ButtonCount> prevButtonStates;

		/**
		 * @brief 마우스 위치.
		 */
		Vector2D mousePosition{ 0.0f, 0.0f };

		/**
		 * @brief 직전 마우스 위치.
		 */
		Vector2D prevMousePosition{ 0.0f, 0.0f };

		/**
		 * @brief 마우스 커서 잠금 활성화 여부.
		 */
		bool isCursorLocked{ false };
	};
}
