/**
 * @file
 * @brief 플랫폼 입력 수집과 포커스·입력 액션·커서 상태 관리 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "InputSubsystem.hpp"

#include <utility>

#include "../Core/Assert.hpp"
#include "../Core/SystemContext.hpp"
#include "../Core/Types.hpp"

#include "Display.hpp"
#include "DisplaySubsystem.hpp"

namespace TUK
{
	using namespace GameInput::v3;

	SystemStatus InputSubsystem::OnStartup([[maybe_unused]] SystemContext& context)
	{
		if (FAILED(GameInputCreate(&gameInput)))
		{
			return SystemStatus::FAILURE;
		}

		gameInput->SetFocusPolicy(GameInputDefaultFocusPolicy);
		return SystemStatus::CONTINUE;
	}

	SystemStatus InputSubsystem::OnEarlyUpdate([[maybe_unused]] SystemContext& context)
	{
		if (!isInputEnabled || !activeDisplay)
		{
			return SystemStatus::CONTINUE;
		}

		if (GetForegroundWindow() != activeDisplay->GetHWND())
		{
			ResetInputState();
			return SystemStatus::CONTINUE;
		}

		provider.Update();
		PollKeyboard(provider);
		PollMouse(provider);
		const bool isSynchronizing = std::exchange(needsInputSync, false);
		if (isSynchronizing)
		{
			provider.SynchronizeHistory();
		}

		for (const auto& action : actions | std::views::values)
		{
			action->Evaluate(provider, !isSynchronizing);
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus InputSubsystem::OnFixedUpdate([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus InputSubsystem::OnUpdate([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus InputSubsystem::OnLateUpdate([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	void InputSubsystem::OnShutdown(SystemContext& context)
	{
		EnableCursorBlock(context, false);
		ResetInputState();
		actions.clear();
		gameInput.Reset();
		activeDisplay = nullptr;
	}

	void InputSubsystem::SetInputEnabled(bool value) noexcept
	{
		if (isInputEnabled == value)
		{
			return;
		}

		isInputEnabled = value;
		ResetInputState();
	}

	InputAction* InputSubsystem::AddAction(std::string_view name)
	{
		const std::string key(name);
		auto [it, inserted] = actions.try_emplace(key, nullptr);
		if (inserted)
		{
			it->second = std::make_unique<InputAction>(key);
		}

		return it->second.get();
	}

	void InputSubsystem::RemoveAction(std::string_view name) noexcept
	{
		const auto it = actions.find(std::string(name));
		if (it != actions.end())
		{
			it->second->Reset();
			actions.erase(it);
		}
	}

	InputAction* InputSubsystem::GetAction(std::string_view name) noexcept
	{
		const auto it = actions.find(std::string(name));
		return it != actions.end() ? it->second.get() : nullptr;
	}

	const InputAction* InputSubsystem::GetAction(std::string_view name) const noexcept
	{
		const auto it = actions.find(std::string(name));
		return it != actions.end() ? it->second.get() : nullptr;
	}

	void InputSubsystem::OnDisplayCreate(const DisplayCreateEvent& event)
	{
		ASSERT_FMT(event.display, "입력 서브시스템에 등록할 디스플레이가 nullptr입니다.");

		if (!activeDisplay || event.display->GetHWND() == GetFocus())
		{
			activeDisplay = event.display;
			hasMouseHistory = false;
		}
	}

	void InputSubsystem::OnDisplayClose(const DisplayCloseEvent& event)
	{
		if (activeDisplay == event.display)
		{
			ResetInputState();
			activeDisplay = nullptr;
		}
	}

	void InputSubsystem::OnDisplayFocus(const DisplayFocusEvent& event)
	{
		if (!event.display)
		{
			return;
		}

		ResetInputState();

		if (!event.isFocused)
		{
			if (activeDisplay == event.display)
			{
				activeDisplay = nullptr;
			}

			return;
		}

		activeDisplay = event.display;
	}

	void InputSubsystem::OnInputActivation(const InputActivationEvent& event)
	{
		if (!event.isActive)
		{
			ResetInputState();
		}
	}

	void InputSubsystem::PollKeyboard(InputProvider& targetProvider) noexcept
	{
		std::array<BYTE, 256> keyStates{};
		if (!GetKeyboardState(keyStates.data()))
		{
			return;
		}

		constexpr BYTE KEY_DOWN_MASK = 0x80u;
		for (USize index = VK_BACK; index < keyStates.size(); ++index)
		{
			if ((keyStates[index] & KEY_DOWN_MASK) != 0)
			{
				targetProvider.SetKey(static_cast<KeyCode>(index), true);
			}
		}
	}

	void InputSubsystem::PollMouse(InputProvider& targetProvider) noexcept
	{
		POINT cursorPos{};
		if (GetCursorPos(&cursorPos) && ScreenToClient(activeDisplay->GetHWND(), &cursorPos))
		{
			targetProvider.SetMousePosition({ cursorPos.x, cursorPos.y });
		}

		Microsoft::WRL::ComPtr<IGameInputReading> reading;
		if (FAILED(gameInput->GetCurrentReading(GameInputKindMouse, nullptr, &reading)))
		{
			hasMouseHistory = false;
			return;
		}

		GameInputMouseState mouseState{};
		if (!reading->GetMouseState(&mouseState))
		{
			hasMouseHistory = false;
			return;
		}

		targetProvider.SetMouseButtons(static_cast<U32>(mouseState.buttons));

		const Vector2D<I32> CURRENT_POS{ static_cast<I32>(mouseState.positionX),
										 static_cast<I32>(mouseState.positionY) };
		const Vector2D<I32> CURRENT_WHEEL{ static_cast<I32>(mouseState.wheelX), static_cast<I32>(mouseState.wheelY) };

		if (hasMouseHistory)
		{
			const Vector2D<I32> POS_DELTA = CURRENT_POS - lastMousePosition;
			const Vector2D<I32> WHEEL_OFFSET = CURRENT_WHEEL - lastMouseWheel;

			targetProvider.AddMousePositionDelta(POS_DELTA);
			targetProvider.AddMouseWheelDelta(WHEEL_OFFSET);
		}

		lastMousePosition = CURRENT_POS;
		lastMouseWheel = CURRENT_WHEEL;
		hasMouseHistory = true;
	}

	void InputSubsystem::ResetInputState() noexcept
	{
		for (const auto& action : actions | std::views::values)
		{
			action->Reset();
		}

		provider.Reset();
		needsInputSync = true;
		hasMouseHistory = false;
	}

	void InputSubsystem::EnableCursorBlock(SystemContext& context, bool enabled) noexcept
	{
		cursorBlockEnabled = enabled;
		UpdateCursorClip(context);
	}

	void InputSubsystem::SetCursorBoundary(SystemContext& context, const D3D12_RECT& boundary) noexcept
	{
		cursorBoundary = boundary;
		if (cursorBlockEnabled)
		{
			UpdateCursorClip(context);
		}
	}

	void InputSubsystem::UpdateCursorClip(SystemContext& context) noexcept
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

		const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
		const Display* display = displays && displays->GetDisplayCount() > 0 ? displays->GetDisplay(0) : nullptr;
		const HWND     window = display ? display->GetHWND() : nullptr;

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

	void InputSubsystem::SetCursorVisible(bool visible) noexcept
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

	bool InputSubsystem::IsKeyPressed(KeyCode keyCode) const noexcept
	{
		const InputProvider* inputProvider = GetProvider();
		return inputProvider && inputProvider->IsKeyPressed(keyCode);
	}

	bool InputSubsystem::IsKeyHeld(KeyCode keyCode) const noexcept
	{
		const InputProvider* inputProvider = GetProvider();
		return inputProvider && inputProvider->IsKeyHeld(keyCode);
	}

	bool InputSubsystem::IsMouseButtonPressed(ButtonCode button) const noexcept
	{
		const InputProvider* inputProvider = GetProvider();
		return inputProvider && inputProvider->IsMouseButtonPressed(button);
	}

	Vector2D<I32> InputSubsystem::GetMousePositionDelta() const noexcept
	{
		const InputProvider* inputProvider = GetProvider();
		return inputProvider ? inputProvider->GetMousePositionDelta() : Vector2D<I32>{};
	}
}
