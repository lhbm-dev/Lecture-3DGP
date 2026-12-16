/**
 * @file
 * @brief 게임 클리어 화면과 타이틀 복귀 입력 구성 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Platform.hpp"

/**
 * @class World_LevelClear
 * @brief 게임 클리어 화면과 타이틀 복귀 입력 구성 기능을 제공합니다.
 */
class World_LevelClear final : public TUK::WorldBase
{
protected:
	/**
	 * @brief 해당 월드에 들어갈 때 호출됩니다.
	 */
	void OnEnter(TUK::SystemContext&) override;

	/**
	 * @brief 해당 월드를 벗어날 때 호출됩니다.
	 */
	void OnExit(TUK::SystemContext&) override;

private:
	/**
	 * @brief 스테이지를 나갈 때 메뉴 복귀 입력 콜백을 해제하는 데 사용할 식별자.
	 */
	TUK::InputAction::ActionCallback::ListenerId returnListenerId = -1;
};
