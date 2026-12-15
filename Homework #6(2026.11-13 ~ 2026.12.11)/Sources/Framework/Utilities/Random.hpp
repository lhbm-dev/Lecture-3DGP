/**
 * @file
 * @brief 난수 엔진 초기화와 정수·실수 및 확률 표본을 생성하는 함수를 선언합니다.
 */

#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <ranges>
#include <span>
#include <utility>
#include <vector>

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

namespace TUK
{
	namespace Random
	{
		/**
		 * @brief 시스템에서 얻은 새 시드로 난수 엔진을 초기화합니다.
		 */
		void Seed();

		/**
		 * @brief 지정한 시드로 난수열을 처음부터 다시 생성합니다.
		 * @param[in] seed 난수열의 초기값
		 */
		void Seed(U32 seed);

		/**
		 * @brief 단위 구간에서 균일한 실수 난수를 생성합니다.
		 * @return 0 이상 1 미만의 실수
		 */
		[[nodiscard]] F64 Random();

		/**
		 * @brief 0부터 종료값 직전까지 정수를 균일하게 선택합니다.
		 * @param[in] stop 범위에서 제외할 양의 종료값
		 * @return 선택한 정수
		 */
		[[nodiscard]] I32 RandRange(I32 stop);

		/**
		 * @brief 시작값에서 지정한 간격으로 진행하며 종료값에 도달하기 전의 정수 중 하나를 선택합니다.
		 * @param[in] start 범위에 포함할 시작값
		 * @param[in] stop 범위에서 제외할 종료값
		 * @param[in] step 종료값 방향으로 진행하는 0이 아닌 간격
		 * @pre 선택 가능한 정수가 하나 이상 있어야 합니다.
		 * @return 선택한 정수
		 */
		[[nodiscard]] I32 RandRange(I32 start, I32 stop, I32 step = 1);

		/**
		 * @brief 두 논리값을 같은 확률로 선택합니다.
		 * @return 선택한 논리값
		 */
		[[nodiscard]] bool RandBool();

		/**
		 * @brief 지정한 확률로 성공 여부를 결정합니다.
		 * @param[in] probability 0 이상 1 이하의 성공 확률
		 * @return 성공하면 참, 그렇지 않으면 거짓
		 */
		[[nodiscard]] bool Chance(F64 probability);

		/**
		 * @brief 지정한 최솟값과 최댓값을 모두 포함하는 범위에서 정수 난수를 생성합니다.
		 * @param[in] min 범위에 포함되는 최솟값
		 * @param[in] max 범위에 포함되는 최댓값
		 * @return 지정한 범위에서 뽑은 정수
		 */
		[[nodiscard]] I32 RandInt(I32 min, I32 max);

		/**
		 * @brief 지정한 두 경계 사이에서 실수 난수를 생성합니다. 두 값이 같으면 해당 값을 그대로 반환합니다.
		 * @param[in] min 범위의 하한으로 사용할 유한한 실수
		 * @param[in] max 범위의 상한으로 사용할 유한한 실수
		 * @return 지정한 범위에서 뽑은 실수
		 */
		[[nodiscard]] F32 RandFloat(F32 min, F32 max);

		/**
		 * @brief 연속된 요소 중 하나를 균일하게 선택합니다.
		 * @tparam TItems 원본 범위 타입
		 * @param[in] items 비어 있지 않은 원본 범위
		 * @return 선택한 요소의 복사본
		 * @pre 원본 크기는 INT_MAX 이하여야 합니다.
		 */
		template <std::ranges::contiguous_range TItems>
		[[nodiscard]] auto Choice(const TItems& items)
		{
			const std::span values{ items };
			ASSERT_FMT(std::in_range<I32>(values.size()), "원본 크기가 int 범위를 초과했습니다.");

			return values[RandRange(static_cast<I32>(values.size()))];
		}

		/**
		 * @brief 각 요소를 같은 확률로 중복을 허용해 선택합니다.
		 * @tparam TItems 원본 범위 타입
		 * @param[in] items 선택할 요소가 하나 이상 필요한 경우 비어 있지 않은 원본 범위
		 * @param[in] count 선택 횟수
		 * @return 선택 순서로 나열한 요소 목록
		 * @pre 요소를 선택할 때 원본 크기는 INT_MAX 이하여야 합니다.
		 */
		template <std::ranges::contiguous_range TItems>
		[[nodiscard]] auto Choices(const TItems& items, USize count)
		{
			ASSERT_FMT(count == 0 || !std::ranges::empty(items), "빈 범위에서 요소를 선택할 수 없습니다.");

			std::vector<std::ranges::range_value_t<TItems>> result;
			result.reserve(count);
			for (USize i = 0; i < count; ++i)
			{
				result.push_back(Choice(items));
			}

			return result;
		}

