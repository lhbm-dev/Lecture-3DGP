/**
 * @file
 * @brief 키보드와 마우스 입력 상태 갱신 및 커서 잠금 처리를 정의합니다.
 */

#include "Precompiled.hpp"
#include "InputSystem.hpp"

namespace TUK
{
	void InputSystem::Reset()
	{
		keyStates.fill(false);
		prevKeyStates.fill(false);

		buttonStates.fill(false);
		prevButtonStates.fill(false);

		mousePosition = { 0.0f, 0.0f };
		prevMousePosition = { 0.0f, 0.0f };

		isCursorLocked = false;
	}

	void InputSystem::Update()
	{
		prevKeyStates = keyStates;
		prevButtonStates = buttonStates;

		// Keyboard State
		BYTE keyboardState[256];
		if (GetKeyboardState(keyboardState))
		{
			for (int i{ 0 }; i < 256; ++i)
			{
				keyStates[i] = (keyboardState[i] & 0x80) != 0;
			}
		}

		// Mouse State
		buttonStates[std::to_underlying(ButtonCode::LEFT)] = (GetKeyState(VK_LBUTTON) & 0x8000) != 0;
		buttonStates[std::to_underlying(ButtonCode::RIGHT)] = (GetKeyState(VK_RBUTTON) & 0x8000) != 0;
		buttonStates[std::to_underlying(ButtonCode::MIDDLE)] = (GetKeyState(VK_MBUTTON) & 0x8000) != 0;

		// Mouse Position
		HWND hWnd{ GetActiveWindow() };
		if (hWnd != nullptr)
		{
			POINT pt;
			GetCursorPos(&pt);

			POINT clientPt = pt;
			ScreenToClient(hWnd, &clientPt);

			prevMousePosition = mousePosition;
			mousePosition.x = static_cast<float>(clientPt.x);
			mousePosition.y = static_cast<float>(clientPt.y);

			if (isCursorLocked)
			{
				RECT rect;
				GetClientRect(hWnd, &rect);
				int centerX{ (rect.right - rect.left) / 2 };
				int centerY{ (rect.bottom - rect.top) / 2 };

				POINT centerPt{ centerX, centerY };
				ClientToScreen(hWnd, &centerPt);
				SetCursorPos(centerPt.x, centerPt.y);

				// 다음 프레임의 이전 위치에 중심점을 사용
				mousePosition.x = static_cast<float>(centerX);
				mousePosition.y = static_cast<float>(centerY);
			}
		}
	}

	bool InputSystem::IsKeyPressed(KeyCode key) const
	{
		const std::uint8_t index{ std::to_underlying(key) };
		return keyStates[index] && !prevKeyStates[index];
	}

	bool InputSystem::IsKeyDown(KeyCode key) const
	{
		const std::uint8_t index{ std::to_underlying(key) };
		return keyStates[index];
	}

	bool InputSystem::IsKeyUp(KeyCode key) const
	{
		const std::uint8_t index{ std::to_underlying(key) };
		return !keyStates[index] && prevKeyStates[index];
	}

	bool InputSystem::IsButtonPressed(ButtonCode button) const
	{
		const std::uint8_t index{ std::to_underlying(button) };
		return buttonStates[index] && !prevButtonStates[index];
	}

	bool InputSystem::IsButtonDown(ButtonCode button) const
	{
		const std::uint8_t index{ std::to_underlying(button) };
		return buttonStates[index];
	}

	bool InputSystem::IsButtonUp(ButtonCode button) const
	{
		const std::uint8_t index{ std::to_underlying(button) };
		return !buttonStates[index] && prevButtonStates[index];
	}

	const Vector2D& InputSystem::GetMousePosition() const
	{
		return mousePosition;
	}

	Vector2D InputSystem::GetMouseDelta() const
	{
		return Vector2D{ mousePosition.x - prevMousePosition.x, mousePosition.y - prevMousePosition.y };
	}

	void InputSystem::SetCursorLock(bool isLocked)
	{
		if (isCursorLocked == isLocked)
		{
			return;
		}

		isCursorLocked = isLocked;

		if (isCursorLocked)
		{
			while (ShowCursor(FALSE) >= 0)
				;
		}
		else
		{
			while (ShowCursor(TRUE) < 0)
				;
		}
	}

	bool InputSystem::IsCursorLocked() const noexcept
	{
		return isCursorLocked;
	}
}
