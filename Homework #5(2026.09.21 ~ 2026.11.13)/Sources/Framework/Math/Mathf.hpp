/**
 * @file
 * @brief 엔진이 공통으로 사용하는 수치 계산 함수와 상수를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

namespace TUK
{
	namespace Mathf
	{
		/**
		 * @brief 부동소수점 비교에 사용하는 기본 허용 오차.
		 */
		constexpr F32 Epsilon = 0.0001f;

		/**
		 * @brief 원주율 상수.
		 */
		constexpr F32 PI = 3.141592f;

		/**
		 * @brief 도(degree)를 라디안으로 변환하는 계수.
		 */
		constexpr F32 Deg2Rad = PI / 180.0f;

		/**
		 * @brief 라디안을 도(degree)로 변환하는 계수.
		 */
		constexpr F32 Rad2Deg = 180.0f / PI;

		/**
		 * @brief 원주율의 절반에 해당하는 상수.
		 */
		constexpr F32 HalfPI = PI / 2;

		/**
		 * @brief 입력 값을 지정한 최솟값과 최댓값 사이로 제한합니다.
		 * @param[in] value 제한할 입력 값
		 * @param[in] min 허용 범위의 하한
		 * @param[in] max 허용 범위의 상한
		 * @return `[min, max]` 범위로 제한된 값
		 */
		[[nodiscard]] constexpr F32 Clamp(F32 value, F32 min, F32 max) noexcept
		{
			return std::max(min, std::min(max, value));
		}

		/**
		 * @brief 시작 값과 끝 값 사이를 보간 계수에 따라 선형 보간합니다.
		 * @param[in] start 보간 시작 값
		 * @param[in] end 보간 끝 값
		 * @param[in] t 제한되지 않은 선형 보간 계수
		 * @return 선형 보간된 결과 값
		 */
		[[nodiscard]] constexpr F32 Lerp(F32 start, F32 end, F32 t) noexcept
		{
			return start + t * (end - start);
		}

		/**
		 * @brief 두 경계 값 사이를 5차 에르미트 곡선으로 매끄럽게 보간합니다.
		 * @param[in] edge0 하한 경계 값
		 * @param[in] edge1 상한 경계 값
		 * @param[in] x 보간 위치를 나타내는 입력 값
		 * @return 0에서 1 사이의 매끄러운 보간 계수
		 */
		[[nodiscard]] constexpr F32 SmootherStep(F32 edge0, F32 edge1, F32 x) noexcept
		{
			F32 t = Clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
			return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
		}
	}
}
