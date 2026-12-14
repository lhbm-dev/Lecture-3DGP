/**
 * @file
 * @brief 로그 메시지의 형식 지정과 표준 로그 스트림 및 디버그 출력 기록을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Logger.hpp"

#include <cstddef>
#include <format>
#include <iostream>
#include <string>
#include <syncstream>
#include <utility>

#include <Windows.h>

namespace TUK
{
	namespace
	{
		/**
		 * @brief 지정한 로그 수준의 표시 이름을 반환합니다.
		 * @param[in] level 표시 이름을 조회할 로그 수준
		 * @return 로그 줄의 접두사에 표시할 수준 이름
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
		 * @brief 지정한 UTF-8 문자열을 Windows 넓은 문자 문자열로 변환합니다.
		 * @param[in] utf8 변환할 UTF-8 문자열
		 * @return 변환한 문자열, 입력이 비어 있거나 변환에 실패하면 빈 문자열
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
		 * @brief 지정한 넓은 문자 문자열을 UTF-8 문자열로 변환합니다.
		 * @param[in] wide 변환할 Windows 넓은 문자 문자열
		 * @return 변환한 UTF-8 문자열, 입력이 비어 있거나 변환에 실패하면 빈 문자열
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

	void Logger::Log(Category level, std::string_view message, const std::source_location& location)
	{
		const std::string line = std::format(
			"[{}] {} ({}:{})\n",
			GetCategoryName(level),
			message,
			location.file_name(),
			location.line());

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
