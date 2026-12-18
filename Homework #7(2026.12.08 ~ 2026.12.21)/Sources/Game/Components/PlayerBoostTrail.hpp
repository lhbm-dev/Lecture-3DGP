/**
 * @file
 * @brief 플레이어의 부스트 이동과 리본 트레일을 연결하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"

namespace TUK
{
	class TrailRenderer;
}

/**
 * @class PlayerBoostTrail
 * @brief 플레이어가 부스트로 이동한 경로에 공통 리본 효과를 표시합니다.
 */
class PlayerBoostTrail final : public TUK::ComponentBase
{
public:
	using ComponentBase::ComponentBase;

	/**
	 * @brief 해당 컴포넌트의 첫 갱신 직전에 호출됩니다.
	 */
	void OnStart(TUK::SystemContext&) override;

	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 */
	void OnLateUpdate(TUK::SystemContext&) override;

	/**
	 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
	 */
	void OnDisable(TUK::SystemContext&) override;

	/**
	 * @brief 이번 프레임에 부스트 이동이 발생했음을 기록합니다.
	 */
	void NotifyBoostMovement() noexcept;

private:
	/**
	 * @brief 소유 액터의 하위 액터에 붙인 트레일 컴포넌트.
	 */
	TUK::TrailRenderer* trail = nullptr;

	/**
	 * @brief 해당 프레임에 부스트로 이동했는지 여부.
	 */
	bool movedWithBoost = false;
};
