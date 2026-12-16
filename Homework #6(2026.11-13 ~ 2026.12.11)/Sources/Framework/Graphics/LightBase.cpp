/**
 * @file
 * @brief 광원 컴포넌트의 공통 색상과 밝기 속성을 정의합니다.
 */

#include "Precompiled.hpp"
#include "LightBase.hpp"

#include <algorithm>

namespace TUK
{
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
