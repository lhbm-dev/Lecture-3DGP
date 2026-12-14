/**
 * @file
 * @brief 부동소수점 비교와 보간에 필요한 수학 상수와 함수를 선언합니다.
 */

#pragma once

#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>
#include <numeric>

#include <DirectXMath.h>

namespace TUK
{
	namespace Mathf
	{
		constexpr float Pi{ std::numbers::pi_v<float> };

		constexpr float Epsilon{ std::numeric_limits<float>::epsilon() };

		constexpr float Deg2Rad{ Pi / 180.0f };
		constexpr float Rad2Deg{ 180.0f / Pi };

		[[nodiscard]] constexpr float Clamp(float _value, float _min, float _max) noexcept
		{
			return std::max(_min, std::min(_max, _value));
		}

		[[nodiscard]] constexpr float Lerp(float _start, float _end, float _t) noexcept
		{
			return _start + _t * (_end - _start);
		}

		[[nodiscard]] constexpr float SmootherStep(float _edge0, float _edge1, float _x) noexcept
		{
			float t{ Clamp((_x - _edge0) / (_edge1 - _edge0), 0.0f, 1.0f) };
			return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
		}
	}
}
