#pragma once

#include <algorithm>

#include "../Core/Common.hpp"

namespace TUK
{
	namespace Mathf
	{
		/**
		 * 앱실론
		 */
		constexpr F32 Epsilon = 0.0001f;

		/**
		 * 원주율
		 */
		constexpr F32 PI = 3.141592f;

		/**
		 * Degree -> Radian
		 */
		constexpr F32 Deg2Rad = PI / 180.0f;

		/**
		 * Radian -> Degree
		 */
		constexpr F32 Rad2Deg = 180.0f / PI;

		/**
		 * 원주율 / 2
		 */
		constexpr F32 HalfPI = PI / 2;

		/**
		 * 값을 범위 내로 고정
		 */
		[[nodiscard]] constexpr F32 Clamp(F32 value, F32 min, F32 max) noexcept
		{
			return std::max(min, std::min(max, value));
		}

		/**
		 * 선형 보간
		 */
		[[nodiscard]] constexpr F32 Lerp(F32 start, F32 end, F32 t) noexcept
		{
			return start + t * (end - start);
		}

		/**
		 * 부드러운 보간
		 */
		[[nodiscard]] constexpr F32 SmootherStep(F32 edge0, F32 edge1, F32 x) noexcept
		{
			F32 t = Clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
			return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
		}
	}
}
