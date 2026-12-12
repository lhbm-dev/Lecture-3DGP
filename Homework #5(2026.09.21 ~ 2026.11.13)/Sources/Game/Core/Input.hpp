/**
 * @file
 * @brief 게임 입력 액션 등록과 커서 제어 인터페이스를 연결합니다.
 */

#pragma once

#include "Framework/Platform.hpp"

namespace Input
{
	void Initialize(TUK::InputSubsystem* newSubsystem) noexcept;
	void Release() noexcept;
	void EnableCursorBlock(bool enabled) noexcept;
	void SetCursorBoundary(const D3D12_RECT& boundary) noexcept;
	void UpdateCursorClip() noexcept;
	void SetCursorVisible(bool visible) noexcept;

	[[nodiscard]] TUK::InputAction* AddAction(std::string_view name);
	void RemoveAction(std::string_view name) noexcept;

	[[nodiscard]] TUK::InputAction* GetAction(std::string_view name) noexcept;

	[[nodiscard]] bool IsKeyPressed(TUK::KeyCode keyCode) noexcept;
	[[nodiscard]] bool IsKeyHeld(TUK::KeyCode keyCode) noexcept;
	[[nodiscard]] bool IsKeyReleased(TUK::KeyCode keyCode) noexcept;

	[[nodiscard]] bool IsMouseButtonPressed(TUK::ButtonCode button) noexcept;
	[[nodiscard]] bool IsMouseButtonHeld(TUK::ButtonCode button) noexcept;
	[[nodiscard]] bool IsMouseButtonReleased(TUK::ButtonCode button) noexcept;

	[[nodiscard]] TUK::F32 GetHorizontal(TUK::KeyCode left, TUK::KeyCode right) noexcept;
	[[nodiscard]] TUK::F32 GetVertical(TUK::KeyCode up, TUK::KeyCode down) noexcept;

	[[nodiscard]] TUK::Vector2D<TUK::I32> GetMousePosition() noexcept;
	[[nodiscard]] TUK::Vector2D<TUK::I32> GetMousePositionDelta() noexcept;
}
