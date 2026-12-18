/**
 * @file
 * @brief 스칼라 애니메이션 곡선의 보간 방식, 키와 커브 평가 인터페이스를 선언합니다.
 */

#pragma once

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <iterator>
#include <numbers>
#include <span>
#include <utility>
#include <vector>

#include "../Core/Types.hpp"

namespace TUK
{
	/**
	 * @enum ECurveInterpolation
	 * @brief 커브의 인접한 두 키 사이를 보간하는 방식을 정의합니다.
	 */
	enum class ECurveInterpolation
	{
		/**
		 * @brief 키 사이를 일정한 속도로 선형 보간하는 방식을 의미합니다.
		 */
		LINEAR,

		/**
		 * @brief 키의 양 끝에서 부드럽게 감속하는 3차 보간을 의미합니다.
		 */
		SMOOTH_STEP,

		/**
		 * @brief 코사인 곡선으로 키의 양 끝에서 점진적으로 변하는 보간을 의미합니다.
		 */
		EASE_IN_OUT_SINE
	};

	/**
	 * @struct CurveKey
	 * @brief 커브의 특정 시각에 지정된 스칼라 값을 정의합니다.
	 */
	struct CurveKey final
	{
		/**
		 * @brief 커브에서 값이 지정된 시각(초).
		 */
		F32 time = 0.0f;

		/**
		 * @brief 해당 시각의 스칼라 값.
		 */
		F32 value = 0.0f;
	};

	/**
	 * @class AnimationCurve
	 * @brief 시간순 스칼라 키 목록을 보관하고 임의 시각의 보간 값을 평가하는 기능을 제공합니다.
	 */
	class AnimationCurve final
	{
	public:
		AnimationCurve() noexcept = default;
		explicit AnimationCurve(
			std::vector<CurveKey> curveKeys,
			ECurveInterpolation   mode = ECurveInterpolation::LINEAR);
		AnimationCurve(
			std::initializer_list<CurveKey> curveKeys,
			ECurveInterpolation             mode = ECurveInterpolation::LINEAR);
		~AnimationCurve() noexcept = default;

		AnimationCurve(const AnimationCurve&) = default;
		AnimationCurve& operator=(const AnimationCurve&) = default;

		AnimationCurve(AnimationCurve&&) noexcept = default;
		AnimationCurve& operator=(AnimationCurve&&) noexcept = default;

		/**
		 * @brief 전 구간에서 일정한 값을 반환하는 상수 커브를 생성합니다.
		 * @param[in] value 커브가 반환할 상수 값
		 * @return 생성한 상수 커브
		 */
		[[nodiscard]] static AnimationCurve Constant(F32 value);

		/**
		 * @brief 두 키 사이를 선형 보간하는 커브를 생성합니다.
		 * @param[in] startTime 시작 시각(초)
		 * @param[in] startValue 시작 시각의 값
		 * @param[in] endTime 종료 시각(초)
		 * @param[in] endValue 종료 시각의 값
		 * @return 생성한 선형 커브
		 */
		[[nodiscard]] static AnimationCurve Linear(F32 startTime, F32 startValue, F32 endTime, F32 endValue);

		/**
		 * @brief 두 키 사이를 부드러운 3차 곡선으로 보간하는 커브를 생성합니다.
		 * @param[in] startTime 시작 시각(초)
		 * @param[in] startValue 시작 시각의 값
		 * @param[in] endTime 종료 시각(초)
		 * @param[in] endValue 종료 시각의 값
		 * @return 생성한 3차 보간 커브
		 */
		[[nodiscard]] static AnimationCurve SmoothStep(F32 startTime, F32 startValue, F32 endTime, F32 endValue);

		/**
		 * @brief 두 키 사이를 사인 곡선으로 완만하게 보간하는 커브를 생성합니다.
		 * @param[in] startTime 시작 시각(초)
		 * @param[in] startValue 시작 시각의 값
		 * @param[in] endTime 종료 시각(초)
		 * @param[in] endValue 종료 시각의 값
		 * @return 생성한 사인 보간 커브
		 */
		[[nodiscard]] static AnimationCurve EaseInOutSine(F32 startTime, F32 startValue, F32 endTime, F32 endValue);

		/**
		 * @brief 지정한 시각과 값의 키를 시간순으로 삽입합니다.
		 * @param[in] time 추가할 키의 시각(초)
		 * @param[in] value 추가할 키의 스칼라 값
		 * @return 키가 유효해 삽입되었는지 여부
		 */
		bool AddKey(F32 time, F32 value);

		/**
		 * @brief 지정한 키를 시간순으로 삽입합니다.
		 * @param[in] key 추가할 커브 키
		 * @return 키가 유효해 삽입되었는지 여부
		 */
		bool AddKey(const CurveKey& key);

		/**
		 * @brief 보관 중인 모든 키를 제거합니다.
		 */
		void Clear() noexcept;

		/**
		 * @brief 등록된 키가 비어 있는지 확인합니다.
		 * @return 키가 하나도 없으면 참
		 */
		[[nodiscard]] bool IsEmpty() const noexcept;

		/**
		 * @brief 하나 이상의 유한한 키가 시간순으로 들어 있는지 확인합니다.
		 * @return 평가에 사용할 수 있으면 참
		 */
		[[nodiscard]] bool IsValid() const noexcept;

		/**
		 * @brief 마지막 키의 시각을 커브 길이로 반환합니다.
		 * @return 초 단위 커브 길이, 키가 없으면 0
		 */
		[[nodiscard]] F32 GetDuration() const noexcept;

