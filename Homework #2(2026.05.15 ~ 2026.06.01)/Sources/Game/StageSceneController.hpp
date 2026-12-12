#pragma once

#include "Framework/Framework.hpp"

/**
 * @class StageSceneController
 * @brief 스테이지 진행과 장면 전환 조건을 처리합니다.
 */
class StageSceneController final : public TUK::Component
{
public:
	StageSceneController() = default;
	~StageSceneController() override = default;

protected:
	/**
	 * @brief 해당 컴포넌트의 첫 일반 갱신 직전에 호출됩니다.
	 */
	void OnStart() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 * @param deltaTime 이전 갱신 이후 경과 시간
	 */
	void OnUpdate(float deltaTime) override;

private:
	/**
	 * @brief 개수 생존 적을 처리합니다.
	 * @return 해당 스테이지에 남아 있는 적의 수
	 */
	[[nodiscard]] int CountAliveEnemies() const;

	/**
	 * @brief 초기 적 개수.
	 */
	int initialEnemyCount{ 0 };

	/**
	 * @brief `clearTriggered` 여부.
	 */
	bool clearTriggered{ false };
};
