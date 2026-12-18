/**
 * @file
 * @brief 애니메이션 반복 방식과 시간 또는 변위에 따른 재생 위치 계산 인터페이스를 선언합니다.
 */

#pragma once

#include <algorithm>
#include <cmath>

#include "../Core/Types.hpp"

namespace TUK
{
	/**
	 * @enum EAnimationLoopMode
	 * @brief 애니메이션의 반복 재생 방식을 정의합니다.
	 */
	enum class EAnimationLoopMode
	{
		/**
		 * @brief 구간 끝에서 멈추는 방식을 의미합니다.
		 */
		ONCE,

		/**
		 * @brief 구간 끝을 지나면 반대쪽 끝부터 이어 재생하는 방식을 의미합니다.
		 */
		LOOP
	};

	/**
	 * @class AnimationPlayback
	 * @brief 외부에서 전달한 시간 또는 변위로 트랙의 재생 위치를 계산하는 기능을 제공합니다.
	 */
	class AnimationPlayback final
	{
	public:
		/**
		 * @brief 재생 위치를 지정한 값으로 되돌립니다.
		 * @param[in] newPosition 새 재생 위치
		 */
		void Reset(F32 newPosition = 0.0f) noexcept;

		/**
		 * @brief 재생 위치를 이동하고 반복 또는 구간 끝 처리를 적용합니다.
		 * @param[in] delta 재생 위치의 변화량, 음수이면 역방향
		 * @param[in] duration 재생 구간의 길이
		 * @param[in] mode 반복 재생 방식
		 * @return 단발 재생이 진행 방향의 구간 끝에 도달했는지 여부
		 */
		bool Advance(F64 delta, F32 duration, EAnimationLoopMode mode) noexcept;

		/**
		 * @brief 트랙을 샘플링할 현재 위치를 반환합니다.
		 * @return 현재 재생 위치
		 */
		[[nodiscard]] F32 GetPosition() const noexcept;

	private:
		/**
		 * @brief 시간 또는 변위로 표현한 재생 위치.
		 */
		F64 position = 0.0;
	};

	inline void AnimationPlayback::Reset(F32 newPosition) noexcept
	{
		position = std::isfinite(newPosition) ? newPosition : 0.0;
	}

	inline bool AnimationPlayback::Advance(F64 delta, F32 duration, EAnimationLoopMode mode) noexcept
	{
		if (!std::isfinite(delta) || !std::isfinite(duration))
		{
			return false;
		}

		if (duration <= 0.0f)
		{
			position = 0.0;
			return mode == EAnimationLoopMode::ONCE;
		}

		const F64 length = duration;
		const F64 next = position + delta;
		if (mode == EAnimationLoopMode::LOOP)
		{
			position = std::fmod(next, length);
			if (position < 0.0)
			{
				position += length;
			}

			return false;
		}

		position = std::clamp(next, 0.0, length);
		return delta < 0.0 ? position == 0.0 : position == length;
	}

	inline F32 AnimationPlayback::GetPosition() const noexcept
	{
		return static_cast<F32>(position);
	}
}
