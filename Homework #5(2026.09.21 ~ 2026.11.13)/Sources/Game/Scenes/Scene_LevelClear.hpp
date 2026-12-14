/**
 * @file
 * @brief 레벨 승리 결과 화면과 메뉴 복귀 입력을 구성하는 장면을 선언합니다.
 */

#pragma once

#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"

/**
 * @class Scene_LevelClear
 * @brief 레벨 성공 결과를 표시하는 장면을 구성합니다.
 */
class Scene_LevelClear final : public TUK::Scene
{
public:
	using Scene::Scene;

protected:
	/**
	 * @brief 해당 장면에 들어갈 때 호출됩니다.
	 */
	void OnEnter() override;

	/**
	 * @brief 해당 장면을 벗어날 때 호출됩니다.
	 */
	void OnExit() override;

private:
	/**
	 * @brief 스테이지를 나갈 때 메뉴 복귀 입력 콜백을 해제하는 데 사용할 식별자.
	 */
	TUK::InputAction::ActionCallback::ListenerId returnListenerId = -1;
};
