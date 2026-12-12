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
