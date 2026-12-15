/**
 * @file
 * @brief 공용 난수 엔진의 시드 설정과 범위 및 확률에 따른 표본 생성을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Random.hpp"

#include <cmath>
#include <cstdlib>
#include <random>

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 정수와 실수 난수 생성에 공통으로 사용하는 난수 엔진.
		 */
		std::mt19937 generator{ std::random_device{}() };
	}

	void Random::Seed()
	{
		Seed(std::random_device{}());
	}

	void Random::Seed(U32 seed)
	{
		generator.seed(seed);
	}

	F64 Random::Random()
	{
		// 반올림으로 1이 되는 경우를 피하도록 53비트 정수를 정확히 표현 가능한 비율로 변환합니다.
		const U64 high = generator() >> 5;
		const U64 low = generator() >> 6;
		return static_cast<F64>((high << 26) | low) * 0x1.0p-53;
	}

	I32 Random::RandRange(I32 stop)
	{
		return RandRange(0, stop);
	}

	I32 Random::RandRange(I32 start, I32 stop, I32 step)
	{
		ASSERT_FMT((step > 0 && start < stop) || (step < 0 && start > stop), "선택 가능한 정수가 없습니다.");

		// 양 끝값의 차이와 최소 정수 간격의 절댓값을 모두 담을 수 있도록 먼저 확장합니다.
		const I64 distance = std::abs(static_cast<I64>(stop) - start);
		const I64 stride = std::abs(static_cast<I64>(step));
		const I64 last = (distance - 1) / stride;

		std::uniform_int_distribution<I64> distribution(0, last);
		return static_cast<I32>(start + distribution(generator) * step);
	}

	bool Random::RandBool()
	{
		return Chance(0.5);
	}

	bool Random::Chance(F64 probability)
	{
		ASSERT_FMT(probability >= 0.0 && probability <= 1.0, "확률은 0 이상 1 이하여야 합니다.");

		return Random() < probability;
	}

	I32 Random::RandInt(I32 min, I32 max)
	{
		ASSERT_FMT(min <= max, "난수 범위의 min은 max 이하여야 합니다.");

		if (min == max)
		{
			return min;
		}

		std::uniform_int_distribution<I32> distribution(min, max);
		return distribution(generator);
	}

	F32 Random::RandFloat(F32 min, F32 max)
	{
		ASSERT_FMT(std::isfinite(min), "난수 범위의 min은 유한한 값이어야 합니다.");
		ASSERT_FMT(std::isfinite(max), "난수 범위의 max는 유한한 값이어야 합니다.");
		ASSERT_FMT(min <= max, "난수 범위의 min은 max 이하여야 합니다.");

		if (min == max)
		{
			return min;
		}

		std::uniform_real_distribution<F64> distribution(min, max);
		return static_cast<F32>(distribution(generator));
	}
}
