/**
 * @file
 * @brief 고정 폭 자료형 별칭과 엔진의 공통 선언을 모읍니다.
 */

#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>

#include <wrl/client.h>

using namespace Microsoft::WRL;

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
	 * @brief 32비트 정수 또는 부동소수점 스칼라 형식 개념을 정의합니다.
	 * @tparam TValue 검사할 값 형식
	 */
	template <class TValue>
	concept Scalarable = std::same_as<TValue, I32> || std::same_as<TValue, F32>;
}
