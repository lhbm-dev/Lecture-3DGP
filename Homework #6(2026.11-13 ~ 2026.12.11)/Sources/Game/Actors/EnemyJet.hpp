/**
 * @file
 * @brief 적 제트기 액터를 선언합니다.
 */

#pragma once

#include "CombatActor.hpp"

namespace TUK
{
	class AnimatorController;
}

/**
 * @class EnemyJet
 * @brief 적 제트기의 전투 컴포넌트와 초기 배치 설정을 제공합니다.
 */
class EnemyJet final : public CombatActor
{
public:
	using CombatActor::CombatActor;

	/**
	 * @brief 시작할 때 애니메이터에 연결할 상태 머신 컨트롤러를 지정합니다.
	 * @param[in] value 로터 상태 머신 컨트롤러 포인터
	 */
	void SetAnimatorController(const TUK::AnimatorController* value) noexcept;

protected:
	/**
	 * @brief 첫 갱신 전에 전투 컴포넌트를 구성하고 에셋을 연결합니다.
	 * @param[in,out] context 에셋 서브시스템에 접근할 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

private:
	/**
	 * @brief 시작할 때 애니메이터에 연결할 상태 머신 컨트롤러.
	 */
	const TUK::AnimatorController* animatorController = nullptr;
};
