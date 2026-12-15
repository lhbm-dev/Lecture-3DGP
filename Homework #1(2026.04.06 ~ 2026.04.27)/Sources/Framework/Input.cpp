/**
 * @file
 * @brief 키보드·마우스 입력 상태 저장과 프레임별 전이 처리를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Input.hpp"

namespace TUK
{
	void Input::Update()
	{
		for (int index = 0; index < MAX_KEYS; ++index)
		{
			if (keyStates[index] == InputState::PRESSED)
			{
				keyStates[index] = InputState::HELD;
			}

			if (keyStates[index] == InputState::RELEASED)
			{
				keyStates[index] = InputState::IDLE;
			}
		}

		for (int index = 0; index < MAX_MOUSE_BUTTONS; ++index)
		{
			if (buttonStates[index] == InputState::PRESSED)
			{
				buttonStates[index] = InputState::HELD;
			}

			if (buttonStates[index] == InputState::RELEASED)
			{
				buttonStates[index] = InputState::IDLE;
			}
		}
	}

	void Input::SetKeyState(int key, InputState state)
	{
		keyStates.at(key) = state;
	}

	void Input::SetMouseButtonState(int button, InputState state)
	{
		buttonStates.at(button) = state;
	}

	void Input::SetMousePosition(const Vector2D& position)
	{
		currentMousePosition = position;
	}

	bool Input::IsKeyPressed(int key)
	{
		return keyStates.at(key) == InputState::PRESSED;
	}

	bool Input::IsKeyHeld(int key)
	{
		return keyStates.at(key) == InputState::HELD;
	}

	bool Input::IsKeyReleased(int key)
	{
		return keyStates.at(key) == InputState::RELEASED;
	}

	bool Input::IsMouseButtonPressed(int button)
	{
		return buttonStates.at(button) == InputState::PRESSED;
	}

	bool Input::IsMouseButtonHeld(int button)
	{
		return buttonStates.at(button) == InputState::HELD;
	}

	bool Input::IsMouseButtonReleased(int button)
	{
		return buttonStates.at(button) == InputState::RELEASED;
	}

	Vector2D Input::GetMousePosition()
	{
		return currentMousePosition;
	}

	Vector2D Input::GetMousePositionDelta()
	{
		return currentMousePosition - lastMousePosition;
	}

	std::array<Input::InputState, Input::MAX_KEYS>          Input::keyStates{};
	std::array<Input::InputState, Input::MAX_MOUSE_BUTTONS> Input::buttonStates{};

	Vector2D Input::lastMousePosition{};
	Vector2D Input::currentMousePosition{};
}
