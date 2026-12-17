/**
 * @file
 * @brief 방향광 컴포넌트를 내장하고 OnStart에서 직접광·주변광 속성을 적용하는 파생 액터 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "DirectionalLightActor.hpp"

using namespace TUK;

void DirectionalLightActor::OnStart([[maybe_unused]] SystemContext& context)
{
	SetTag("Light");

	DirectionalLight* light = GetLight();
	light->SetColor(color);
	light->SetIntensity(intensity);
	light->SetAmbientColor(ambientColor);
}

DirectionalLight* DirectionalLightActor::GetLight()
{
	if (DirectionalLight* existing = GetComponent<DirectionalLight>())
	{
		return existing;
	}

	return AddComponent<DirectionalLight>();
}

void DirectionalLightActor::SetColor(const ColorRGBA<F32>& value) noexcept
{
	color = value;
	if (DirectionalLight* existing = GetComponent<DirectionalLight>())
	{
		existing->SetColor(value);
	}
}

void DirectionalLightActor::SetIntensity(F32 value) noexcept
{
	intensity = value;
	if (DirectionalLight* existing = GetComponent<DirectionalLight>())
	{
		existing->SetIntensity(value);
	}
}

void DirectionalLightActor::SetAmbientColor(const ColorRGBA<F32>& value) noexcept
{
	ambientColor = value;
	if (DirectionalLight* existing = GetComponent<DirectionalLight>())
	{
		existing->SetAmbientColor(value);
	}
}
