/**
 * @file
 * @brief 로그 수준과 소스 위치를 함께 기록하는 로그 출력 함수를 선언합니다.
 */

#pragma once

#include <concepts>
#include <format>
#include <source_location>
#include <string_view>
#include <type_traits>
#include <utility>

#include "Types.hpp"

namespace TUK
{
	namespace Logger
	{
		/**
		 * @enum Category
		 * @brief 로그 메시지의 심각도 구분을 정의합니다.
		 */
		enum class Category : U8
		{
			/**
			 * @brief 상세한 실행 흐름을 추적하는 기록 등급을 의미합니다.
			 */
			TRACE,

			/**
			 * @brief 일반적인 동작 정보를 남기는 기록 등급을 의미합니다.
			 */
			INFO,

			/**
			 * @brief 잠재적인 문제를 알리는 경고 기록 등급을 의미합니다.
			 */
			WARNING,

			/**
			 * @brief 작업 실패를 나타내는 오류 기록 등급을 의미합니다.
			 */
			ERROR_LEVEL,

			/**
			 * @brief 시스템이 정상적으로 계속 실행되기 어려운 치명적 사건의 기록 등급을 의미합니다.
			 */
			CRITICAL
		};

		/**
		 * @struct Format
		 * @brief 컴파일 시점에 검증된 로그 형식 문자열과 호출 위치를 정의합니다.
		 * @tparam TChar 형식 문자열의 문자 타입
		 * @tparam TArgs 형식 문자열에 대응하는 인자 타입 목록
		 */
		template <class TChar, class... TArgs>
		struct Format final
		{
			/**
			 * @brief 지정한 형식 문자열과 호출 위치로 로그 형식 정보를 초기화합니다.
			 * @tparam T 문자열 뷰로 변환 가능한 형식 문자열 타입
			 * @param[in] text 컴파일 시점에 검증할 로그 형식 문자열
			 * @param[in] loc 로그가 호출된 소스 위치
			 */
			template <std::convertible_to<std::basic_string_view<TChar>> T>
			consteval Format(const T& text, std::source_location loc = std::source_location::current()) noexcept;

			/**
			 * @brief 인자를 삽입해 로그 메시지를 만드는 형식 문자열.
			 */
			std::basic_format_string<TChar, TArgs...> text;

			/**
			 * @brief 로그에 함께 전달할 호출 지점의 소스 위치.
			 */
			std::source_location location;
		};

		template <class TChar, class... TArgs>
		template <std::convertible_to<std::basic_string_view<TChar>> T>
		consteval Format<TChar, TArgs...>::Format(const T& text, std::source_location loc) noexcept
			: text(text)
			, location(loc)
		{
		}

		/**
		 * @brief 좁은 문자열 로그 서식과 호출 위치를 함께 전달하는 타입을 정의합니다.
		 * @tparam TArgs 서식 문자열에 대응하는 인자 타입 목록
		 */
		template <class... TArgs>
		using FormatAscii = Format<char, std::type_identity_t<TArgs>...>;

		/**
		 * @brief 넓은 문자열 로그 서식과 호출 위치를 함께 전달하는 타입을 정의합니다.
		 * @tparam TArgs 서식 문자열에 대응하는 인자 타입 목록
		 */
		template <class... TArgs>
		using FormatWide = Format<wchar_t, std::type_identity_t<TArgs>...>;

		/**
		 * @brief 지정한 UTF-8 메시지를 로그 수준 및 소스 위치와 함께 기록합니다.
		 * @param[in] level 로그에 표시할 수준
		 * @param[in] message 기록할 UTF-8 메시지
		 * @param[in] location 로그에 표시할 파일과 줄의 소스 위치
		 */
		void Log(
			Category                    level,
			std::string_view            message,
			const std::source_location& location = std::source_location::current());

		/**
		 * @brief 지정한 넓은 문자 메시지를 로그 수준 및 소스 위치와 함께 기록합니다.
		 * @param[in] level 로그에 표시할 수준
		 * @param[in] message 기록할 넓은 문자 메시지
		 * @param[in] location 로그에 표시할 파일과 줄의 소스 위치
		 */
		void Log(
			Category                    level,
			std::wstring_view           message,
			const std::source_location& location = std::source_location::current());

