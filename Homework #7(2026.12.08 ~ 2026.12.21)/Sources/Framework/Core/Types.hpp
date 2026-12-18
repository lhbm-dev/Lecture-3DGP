/**
 * @file
 * @brief 정수, 실수, 크기, 바이트 및 범용 콜백에 사용하는 타입 별칭을 선언합니다.
 */

#pragma once

#include <algorithm>
#include <climits>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

namespace TUK
{
	/**
	 * @brief 부호 있는 8비트 정수 타입을 정의합니다.
	 */
	using I8 = std::int8_t;

	/**
	 * @brief 부호 있는 16비트 정수 타입을 정의합니다.
	 */
	using I16 = std::int16_t;

	/**
	 * @brief 부호 있는 32비트 정수 타입을 정의합니다.
	 */
	using I32 = std::int32_t;

	/**
	 * @brief 부호 있는 64비트 정수 타입을 정의합니다.
	 */
	using I64 = std::int64_t;

	/**
	 * @brief 부호 없는 8비트 정수 타입을 정의합니다.
	 */
	using U8 = std::uint8_t;

	/**
	 * @brief 부호 없는 16비트 정수 타입을 정의합니다.
	 */
	using U16 = std::uint16_t;

	/**
	 * @brief 부호 없는 32비트 정수 타입을 정의합니다.
	 */
	using U32 = std::uint32_t;

	/**
	 * @brief 부호 없는 64비트 정수 타입을 정의합니다.
	 */
	using U64 = std::uint64_t;

	/**
	 * @brief 32비트 단정밀도 부동소수점 타입을 정의합니다.
	 */
	using F32 = float;

	/**
	 * @brief 64비트 배정밀도 부동소수점 타입을 정의합니다.
	 */
	using F64 = double;

	static_assert(sizeof(F32) * CHAR_BIT == 32);
	static_assert(sizeof(F64) * CHAR_BIT == 64);

	/**
	 * @brief 부호 없는 메모리 크기 및 인덱스 타입을 정의합니다.
	 */
	using USize = std::size_t;

	/**
	 * @brief 부호 있는 메모리 오프셋 및 차이 타입을 정의합니다.
	 */
	using ISize = std::ptrdiff_t;

	/**
	 * @brief 원시 메모리 바이트 타입을 정의합니다.
	 */
	using Byte = std::byte;

	/**
	 * @brief 32비트 정수 또는 단정밀도 부동소수점 스칼라 타입 여부를 판정하는 콘셉트를 정의합니다.
	 * @tparam TValue 스칼라 가능 여부를 검사할 타입
	 */
	template <class TValue>
	concept Scalarable = std::same_as<TValue, I32> || std::same_as<TValue, F32>;
}
