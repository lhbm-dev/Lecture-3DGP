/**
 * @file
 * @brief 스칼라 수학 연산에 공통으로 사용하는 함수와 상수를 제공합니다.
 */

#pragma once

#include "../Core/Types.hpp"

namespace TUK
{
	namespace Mathf
	{
		constexpr F32 EPSILON = 0.0001f;

		constexpr F32 PI = 3.141592f;

		constexpr F32 DEG2RAD = PI / 180.0f;

		constexpr F32 RAD2DEG = 180.0f / PI;

		constexpr F32 HALF_PI = PI / 2.0f;

		[[nodiscard]] constexpr F32 Clamp(F32 value, F32 min, F32 max) noexcept
		{
			return std::max(min, std::min(max, value));
		}

		[[nodiscard]] constexpr F32 Lerp(F32 start, F32 end, F32 t) noexcept
		{
			return start + t * (end - start);
		}

		[[nodiscard]] constexpr F32 SmootherStep(F32 edge0, F32 edge1, F32 x) noexcept
		{
			F32 t = Clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
			return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
		}
	}
}
