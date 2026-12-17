/**
 * @file
 * @brief 적 제트기 액터의 전투 컴포넌트 구성을 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"

/**
 * @class EnemyJet
 * @brief 적 비행 기체의 컴포넌트와 로터 애니메이터를 초기화합니다.
 */
class EnemyJet final : public TUK::Character
{
public:
	using TUK::Character::Character;

	/**
	 * @brief 첫 갱신 직전에 적 기체 컴포넌트와 로터 애니메이터를 초기화합니다.
	 * @param[in,out] context 에셋과 시스템에 접근할 실행 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

private:
	/**
	 * @brief 적 헬기의 로터 회전 상태 머신을 구성합니다.
	 * @param[in,out] assets 애니메이션 클립을 불러올 에셋 서브시스템
	 */
	void BuildAnimatorController(TUK::AssetSubsystem* assets);

	/**
	 * @brief 적 헬기의 로터 회전 상태 머신 컨트롤러.
	 */
	TUK::AnimatorController animatorController;
};
