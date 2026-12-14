/**
 * @file
 * @brief 로그 시각 및 심각도 출력 보조 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Common.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 로그 심각도 등급에 대응하는 영문 표시 문자열을 반환합니다.
		 * @param[in] level 변환할 로그 심각도 등급
		 * @return 로그 출력에 사용할 영문 등급 문자열
		 */
		[[nodiscard]] constexpr std::string_view GetCategoryName(Logger::Category level) noexcept
		{
			switch (level)
			{
				case Logger::Category::TRACE: return "TRACE";
				case Logger::Category::INFO: return "INFO";
				case Logger::Category::WARNING: return "WARNING";
				case Logger::Category::ERROR_LEVEL: return "ERROR";
				case Logger::Category::CRITICAL: return "CRITICAL";
				default: break;
			}

			std::unreachable();
		}

		/**
		 * @brief UTF-8 문자열을 Win32 디버그 출력용 와이드 문자열로 변환합니다.
		 * @param[in] utf8 변환할 UTF-8 문자열 뷰
		 * @return 변환된 와이드 문자열, 비어 있거나 변환할 수 없으면 빈 문자열
		 */
		[[nodiscard]] std::wstring AsciiToWide(std::string_view utf8)
		{
			if (utf8.empty())
			{
				return {};
			}

			const I32 size = static_cast<I32>(utf8.size());
			const I32 length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, utf8.data(), size, nullptr, 0);
			if (length <= 0)
			{
				return {};
			}

			std::wstring wide(static_cast<USize>(length), L'\0');
			MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, utf8.data(), size, wide.data(), length);
			return wide;
		}

		/**
		 * @brief 와이드 문자열을 콘솔 로그 출력용 UTF-8 문자열로 변환합니다.
		 * @param[in] wide 변환할 와이드 문자열 뷰
		 * @return 변환된 UTF-8 문자열, 비어 있거나 변환할 수 없으면 빈 문자열
		 */
		[[nodiscard]] std::string WideToAscii(std::wstring_view wide)
		{
			if (wide.empty())
			{
				return {};
			}

			const I32 size = static_cast<I32>(wide.size());
			const I32 length =
				WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, wide.data(), size, nullptr, 0, nullptr, nullptr);
			if (length <= 0)
			{
				return {};
			}

			std::string utf8(static_cast<USize>(length), '\0');
			WideCharToMultiByte(
				CP_UTF8,
				WC_ERR_INVALID_CHARS,
				wide.data(),
				size,
				utf8.data(),
				length,
				nullptr,
				nullptr);
			return utf8;
		}
	}

	namespace Random
	{
		namespace
		{
			/**
			 * @brief 전역 난수 함수들이 공유하는 메르센 트위스터 난수 엔진.
			 */
			std::mt19937 generator{ std::random_device{}() };
		}

		I32 RandInt(I32 min, I32 max)
		{
			ASSERT_FMT(min <= max, "난수 범위의 min은 max 이하여야 합니다.");

			if (min == max)
			{
				return min;
			}

			std::uniform_int_distribution<I32> distribution(min, max);
			return distribution(generator);
		}

		F32 RandFloat(F32 min, F32 max)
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

	void Logger::Log(Category level, std::string_view message, const std::source_location& location)
	{
		const std::string line =
			std::format("[{}] {} ({}:{})\n", GetCategoryName(level), message, location.file_name(), location.line());

		std::osyncstream(std::clog) << line << std::flush;

		const std::wstring wideLine = AsciiToWide(line);
		if (!wideLine.empty())
		{
			OutputDebugStringW(wideLine.c_str());
		}
	}

	void Logger::Log(Category level, std::wstring_view message, const std::source_location& location)
	{
		const std::string utf8Message = WideToAscii(message);
		const std::string line = std::format(
			"[{}] {} ({}:{})\n",
			GetCategoryName(level),
			utf8Message,
			location.file_name(),
			location.line());

		std::osyncstream(std::clog) << line << std::flush;

		const std::wstring wideLine = AsciiToWide(line);
		if (!wideLine.empty())
		{
			OutputDebugStringW(wideLine.c_str());
		}
	}
}
