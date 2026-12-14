/**
 * @file
 * @brief 방향광의 활성 등록과 회전 기반 조명 방향 계산 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "DirectionalLight.hpp"

#include "../Core/Common.hpp"

#include "../Math/Quaternion.hpp"

#include "../Objects/GameObject.hpp"
#include "../Objects/Scene.hpp"
#include "../Objects/Transform.hpp"

namespace TUK
{
	void DirectionalLight::OnEnable()
	{
		if (GameObject* owner = GetOwner())
		{
			if (Scene* scene = owner->GetScene())
			{
				scene->AddDirectionalLight(this);
			}
		}
	}

	void DirectionalLight::OnDisable()
	{
		if (GameObject* owner = GetOwner())
		{
			if (Scene* scene = owner->GetScene())
			{
				scene->RemoveDirectionalLight(this);
			}
		}
	}

	Vector3D<F32> DirectionalLight::GetDirection() const noexcept
	{
		if (useTransformRotation)
		{
			const GameObject* owner = GetOwner();
			if (owner)
			{
				const Transform* transform = owner->GetComponent<Transform>();
				if (transform)
				{
					const Quaternion<F32> rotation = transform->GetWorldRotation();
					const Vector3D<F32>   rotatedDirection = rotation * direction;
					if (!rotatedDirection.IsZero())
					{
						return rotatedDirection.GetNormalized();
					}
				}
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
										  .intensity = intensity,
										  .color = GetEffectiveColor(),
										  .ambientColor = GetEffectiveAmbientColor() };
	}
}
