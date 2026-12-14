/**
 * @file
 * @brief 실행 시점 불변식 검사와 진행 불가 상태 종료에 사용하는 진단 매크로를 선언합니다.
 */

#pragma once

#include <cstdlib>

#include <intrin.h>

#include "Logger.hpp"

namespace TUK
{
	namespace Diagnostics
	{
		/**
		 * @brief 디버깅 중단점을 발생시킨 후 프로그램을 종료합니다.
		 */
		[[noreturn]] inline void Abort() noexcept
		{
			__debugbreak();
			std::exit(1);
		}
	}
}

/**
 * @def ABORT
 * @brief 디버깅 중단점을 발생시킨 후 프로그램을 종료합니다.
 */
#ifndef ABORT
	#define ABORT() ::TUK::Diagnostics::Abort()
#endif

/**
 * @def ASSERT
 * @brief 조건이 거짓이면 프로그램을 종료합니다.
 * @param[in] condition 반드시 만족해야 하는 조건
 */
#ifndef ASSERT
	#define ASSERT(condition) \
		do \
		{ \
			if (!(condition)) \
			{ \
				ABORT(); \
			} \
		} while (0)
#endif

/**
 * @def ASSERT_FMT
 * @brief 조건이 거짓이면 디버그 구성에서 원인을 기록하고 모든 구성에서 프로그램을 종료합니다.
 * @param[in] condition 반드시 만족해야 하는 조건
 * @param[in] msg 오류 메시지의 서식 문자열
 * @param[in] ... 서식 문자열에 전달할 가변 인자 목록
 */
#ifndef ASSERT_FMT
	#define ASSERT_FMT(condition, msg, ...) \
		do \
		{ \
			if (!(condition)) \
			{ \
				LOG_CRITICAL(msg __VA_OPT__(, ) __VA_ARGS__); \
				ABORT(); \
			} \
		} while (0)
#endif
