/**
 * @file
 * @brief 엔진이 공통으로 사용하는 수치 계산 함수를 제공합니다.
 */

#pragma once

#include "../Core/Common.hpp"

namespace TUK
{
	namespace Mathf
	{
		constexpr F32 Epsilon = 0.0001f;

		constexpr F32 PI = 3.141592f;

		constexpr F32 Deg2Rad = PI / 180.0f;

		constexpr F32 Rad2Deg = 180.0f / PI;

		constexpr F32 HalfPI = PI / 2;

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
