/**
 * @file
 * @brief 적 전차 액터를 선언합니다.
 */

#pragma once

#include "CombatActor.hpp"

/**
 * @class EnemyTank
 * @brief 적 전차의 전투 컴포넌트와 초기 배치 설정을 제공합니다.
 */
class EnemyTank final : public CombatActor
{
public:
	using CombatActor::CombatActor;

protected:
	/**
	 * @brief 첫 갱신 전에 전투 컴포넌트를 구성하고 에셋을 연결합니다.
	 * @param[in,out] context 에셋 서브시스템에 접근할 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;
};
