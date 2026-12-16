/**
 * @file
 * @brief 점광원의 월드 등록과 위치 및 범위 조회 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PointLight.hpp"

#include <cmath>

#include "../Objects/Transform.hpp"
#include "../Objects/World.hpp"

namespace TUK
{
	PointLight::PointLight(Entity* entity) noexcept
		: LightBase(entity)
	{
	}

	void PointLight::OnEnable([[maybe_unused]] SystemContext& context)
	{
		GetWorld()->AddPointLight(this);
	}

	void PointLight::OnDisable([[maybe_unused]] SystemContext& context)
	{
		GetWorld()->RemovePointLight(this);
	}

	Vector3D<F32> PointLight::GetPosition() const noexcept
	{
		return GetTransform()->GetWorldPosition();
	}

	F32 PointLight::GetRange() const noexcept
	{
		return range;
	}

	void PointLight::SetRange(F32 value) noexcept
	{
		range = std::isfinite(value) && value > 0.0f ? value : 0.0f;
	}
}
