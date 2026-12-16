/**
 * @file
 * @brief 점광원의 위치, 범위 및 렌더링 데이터 조회 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PointLight.hpp"

#include <cmath>

#include "../Objects/Transform.hpp"

namespace TUK
{
	PointLight::PointLight(Entity* entity) noexcept
		: LightBase(entity)
	{
	}

	LightType PointLight::GetLightType() const noexcept
	{
		return LightType::POINT;
	}

	LightConstants PointLight::GetLightConstants() const noexcept
	{
		return {
			.position = GetPosition(),
			.range = GetRange(),
			.intensity = GetIntensity(),
			.color = GetColor()
		};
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
