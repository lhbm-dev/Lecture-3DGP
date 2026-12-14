/**
 * @file
 * @brief 게임 입력 액션 등록과 커서 제어 함수를 선언합니다.
 */

#pragma once

#include "Framework/Platform.hpp"

namespace Input
{
	/**
	 * @brief 게임 코드에서 사용할 입력 서브시스템을 연결합니다.
	 * @param[in,out] newSubsystem 연결할 입력 서브시스템 포인터
	 */
	void Initialize(TUK::InputSubsystem* newSubsystem) noexcept;

	/**
	 * @brief 커서 제한을 해제하고 입력 서브시스템 참조를 비웁니다.
	 */
	void Release() noexcept;

	/**
	 * @brief 마우스 커서를 지정된 경계 안으로 제한할지 설정합니다.
	 * @param[in] enabled 커서 가두기 기능을 활성화하려면 참
	 */
	void EnableCursorBlock(bool enabled) noexcept;

	/**
	 * @brief 커서를 가둘 클라이언트 영역 경계 사각형을 설정합니다.
	 * @param[in] boundary 클라이언트 좌표 기준의 커서 제한 사각형
	 */
	void SetCursorBoundary(const D3D12_RECT& boundary) noexcept;

	/**
	 * @brief 창 활성 상태와 커서 제한 설정에 맞춰 실제 운영체제 커서 가두기와 표시 상태를 갱신합니다.
	 */
	void UpdateCursorClip() noexcept;

	/**
	 * @brief 마우스 커서의 화면 표시 여부를 설정합니다.
	 * @param[in] visible 커서를 화면에 표시하려면 참
	 */
	void SetCursorVisible(bool visible) noexcept;

	/**
	 * @brief 지정한 이름의 입력 액션을 등록하거나 기존 액션을 반환합니다.
	 * @param[in] name 등록하거나 조회할 입력 액션 이름
	 * @return 입력 액션 포인터
	 * @retval nullptr 입력 서브시스템이 연결되지 않은 경우
	 */
	[[nodiscard]] TUK::InputAction* AddAction(std::string_view name);

	/**
	 * @brief 지정한 이름의 입력 액션을 제거합니다.
	 * @param[in] name 제거할 입력 액션 이름
	 */
	void RemoveAction(std::string_view name) noexcept;

	/**
	 * @brief 지정한 이름으로 등록된 입력 액션을 조회합니다.
	 * @param[in] name 조회할 입력 액션 이름
	 * @return 입력 액션 포인터
	 * @retval nullptr 서브시스템이 없거나 일치하는 액션이 없는 경우
	 */
	[[nodiscard]] TUK::InputAction* GetAction(std::string_view name) noexcept;

	/**
	 * @brief 지정한 키가 이번 프레임에 눌렸는지 확인합니다.
	 * @param[in] keyCode 확인할 키보드 키 코드
	 * @return 이번 프레임에 새로 눌렸는지 여부
	 */
	[[nodiscard]] bool IsKeyPressed(TUK::KeyCode keyCode) noexcept;

	/**
	 * @brief 지정한 키가 현재 눌린 상태로 유지되고 있는지 확인합니다.
	 * @param[in] keyCode 확인할 키보드 키 코드
	 * @return 현재 눌린 상태인지 여부
	 */
	[[nodiscard]] bool IsKeyHeld(TUK::KeyCode keyCode) noexcept;

	/**
	 * @brief 지정한 키가 이번 프레임에 떼어졌는지 확인합니다.
	 * @param[in] keyCode 확인할 키보드 키 코드
	 * @return 이번 프레임에 떼어졌는지 여부
	 */
	[[nodiscard]] bool IsKeyReleased(TUK::KeyCode keyCode) noexcept;

	/**
	 * @brief 지정한 마우스 버튼이 이번 프레임에 눌렸는지 확인합니다.
	 * @param[in] button 확인할 마우스 버튼 코드
	 * @return 이번 프레임에 새로 눌렸는지 여부
	 */
	[[nodiscard]] bool IsMouseButtonPressed(TUK::ButtonCode button) noexcept;

	/**
	 * @brief 지정한 마우스 버튼이 현재 눌린 상태로 유지되고 있는지 확인합니다.
	 * @param[in] button 확인할 마우스 버튼 코드
	 * @return 현재 눌린 상태인지 여부
	 */
	[[nodiscard]] bool IsMouseButtonHeld(TUK::ButtonCode button) noexcept;

	/**
	 * @brief 지정한 마우스 버튼이 이번 프레임에 떼어졌는지 확인합니다.
	 * @param[in] button 확인할 마우스 버튼 코드
	 * @return 이번 프레임에 떼어졌는지 여부
	 */
	[[nodiscard]] bool IsMouseButtonReleased(TUK::ButtonCode button) noexcept;

	/**
	 * @brief 왼쪽·오른쪽 두 키의 누름 상태로 -1에서 1 사이의 수평 입력 축 값을 계산합니다.
	 * @param[in] left 양의 방향에 대응할 첫 번째 키 코드
	 * @param[in] right 음의 방향에 대응할 두 번째 키 코드
	 * @return 두 키의 유지 상태에 따른 수평 축 값
	 */
	[[nodiscard]] TUK::F32 GetHorizontal(TUK::KeyCode left, TUK::KeyCode right) noexcept;

	/**
	 * @brief 위·아래 두 키의 누름 상태로 -1에서 1 사이의 수직 입력 축 값을 계산합니다.
	 * @param[in] up 양의 방향에 대응할 첫 번째 키 코드
	 * @param[in] down 음의 방향에 대응할 두 번째 키 코드
	 * @return 두 키의 유지 상태에 따른 수직 축 값
	 */
	[[nodiscard]] TUK::F32 GetVertical(TUK::KeyCode up, TUK::KeyCode down) noexcept;

	/**
	 * @brief 현재 마우스 커서의 클라이언트 좌표를 반환합니다.
	 * @return 클라이언트 영역 기준 마우스 좌표
	 */
	[[nodiscard]] TUK::Vector2D<TUK::I32> GetMousePosition() noexcept;

	/**
	 * @brief 직전 프레임 대비 마우스 커서의 이동량을 반환합니다.
	 * @return 프레임 간 마우스 커서 변위
	 */
	[[nodiscard]] TUK::Vector2D<TUK::I32> GetMousePositionDelta() noexcept;
}
