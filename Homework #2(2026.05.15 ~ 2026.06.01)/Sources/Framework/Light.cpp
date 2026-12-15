/**
 * @file
 * @brief 조명 컴포넌트의 광원 속성 접근과 장면 등록 해제를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Light.hpp"

#include "GameObject.hpp"
#include "Scene.hpp"

namespace TUK
{
	float Light::GetIntensity() const
	{
		return intensity;
	}

	void Light::SetIntensity(float newIntensity)
	{
		intensity = newIntensity;
	}

	ColorRGBA Light::GetColor() const
	{
		return color;
	}

	void Light::SetColor(const ColorRGBA& newColor)
	{
		color = newColor;
	}

	void Light::OnEnable()
	{
		GetOwner()->GetScene()->AddLight(this);
	}

	void Light::OnDisable()
	{
		GetOwner()->GetScene()->RemoveLight(this);
	}
}