		/**
		 * @brief 서식화한 UTF-8 추적 로그 메시지를 기록합니다.
		 * @tparam TArgs 서식 문자열에 전달할 인자 타입 목록
		 * @param[in] fmt 검증된 UTF-8 서식 문자열과 호출 위치
		 * @param[in] args 서식 문자열에 삽입할 인자 목록
		 */
		template <class... TArgs>
		void LogTrace(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::TRACE, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief 서식화한 넓은 문자 추적 로그 메시지를 기록합니다.
		 * @tparam TArgs 서식 문자열에 전달할 인자 타입 목록
		 * @param[in] fmt 검증된 넓은 문자 서식 문자열과 호출 위치
		 * @param[in] args 서식 문자열에 삽입할 인자 목록
		 */
		template <class... TArgs>
		void LogTrace(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::TRACE, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief 서식화한 UTF-8 정보 로그 메시지를 기록합니다.
		 * @tparam TArgs 서식 문자열에 전달할 인자 타입 목록
		 * @param[in] fmt 검증된 UTF-8 서식 문자열과 호출 위치
		 * @param[in] args 서식 문자열에 삽입할 인자 목록
		 */
		template <class... TArgs>
		void LogInfo(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::INFO, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief 서식화한 넓은 문자 정보 로그 메시지를 기록합니다.
		 * @tparam TArgs 서식 문자열에 전달할 인자 타입 목록
		 * @param[in] fmt 검증된 넓은 문자 서식 문자열과 호출 위치
		 * @param[in] args 서식 문자열에 삽입할 인자 목록
		 */
		template <class... TArgs>
		void LogInfo(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::INFO, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief 서식화한 UTF-8 경고 로그 메시지를 기록합니다.
		 * @tparam TArgs 서식 문자열에 전달할 인자 타입 목록
		 * @param[in] fmt 검증된 UTF-8 서식 문자열과 호출 위치
		 * @param[in] args 서식 문자열에 삽입할 인자 목록
		 */
		template <class... TArgs>
		void LogWarning(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::WARNING, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief 서식화한 넓은 문자 경고 로그 메시지를 기록합니다.
		 * @tparam TArgs 서식 문자열에 전달할 인자 타입 목록
		 * @param[in] fmt 검증된 넓은 문자 서식 문자열과 호출 위치
		 * @param[in] args 서식 문자열에 삽입할 인자 목록
		 */
		template <class... TArgs>
		void LogWarning(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::WARNING, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief 서식화한 UTF-8 오류 로그 메시지를 기록합니다.
		 * @tparam TArgs 서식 문자열에 전달할 인자 타입 목록
		 * @param[in] fmt 검증된 UTF-8 서식 문자열과 호출 위치
		 * @param[in] args 서식 문자열에 삽입할 인자 목록
		 */
		template <class... TArgs>
		void LogError(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::ERROR_LEVEL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief 서식화한 넓은 문자 오류 로그 메시지를 기록합니다.
		 * @tparam TArgs 서식 문자열에 전달할 인자 타입 목록
		 * @param[in] fmt 검증된 넓은 문자 서식 문자열과 호출 위치
		 * @param[in] args 서식 문자열에 삽입할 인자 목록
		 */
		template <class... TArgs>
		void LogError(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::ERROR_LEVEL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief 서식화한 UTF-8 치명 오류 로그 메시지를 기록합니다.
		 * @tparam TArgs 서식 문자열에 전달할 인자 타입 목록
		 * @param[in] fmt 검증된 UTF-8 서식 문자열과 호출 위치
		 * @param[in] args 서식 문자열에 삽입할 인자 목록
		 */
		template <class... TArgs>
		void LogCritical(FormatAscii<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::CRITICAL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}

		/**
		 * @brief 서식화한 넓은 문자 치명 오류 로그 메시지를 기록합니다.
		 * @tparam TArgs 서식 문자열에 전달할 인자 타입 목록
		 * @param[in] fmt 검증된 넓은 문자 서식 문자열과 호출 위치
		 * @param[in] args 서식 문자열에 삽입할 인자 목록
		 */
		template <class... TArgs>
		void LogCritical(FormatWide<TArgs...> fmt, TArgs&&... args)
		{
			Log(Category::CRITICAL, std::format(fmt.text, std::forward<TArgs>(args)...), fmt.location);
		}
	}
}

#ifdef _DEBUG
	/**
	 * @def LOG_TRACE
	 * @brief 디버그 구성에서 추적 수준 로그를 기록합니다.
	 */
	#define LOG_TRACE(...) TUK::Logger::LogTrace(__VA_ARGS__)

	/**
	 * @def LOG_INFO
	 * @brief 디버그 구성에서 정보 수준 로그를 기록합니다.
	 */
	#define LOG_INFO(...) TUK::Logger::LogInfo(__VA_ARGS__)

	/**
	 * @def LOG_WARNING
	 * @brief 디버그 구성에서 경고 수준 로그를 기록합니다.
	 */
	#define LOG_WARNING(...) TUK::Logger::LogWarning(__VA_ARGS__)

	/**
	 * @def LOG_ERROR
	 * @brief 디버그 구성에서 오류 수준 로그를 기록합니다.
	 */
	#define LOG_ERROR(...) TUK::Logger::LogError(__VA_ARGS__)

	/**
	 * @def LOG_CRITICAL
	 * @brief 디버그 구성에서 치명 오류 수준 로그를 기록합니다.
	 */
	#define LOG_CRITICAL(...) TUK::Logger::LogCritical(__VA_ARGS__)
#else
	#define LOG_TRACE(...) ((void)0)
	#define LOG_INFO(...) ((void)0)
	#define LOG_WARNING(...) ((void)0)
	#define LOG_ERROR(...) ((void)0)
	#define LOG_CRITICAL(...) ((void)0)
#endif
