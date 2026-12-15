/**
 * @file
 * @brief 조명 컴포넌트의 광원 속성과 상수 버퍼 구성 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Light.hpp"

#include "GameObject.hpp"
#include "Scene.hpp"
#include "Transform.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	Vector4D Light::GetLightDirection() const noexcept
	{
		const Transform* const transform{ GetOwner() != nullptr ? GetOwner()->GetComponent<Transform>() : nullptr };
		if (transform == nullptr)
		{
			return Vector4D(0.0f, -1.0f, 0.0f, 0.0f);
		}

		const Vector3D forward{ transform->GetWorldMatrix().GetForward().GetNormalized() };
		return Vector4D(-forward.x, -forward.y, -forward.z, 0.0f);
	}

	const ColorRGBA& Light::GetColor() const noexcept
	{
		return color;
	}

	void Light::SetColor(const ColorRGBA& newColor) noexcept
	{
		color = newColor;
	}

	void Light::OnEnable()
	{
		if (GetOwner() != nullptr && GetOwner()->GetScene() != nullptr)
		{
			GetOwner()->GetScene()->AddLight(this);
		}
	}

	void Light::OnDisable()
	{
		if (GetOwner() != nullptr && GetOwner()->GetScene() != nullptr)
		{
			GetOwner()->GetScene()->RemoveLight(this);
		}
	}
}
