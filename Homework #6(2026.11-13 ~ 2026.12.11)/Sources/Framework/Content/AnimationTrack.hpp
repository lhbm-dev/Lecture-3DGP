/**
 * @file
 * @brief 스칼라 애니메이션의 보간 방식, 키와 트랙을 선언합니다.
 */

#pragma once

#include <algorithm>
#include <cmath>
#include <iterator>
#include <numbers>
#include <span>

#include "../Core/Types.hpp"

namespace TUK
{
	/**
	 * @enum EFloatInterpolation
	 * @brief 스칼라 트랙의 키 사이를 보간하는 방식을 정의합니다.
	 */
	enum class EFloatInterpolation
	{
		/**
		 * @brief 키 사이를 일정한 속도로 보간하는 방식을 의미합니다.
		 */
		LINEAR,

		/**
		 * @brief 키의 양 끝에서 부드럽게 멈추는 3차 보간을 의미합니다.
		 */
		SMOOTH_STEP,

		/**
		 * @brief 코사인 곡선으로 키의 양 끝에서 점진적으로 변하는 보간을 의미합니다.
		 */
		EASE_IN_OUT_SINE
	};

	/**
	 * @struct FloatKey
	 * @brief 스칼라 값과 해당 값의 재생 위치를 정의합니다.
	 */
	struct FloatKey final
	{
		/**
		 * @brief 트랙에서 값이 지정된 위치.
		 */
		F32 time = 0.0f;

		/**
		 * @brief 해당 위치의 스칼라 값.
		 */
		F32 value = 0.0f;
	};

	/**
	 * @struct FloatTrack
	 * @brief 스칼라 키 범위와 보간 방식을 정의합니다.
	 */
	struct FloatTrack final
	{
		/**
		 * @brief 시간 오름차순으로 정렬한 비소유 키 범위.
		 */
		std::span<const FloatKey> keys{};

		/**
		 * @brief 키 사이에 적용할 보간 방식.
		 */
		EFloatInterpolation interpolation = EFloatInterpolation::LINEAR;

		/**
		 * @brief 하나 이상의 키가 있고 시간과 값이 유한하며 시간순으로 정렬됐는지 확인합니다.
		 * @return 키를 재생에 사용할 수 있으면 참
		 */
		[[nodiscard]] bool HasValidKeys() const noexcept;

		/**
		 * @brief 지정한 위치에서 키를 보간해 값을 반환합니다.
		 * @param[in] time 트랙을 샘플링할 위치
		 * @return 보간된 값, 키가 없으면 0
		 */
		[[nodiscard]] F32 Sample(F32 time) const noexcept;
	};

	inline bool FloatTrack::HasValidKeys() const noexcept
	{
		if (!keys.empty())
		{
			return std::ranges::all_of(
				keys,
				[](const FloatKey& key)
				{
					return std::isfinite(key.time) && std::isfinite(key.value);
				}) && std::ranges::is_sorted(keys, {}, &FloatKey::time);
		}

		return false;
	}

	inline F32 FloatTrack::Sample(F32 time) const noexcept
	{
		if (keys.empty())
		{
			return 0.0f;
		}

		const auto next = std::ranges::upper_bound(keys, time, {}, &FloatKey::time);
		if (next == keys.begin())
		{
			return keys.front().value;
		}

		if (next == keys.end())
		{
			return keys.back().value;
		}

		const FloatKey& previous = *std::prev(next);
		F32             weight = (time - previous.time) / (next->time - previous.time);
		switch (interpolation)
		{
			case EFloatInterpolation::SMOOTH_STEP:
			{
				weight = weight * weight * (3.0f - 2.0f * weight);
				break;
			}
			case EFloatInterpolation::EASE_IN_OUT_SINE:
			{
				weight = 0.5f - 0.5f * std::cos(std::numbers::pi_v<F32> * weight);
				break;
			}
			default:
			{
				break;
			}
		}

		return std::lerp(previous.value, next->value, weight);
	}
}
