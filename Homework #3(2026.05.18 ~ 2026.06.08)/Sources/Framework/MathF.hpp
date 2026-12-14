/**
 * @file
 * @brief 단정밀도 실수 수학 상수와 보간·범위 제한 유틸리티 함수를 선언합니다.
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
		/**
		 * @brief 원주율 상수.
		 */
		constexpr float Pi{ std::numbers::pi_v<float> };

		/**
		 * @brief 부동소수점 비교에 사용하는 기계 입실론 값.
		 */
		constexpr float Epsilon{ std::numeric_limits<float>::epsilon() };

		/**
		 * @brief 도(Degree) 단위를 라디안(Radian) 단위로 변환하는 계수.
		 */
		constexpr float Deg2Rad{ Pi / 180.0f };

		/**
		 * @brief 라디안(Radian) 단위를 도(Degree) 단위로 변환하는 계수.
		 */
		constexpr float Rad2Deg{ 180.0f / Pi };

		/**
		 * @brief 값을 지정한 최솟값과 최댓값 범위로 제한합니다.
		 * @param[in] _value 제한할 입력 값
		 * @param[in] _min 허용 최솟값
		 * @param[in] _max 허용 최댓값
		 * @return 범위 내로 제한된 값
		 */
		[[nodiscard]] constexpr float Clamp(float _value, float _min, float _max) noexcept
		{
			return std::max(_min, std::min(_max, _value));
		}

		/**
		 * @brief 시작 값과 끝 값 사이를 선형 보간합니다.
		 * @param[in] _start 시작 값
		 * @param[in] _end 끝 값
		 * @param[in] _t 보간 계수
		 * @return 선형 보간된 결과 값
		 */
		[[nodiscard]] constexpr float Lerp(float _start, float _end, float _t) noexcept
		{
			return _start + _t * (_end - _start);
		}

		/**
		 * @brief 5차 다항식(SmootherStep) 곡선으로 두 경계 사이를 부드럽게 보간합니다.
		 * @param[in] _edge0 보간 시작 경계 값
		 * @param[in] _edge1 보간 종료 경계 값
		 * @param[in] _x 보간할 입력 값
		 * @return 0.0과 1.0 사이에서 부드럽게 보간된 비율 값
		 */
		[[nodiscard]] constexpr float SmootherStep(float _edge0, float _edge1, float _x) noexcept
		{
			float t{ Clamp((_x - _edge0) / (_edge1 - _edge0), 0.0f, 1.0f) };
			return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
		}
	}
}