		/**
		 * @brief 각 요소의 상대 가중치에 따라 중복을 허용해 선택합니다.
		 * @tparam TItems 원본 범위 타입
		 * @tparam TWeights 가중치 범위 타입
		 * @param[in] items 선택할 원본 범위
		 * @param[in] weights 각 요소에 대응하는 유한한 음이 아닌 가중치
		 * @param[in] count 선택 횟수
		 * @pre 가중치의 합은 유한한 양수여야 합니다.
		 * @return 선택 순서로 나열한 요소 목록
		 */
		template <std::ranges::contiguous_range TItems, std::ranges::contiguous_range TWeights>
		[[nodiscard]] auto Choices(const TItems& items, const TWeights& weights, USize count)
		{
			const std::span values{ items };
			ASSERT_FMT(values.size() == std::ranges::size(weights), "요소 수와 가중치 수가 일치해야 합니다.");

			std::vector<F64> cumulative;
			cumulative.reserve(values.size());
			F64 total = 0.0;
			for (const auto& weight : weights)
			{
				const F64 value = static_cast<F64>(weight);
				ASSERT_FMT(std::isfinite(value) && value >= 0.0, "가중치는 유한한 0 이상의 값이어야 합니다.");

				total += value;
				cumulative.push_back(total);
			}

			ASSERT_FMT(std::isfinite(total) && total > 0.0, "가중치의 합은 유한한 양수여야 합니다.");

			std::vector<std::ranges::range_value_t<TItems>> result;
			result.reserve(count);
			const F64 upper = std::nextafter(total, 0.0);
			for (USize i = 0; i < count; ++i)
			{
				const F64  target = (std::min)(Random() * total, upper);
				const auto found = std::upper_bound(cumulative.begin(), cumulative.end(), target);
				result.push_back(values[static_cast<USize>(found - cumulative.begin())]);
			}

			return result;
		}

		/**
		 * @brief 원본을 유지하며 서로 다른 위치의 요소를 무작위로 선택합니다.
		 * @tparam TItems 원본 범위 타입
		 * @param[in] items 선택할 원본 범위
		 * @param[in] count 원본 크기 이하의 표본 수
		 * @return 선택 순서로 나열한 요소 목록
		 * @pre 요소를 선택할 때 원본 크기는 INT_MAX 이하여야 합니다.
		 */
		template <std::ranges::contiguous_range TItems>
		[[nodiscard]] auto Sample(const TItems& items, USize count)
		{
			const std::span values{ items };
			ASSERT_FMT(count <= values.size(), "표본 수는 원본 크기 이하여야 합니다.");

			std::vector<std::ranges::range_value_t<TItems>> result;
			if (count == 0)
			{
				return result;
			}

			ASSERT_FMT(std::in_range<I32>(values.size()), "원본 크기가 int 범위를 초과했습니다.");

			std::vector<USize> indices(values.size());
			std::iota(indices.begin(), indices.end(), USize{ 0 });
			result.reserve(count);
			for (USize i = 0; i < count; ++i)
			{
				const USize index = RandRange(static_cast<I32>(indices.size()));
				result.push_back(values[indices[index]]);
				indices[index] = indices.back();
				indices.pop_back();
			}

			return result;
		}

		/**
		 * @brief 원본 요소의 순서를 무작위로 섞습니다.
		 * @tparam TItems 수정 가능한 연속 범위 타입
		 * @param[in,out] items 순서를 변경할 원본 범위
		 * @pre 원본 크기는 INT_MAX 이하여야 합니다.
		 */
		template <std::ranges::contiguous_range TItems>
		void Shuffle(TItems&& items)
		{
			std::span values{ items };
			ASSERT_FMT(std::in_range<I32>(values.size()), "원본 크기가 int 범위를 초과했습니다.");

			for (USize remaining = values.size(); remaining > 1; --remaining)
			{
				const USize index = RandRange(static_cast<I32>(remaining));
				if (index != remaining - 1)
				{
					std::ranges::swap(values[index], values[remaining - 1]);
				}
			}
		}
	}
}
