/**
 * @file
 * @brief 단정밀도 실수 수학 상수와 보간·범위 제한 유틸리티 함수를 선언합니다.
 */

#pragma once

#include <algorithm>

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
		 * @brief 도(Degree) 단위를 라디안(Radian) 단위로 변환하는 계수.
		 */
		constexpr F32 Deg2Rad = PI / 180.0f;

		/**
		 * @brief 라디안(Radian) 단위를 도(Degree) 단위로 변환하는 계수.
		 */
		constexpr F32 Rad2Deg = 180.0f / PI;

		/**
		 * @brief 원주율의 절반에 해당하는 직각(90도) 라디안 상수.
		 */
		constexpr F32 HalfPI = PI / 2;

		/**
		 * @brief 값을 지정한 최솟값과 최댓값 범위로 제한합니다.
		 * @param[in] value 제한할 입력 값
		 * @param[in] min 허용 최솟값
		 * @param[in] max 허용 최댓값
		 * @return 범위 내로 제한된 값
		 */
		[[nodiscard]] constexpr F32 Clamp(F32 value, F32 min, F32 max) noexcept
		{
			return std::max(min, std::min(max, value));
		}

		/**
		 * @brief 시작 값과 끝 값 사이를 선형 보간합니다.
		 * @param[in] start 시작 값
		 * @param[in] end 끝 값
		 * @param[in] t 보간 계수
		 * @return 선형 보간된 결과 값
		 */
		[[nodiscard]] constexpr F32 Lerp(F32 start, F32 end, F32 t) noexcept
		{
			return start + t * (end - start);
		}

		/**
		 * @brief 5차 다항식(SmootherStep) 곡선으로 두 경계 사이를 부드럽게 보간합니다.
		 * @param[in] edge0 보간 시작 경계 값
		 * @param[in] edge1 보간 종료 경계 값
		 * @param[in] x 보간할 입력 값
		 * @return 0.0과 1.0 사이에서 부드럽게 보간된 비율 값
		 */
		[[nodiscard]] constexpr F32 SmootherStep(F32 edge0, F32 edge1, F32 x) noexcept
		{
			F32 t = Clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
			return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
		}
	}
}