		/**
		 * @brief 키 사이에 적용하는 보간 방식을 반환합니다.
		 * @return 현재 보간 방식
		 */
		[[nodiscard]] ECurveInterpolation GetInterpolation() const noexcept;

		/**
		 * @brief 키 사이에 적용할 보간 방식을 설정합니다.
		 * @param[in] value 새 보간 방식
		 */
		void SetInterpolation(ECurveInterpolation value) noexcept;

		/**
		 * @brief 보관 중인 시간순 키 목록을 반환합니다.
		 * @return 커브 키의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const CurveKey> GetKeys() const noexcept;

		/**
		 * @brief 지정한 시각에서 키를 보간해 스칼라 값을 계산합니다.
		 * @param[in] time 평가할 시각(초)
		 * @return 보간된 스칼라 값, 키가 없거나 시각이 비유한이면 0
		 */
		[[nodiscard]] F32 Evaluate(F32 time) const noexcept;

	private:
		/**
		 * @brief 시간 오름차순으로 유지되는 커브 키 목록.
		 */
		std::vector<CurveKey> keys;

		/**
		 * @brief 키 사이에 적용할 보간 방식.
		 */
		ECurveInterpolation interpolation = ECurveInterpolation::LINEAR;
	};

	inline AnimationCurve::AnimationCurve(std::vector<CurveKey> curveKeys, ECurveInterpolation mode)
		: keys(std::move(curveKeys))
		, interpolation(mode)
	{
		std::erase_if(
			keys,
			[](const CurveKey& key)
			{
				return !std::isfinite(key.time) || !std::isfinite(key.value);
			});
		std::ranges::stable_sort(keys, {}, &CurveKey::time);
	}

	inline AnimationCurve::AnimationCurve(std::initializer_list<CurveKey> curveKeys, ECurveInterpolation mode)
		: AnimationCurve(std::vector<CurveKey>(curveKeys), mode)
	{
	}

	inline AnimationCurve AnimationCurve::Constant(F32 value)
	{
		return AnimationCurve({ CurveKey{ 0.0f, value } }, ECurveInterpolation::LINEAR);
	}

	inline AnimationCurve AnimationCurve::Linear(F32 startTime, F32 startValue, F32 endTime, F32 endValue)
	{
		return AnimationCurve(
			{ CurveKey{ startTime, startValue }, CurveKey{ endTime, endValue } },
			ECurveInterpolation::LINEAR);
	}

	inline AnimationCurve AnimationCurve::SmoothStep(F32 startTime, F32 startValue, F32 endTime, F32 endValue)
	{
		return AnimationCurve(
			{ CurveKey{ startTime, startValue }, CurveKey{ endTime, endValue } },
			ECurveInterpolation::SMOOTH_STEP);
	}

	inline AnimationCurve AnimationCurve::EaseInOutSine(F32 startTime, F32 startValue, F32 endTime, F32 endValue)
	{
		return AnimationCurve(
			{ CurveKey{ startTime, startValue }, CurveKey{ endTime, endValue } },
			ECurveInterpolation::EASE_IN_OUT_SINE);
	}

	inline bool AnimationCurve::AddKey(F32 time, F32 value)
	{
		return AddKey(CurveKey{ time, value });
	}

	inline bool AnimationCurve::AddKey(const CurveKey& key)
	{
		if (!std::isfinite(key.time) || !std::isfinite(key.value))
		{
			return false;
		}

		const auto position = std::ranges::upper_bound(keys, key.time, {}, &CurveKey::time);
		keys.insert(position, key);
		return true;
	}

	inline void AnimationCurve::Clear() noexcept
	{
		keys.clear();
	}

	inline bool AnimationCurve::IsEmpty() const noexcept
	{
		return keys.empty();
	}

	inline bool AnimationCurve::IsValid() const noexcept
	{
		if (keys.empty())
		{
			return false;
		}

		return std::ranges::all_of(
				   keys,
				   [](const CurveKey& key)
				   {
					   return std::isfinite(key.time) && std::isfinite(key.value);
				   }) &&
			   std::ranges::is_sorted(keys, {}, &CurveKey::time);
	}

	inline F32 AnimationCurve::GetDuration() const noexcept
	{
		return keys.empty() ? 0.0f : keys.back().time;
	}

	inline ECurveInterpolation AnimationCurve::GetInterpolation() const noexcept
	{
		return interpolation;
	}

	inline void AnimationCurve::SetInterpolation(ECurveInterpolation value) noexcept
	{
		interpolation = value;
	}

	inline std::span<const CurveKey> AnimationCurve::GetKeys() const noexcept
	{
		return keys;
	}

	inline F32 AnimationCurve::Evaluate(F32 time) const noexcept
	{
		if (keys.empty() || !std::isfinite(time))
		{
			return 0.0f;
		}

		const auto next = std::ranges::upper_bound(keys, time, {}, &CurveKey::time);
		if (next == keys.begin())
		{
			return keys.front().value;
		}

		if (next == keys.end())
		{
			return keys.back().value;
		}

		const CurveKey& previous = *std::prev(next);
		const F32       span = next->time - previous.time;
		if (span <= 0.0f)
		{
			return next->value;
		}

		F32 weight = (time - previous.time) / span;
		switch (interpolation)
		{
			case ECurveInterpolation::SMOOTH_STEP:
			{
				weight = weight * weight * (3.0f - 2.0f * weight);
				break;
			}
			case ECurveInterpolation::EASE_IN_OUT_SINE:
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
