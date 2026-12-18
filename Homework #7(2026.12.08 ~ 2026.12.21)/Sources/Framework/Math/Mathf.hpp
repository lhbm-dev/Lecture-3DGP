/**
 * @file
 * @brief 스칼라 수학 연산에 공통으로 사용하는 함수와 상수를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

namespace TUK
{
	namespace Mathf
	{
		/**
		 * @brief 부동소수점 근사 비교에 사용하는 기본 허용 오차.
		 */
		constexpr F32 EPSILON = 0.0001f;

		/**
		 * @brief 원주율 상수.
		 */
		constexpr F32 PI = 3.141592f;

		/**
		 * @brief 도 단위 각도를 라디안으로 변환하는 계수.
		 */
		constexpr F32 DEG2RAD = PI / 180.0f;

		/**
		 * @brief 라디안 단위 각도를 도로 변환하는 계수.
		 */
		constexpr F32 RAD2DEG = 180.0f / PI;

		/**
		 * @brief 원주율의 절반에 해당하는 직각 라디안 상수.
		 */
		constexpr F32 HALF_PI = PI / 2.0f;

		/**
		 * @brief 지정한 값을 최솟값과 최댓값 사이로 제한합니다.
		 * @param[in] value 범위를 제한할 입력 값
		 * @param[in] min 허용할 하한 값
		 * @param[in] max 허용할 상한 값
		 * @return 지정한 범위 안으로 제한한 값
		 */
		[[nodiscard]] constexpr F32 Clamp(F32 value, F32 min, F32 max) noexcept
		{
			return std::max(min, std::min(max, value));
		}

		/**
		 * @brief 시작 값과 끝 값 사이를 선형 보간합니다.
		 * @param[in] start 보간 시작 값
		 * @param[in] end 보간 끝 값
		 * @param[in] t 보간 계수
		 * @return 선형 보간된 결과 값
		 */
		[[nodiscard]] constexpr F32 Lerp(F32 start, F32 end, F32 t) noexcept
		{
			return start + t * (end - start);
		}

		/**
		 * @brief 두 경계 사이에서 5차 에르미트 곡선으로 부드러운 보간 계수를 계산합니다.
		 * @param[in] edge0 출력이 0이 되는 하한 경계 값
		 * @param[in] edge1 출력이 1이 되는 상한 경계 값
		 * @param[in] x 보간 위치를 계산할 입력 값
		 * @return 0과 1 사이로 부드럽게 보간된 계수
		 */
		[[nodiscard]] constexpr F32 SmootherStep(F32 edge0, F32 edge1, F32 x) noexcept
		{
			F32 t = Clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
			return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
		}
	}
}
