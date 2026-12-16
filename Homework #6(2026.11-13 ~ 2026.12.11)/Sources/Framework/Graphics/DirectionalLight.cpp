/**
 * @file
 * @brief 방향광과 주변광의 속성 및 렌더링 데이터 조회 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "DirectionalLight.hpp"

#include "../Core/Types.hpp"

#include "../Math/Quaternion.hpp"

#include "../Objects/Transform.hpp"

namespace TUK
{
	LightType DirectionalLight::GetLightType() const noexcept
	{
		return LightType::DIRECTIONAL;
	}

	LightConstants DirectionalLight::GetLightConstants() const noexcept
	{
		return {
			.direction = GetDirection(),
			.intensity = GetIntensity(),
			.color = GetColor(),
			.ambientColor = GetAmbientColor()
		};
	}

	Vector3D<F32> DirectionalLight::GetDirection() const noexcept
	{
		if (useTransformRotation)
		{
			const Quaternion<F32> rotation = GetTransform()->GetWorldRotation();
			const Vector3D<F32>   rotatedDirection = rotation * direction;
			if (!rotatedDirection.IsZero())
			{
				return rotatedDirection.GetNormalized();
			}
		}

		if (!direction.IsZero())
		{
			return direction.GetNormalized();
		}

		return Vector3D<F32>::GetDown();
	}
}
