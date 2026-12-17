/**
 * @file
 * @brief 정적 건물·성벽 충돌체와의 겹침을 검사하고 기체 위치를 바깥으로 보정하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Math.hpp"
#include "Framework/Physics.hpp"

/**
 * @class BuildingCollisionResolver
 * @brief 정적 건물 충돌체와의 원통형 겹침을 판정하고 소유 액터의 이동 위치를 보정하는 컴포넌트입니다.
 */
class BuildingCollisionResolver final : public TUK::ComponentBase
{
public:
	/**
	 * @brief 정적 지형 콜라이더에 할당하는 물리 레이어 번호.
	 */
	static constexpr TUK::U8 TERRAIN_LAYER = 1;

	/**
	 * @brief 정적 건물·성벽 콜라이더에 할당하는 물리 레이어 번호.
	 */
	static constexpr TUK::U8 BUILDING_LAYER = 2;

	using TUK::ComponentBase::ComponentBase;

	/**
	 * @brief 건물 충돌체와 겹치는 이동 위치를 건물 바깥으로 밀어냅니다.
	 * @param[in] physics 충돌체를 조회할 물리 서브시스템
	 * @param[in,out] position 검사하고 보정할 기체의 월드 위치
	 * @param[in] radius 기체의 수평 충돌 반경
	 * @param[in] bottomOffset 기체 기준점에서 바닥까지의 수직 오프셋
	 * @param[in] topOffset 기체 기준점에서 상단까지의 수직 오프셋
	 * @return 건물 충돌이 발생해 위치를 보정했는지 여부
	 */
	[[nodiscard]] bool Resolve(
		const TUK::PhysicsSubsystem& physics,
		TUK::Vector3D<TUK::F32>&     position,
		TUK::F32                     radius,
		TUK::F32                     bottomOffset,
		TUK::F32                     topOffset) const;
};
