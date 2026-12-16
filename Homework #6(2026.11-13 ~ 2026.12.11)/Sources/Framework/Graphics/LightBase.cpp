/**
 * @file
 * @brief 광원의 월드 등록과 공통 조명 속성 관리 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "LightBase.hpp"

#include <algorithm>

#include "../Actors/WorldBase.hpp"

namespace TUK
{
	void LightBase::OnEnable([[maybe_unused]] SystemContext& context)
	{
		GetWorld()->AddLight(this);
	}

	void LightBase::OnDisable([[maybe_unused]] SystemContext& context)
	{
		GetWorld()->RemoveLight(this);
	}

	const ColorRGBA<F32>& LightBase::GetColor() const noexcept
	{
		return color;
	}

	void LightBase::SetColor(const ColorRGBA<F32>& value) noexcept
	{
		color = value;
	}

	ColorRGB<F32> LightBase::GetColorRGB() const noexcept
	{
		return color.ToColorRGB();
	}

	void LightBase::SetColor(const ColorRGB<F32>& value) noexcept
	{
		color = value.ToColorRGBA(1.0f);
	}

	F32 LightBase::GetIntensity() const noexcept
	{
		return intensity;
	}

	void LightBase::SetIntensity(F32 value) noexcept
	{
		intensity = std::max(0.0f, value);
	}

	ColorRGBA<F32> LightBase::GetEffectiveColor() const noexcept
	{
		return color * intensity;
	}
}
