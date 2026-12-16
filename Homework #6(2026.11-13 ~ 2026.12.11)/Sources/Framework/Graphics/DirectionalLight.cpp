/**
 * @file
 * @brief 방향광과 주변광 속성 접근 및 월드 등록 동작을 정의합니다.
 */

#include "Precompiled.hpp"
#include "DirectionalLight.hpp"

#include "../Core/Types.hpp"

#include "../Math/Quaternion.hpp"

#include "../Objects/Entity.hpp"
#include "../Objects/Transform.hpp"
#include "../Objects/World.hpp"

namespace TUK
{
	void DirectionalLight::OnEnable([[maybe_unused]] SystemContext& context)
	{
		GetWorld()->AddDirectionalLight(this);
	}

	void DirectionalLight::OnDisable([[maybe_unused]] SystemContext& context)
	{
		GetWorld()->RemoveDirectionalLight(this);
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

	DirectionalLightConstants DirectionalLight::GetConstants() const noexcept
	{
		return DirectionalLightConstants{ .direction = GetDirection(),
										  .intensity = GetIntensity(),
										  .color = GetEffectiveColor(),
										  .ambientColor = GetEffectiveAmbientColor() };
	}
}
