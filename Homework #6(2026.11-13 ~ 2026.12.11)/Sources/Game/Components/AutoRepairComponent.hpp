/**
 * @file
 * @brief 체력 자동 수리 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"

/**
 * @class AutoRepairComponent
 * @brief 요청된 시간만큼 체력 수리를 진행하는 기능을 제공합니다.
 */
class AutoRepairComponent final : public TUK::ComponentBase
{
public:
	using TUK::ComponentBase::ComponentBase;

	/**
	 * @brief 수리 시간을 누적하고 회복할 체력을 적용합니다.
	 * @param[in] deltaTime 이번 갱신에서 수리할 시간(초)
	 * @return 적용 후에도 수리할 체력이 남아 있으면 참
	 */
	[[nodiscard]] bool Repair(TUK::F64 deltaTime);

private:
	/**
	 * @brief 정수 체력으로 아직 적용하지 않은 회복량.
	 */
	TUK::F64 pendingHealth = 0.0;
};
