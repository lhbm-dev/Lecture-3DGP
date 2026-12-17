/**
 * @file
 * @brief 적 전차 액터의 전투 컴포넌트 구성을 선언합니다.
 */

#pragma once

#include "TankCharacter.hpp"

/**
 * @class EnemyTank
 * @brief 적 전차의 컴포넌트와 애니메이터, 부품 LOD를 초기화합니다.
 */
class EnemyTank final : public TankCharacter
{
public:
	using TankCharacter::TankCharacter;

	/**
	 * @brief 첫 갱신 직전에 적 전차 컴포넌트와 애니메이터, 부품 LOD를 초기화합니다.
	 * @param[in,out] context 에셋과 시스템에 접근할 실행 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

};
