/**
 * @file
 * @brief 전차 스테이지의 객체 배치와 승패 판정을 수행하는 장면을 선언합니다.
 */

#pragma once

#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"
#include "Framework/UI.hpp"

/**
 * @class Scene_LevelTank
 * @brief 전차 조작 레벨의 장면을 구성합니다.
 */
class Scene_LevelTank : public TUK::Scene
{
public:
	using Scene::Scene;

	/**
	 * @brief 해당 스테이지에 남아 있는 적의 수를 반환합니다.
	 * @return 해당 스테이지에 남아 있는 적의 수
	 */
	[[nodiscard]] TUK::USize GetEnemyCount() const noexcept;

protected:
	/**
	 * @brief 해당 장면에 들어갈 때 호출됩니다.
	 */
	void OnEnter() override;

	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 */
	void OnLateUpdate() override;

	/**
	 * @brief 해당 장면을 벗어날 때 호출됩니다.
	 */
	void OnExit() override;

private:
	/**
	 * @brief 해당 스테이지에 남아 있는 적의 수.
	 */
	TUK::USize enemyCount = 0;

	/**
	 * @brief 해당 스테이지 시작 시 배치할 적의 총수.
	 */
	TUK::USize totalEnemyCount = 10;

	/**
	 * @brief 해당 스테이지에서 플레이어가 가질 수 있는 최대 체력.
	 */
	TUK::I32 maxPlayerHealth = 10;

	/**
	 * @brief 해당 스테이지의 게임 종료 처리 여부.
	 */
	bool isGameOver = false;

	/**
	 * @brief 플레이어의 현재 체력과 최대 체력을 표시하는 텍스트 뷰.
	 */
	TUK::TextView* hpTextView = nullptr;

	/**
	 * @brief 해당 스테이지에 남은 적의 수를 표시하는 텍스트 뷰.
	 */
	TUK::TextView* leftTextView = nullptr;

	/**
	 * @brief 스테이지를 나갈 때 메뉴 복귀 입력 콜백을 해제하는 데 사용할 식별자.
	 */
	TUK::InputAction::ActionCallback::ListenerId cancelListenerId = -1;
};

inline TUK::USize Scene_LevelTank::GetEnemyCount() const noexcept
{
	return enemyCount;
}
