/**
 * @file
 * @brief 게임 입력 조회와 Win32 커서 가두기·표시 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Input.hpp"

#include "Framework/Core.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 게임 입력 조회에 사용하는 입력 서브시스템.
	 */
	InputSubsystem* subsystem = nullptr;

	/**
	 * @brief 운영체제 커서 가두기가 현재 적용되어 있는지 여부.
	 */
	bool cursorClipped = false;

	/**
	 * @brief 커서 가두기 기능의 활성화 여부.
	 */
	bool cursorBlockEnabled = false;

	/**
	 * @brief 커서를 가둘 클라이언트 영역 경계 사각형.
	 */
	D3D12_RECT cursorBoundary{};

	/**
	 * @brief 균형 복원을 위해 기록한 커서 숨김 호출 횟수.
	 */
	I32 cursorHideCalls = 0;

	/**
	 * @brief 연결된 입력 서브시스템에서 현재 활성 입력 제공자를 조회합니다.
	 * @return 활성 입력 제공자 포인터
	 * @retval nullptr 입력 서브시스템이 없거나 활성 제공자가 없는 경우
	 */
	[[nodiscard]] const InputProvider* GetActiveProvider() noexcept
	{
		return subsystem ? subsystem->GetProvider() : nullptr;
	}
}

void Input::Initialize(InputSubsystem* newSubsystem) noexcept
{
	subsystem = newSubsystem;
}

void Input::Release() noexcept
{
	EnableCursorBlock(false);
	subsystem = nullptr;
}

void Input::EnableCursorBlock(bool enabled) noexcept
{
	cursorBlockEnabled = enabled;
	UpdateCursorClip();
}

void Input::SetCursorBoundary(const D3D12_RECT& boundary) noexcept
{
	cursorBoundary = boundary;
	if (cursorBlockEnabled)
	{
		UpdateCursorClip();
	}
}

void Input::UpdateCursorClip() noexcept
{
	const auto releaseCursorClip = [this]() noexcept
	{
		if (cursorClipped)
		{
			ClipCursor(nullptr);
			cursorClipped = false;
		}

		SetCursorVisible(true);
	};

	const DisplaySubsystem* displays = Engine::GetInstance().GetSubsystem<DisplaySubsystem>();
	const Display*          display = displays && displays->GetDisplayCount() > 0 ? displays->GetDisplay(0) : nullptr;
	const HWND              window = display ? display->GetHWND() : nullptr;

	const bool canClipWindow = cursorBlockEnabled && window && GetForegroundWindow() == window && !IsIconic(window);
	if (!canClipWindow)
	{
		releaseCursorClip();
		return;
	}

	const bool hasValidBoundary =
		cursorBoundary.right > cursorBoundary.left && cursorBoundary.bottom > cursorBoundary.top;
	if (!hasValidBoundary)
	{
		releaseCursorClip();
		return;
	}

	POINT topLeft{ cursorBoundary.left, cursorBoundary.top };
	POINT bottomRight{ cursorBoundary.right, cursorBoundary.bottom };
	if (!ClientToScreen(window, &topLeft) || !ClientToScreen(window, &bottomRight))
	{
		releaseCursorClip();
		return;
	}

	const RECT rect{ topLeft.x, topLeft.y, bottomRight.x, bottomRight.y };
	if (!ClipCursor(&rect))
	{
		releaseCursorClip();
		return;
	}

	cursorClipped = true;
	SetCursorVisible(false);
}

void Input::SetCursorVisible(bool visible) noexcept
{
	if (visible)
	{
		while (cursorHideCalls > 0)
		{
			ShowCursor(TRUE);
			--cursorHideCalls;
		}
	}
	else if (cursorHideCalls == 0)
	{
		I32 count = 0;
		do
		{
			count = ShowCursor(FALSE);
			++cursorHideCalls;
		} while (count >= 0);
	}
}

InputAction* Input::AddAction(std::string_view name)
{
	return subsystem ? subsystem->AddAction(name) : nullptr;
}

void Input::RemoveAction(std::string_view name) noexcept
{
	if (subsystem)
	{
		subsystem->RemoveAction(name);
	}
}

InputAction* Input::GetAction(std::string_view name) noexcept
{
	return subsystem ? subsystem->GetAction(name) : nullptr;
}

bool Input::IsKeyPressed(KeyCode keyCode) noexcept
{
	const InputProvider* provider = GetActiveProvider();
	return provider && provider->IsKeyPressed(keyCode);
}

bool Input::IsKeyHeld(KeyCode keyCode) noexcept
{
	const InputProvider* provider = GetActiveProvider();
	return provider && provider->IsKeyHeld(keyCode);
}

bool Input::IsKeyReleased(KeyCode keyCode) noexcept
{
	const InputProvider* provider = GetActiveProvider();
	return provider && provider->IsKeyReleased(keyCode);
}

bool Input::IsMouseButtonPressed(ButtonCode button) noexcept
{
	const InputProvider* provider = GetActiveProvider();
	return provider && provider->IsMouseButtonPressed(button);
}

bool Input::IsMouseButtonHeld(ButtonCode button) noexcept
{
	const InputProvider* provider = GetActiveProvider();
	return provider && provider->IsMouseButtonHeld(button);
}

bool Input::IsMouseButtonReleased(ButtonCode button) noexcept
{
	const InputProvider* provider = GetActiveProvider();
	return provider && provider->IsMouseButtonReleased(button);
}

F32 Input::GetHorizontal(KeyCode left, KeyCode right) noexcept
{
	if (!GetActiveProvider())
	{
		return 0.0f;
	}

	return static_cast<F32>(Input::IsKeyHeld(left)) - static_cast<F32>(Input::IsKeyHeld(right));
}

F32 Input::GetVertical(KeyCode up, KeyCode down) noexcept
{
	if (!GetActiveProvider())
	{
		return 0.0f;
	}

	return static_cast<F32>(Input::IsKeyHeld(up)) - static_cast<F32>(Input::IsKeyHeld(down));
}

Vector2D<I32> Input::GetMousePosition() noexcept
{
	const InputProvider* provider = GetActiveProvider();
	return provider ? provider->GetMousePosition() : Vector2D<I32>{};
}

Vector2D<I32> Input::GetMousePositionDelta() noexcept
{
	const InputProvider* provider = GetActiveProvider();
	return provider ? provider->GetMousePositionDelta() : Vector2D<I32>{};
}
