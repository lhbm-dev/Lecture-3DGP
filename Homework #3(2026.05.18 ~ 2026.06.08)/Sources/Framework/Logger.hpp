#pragma once

#include <chrono>
#include <format>
#include <print>
#include <string_view>

namespace TUK
{
	namespace Logger
	{
		/**
		 * @enum Level
		 * @brief 로그 메시지의 심각도를 정의합니다.
		 */
		enum class Level
		{
			/**
			 * @brief 세부 실행 추적을 의미합니다.
			 */
			TRACE,

			/**
			 * @brief 일반 실행 정보를 의미합니다.
			 */
			INFO,

			/**
			 * @brief 주의가 필요한 상황을 의미합니다.
			 */
			WARNING,

			/**
			 * @brief 실행 중 발생한 오류를 의미합니다.
			 */
			ERROR_LEVEL,

			/**
			 * @brief 계속 실행하기 어려운 심각한 오류를 의미합니다.
			 */
			CRITICAL
		};

		template <class... Args>
		void Log(Level level, std::wstring_view newFormat, Args&&... args)
		{
			std::wstring levelStr;
			switch (level)
			{
				case Level::TRACE: levelStr = L"TRACE"; break;
				case Level::INFO: levelStr = L"INFO"; break;
				case Level::WARNING: levelStr = L"WARN"; break;
				case Level::ERROR_LEVEL: levelStr = L"ERROR"; break;
				case Level::CRITICAL: levelStr = L"CRIT"; break;
			}

			std::chrono::system_clock::time_point                        now{ std::chrono::system_clock::now() };
			std::chrono::local_time<std::chrono::system_clock::duration> time{ std::chrono::current_zone()->to_local(
				now) };

			std::wstring message{ std::vformat(newFormat, std::make_wformat_args(args...)) };
			std::wstring finalMessage{ std::format(L"[{:%H:%M:%OS}] [{}] {}\n", time, levelStr, message) };

			::WriteConsoleW(
				::GetStdHandle(STD_OUTPUT_HANDLE),
				finalMessage.c_str(),
				static_cast<DWORD>(finalMessage.size()),
				nullptr,
				nullptr);
		}

		template <class... Args>
		void Trace(std::wstring_view newFormat, Args&&... args)
		{
			Log(Level::TRACE, newFormat, std::forward<Args>(args)...);
		}

		template <class... Args>
		void Info(std::wstring_view newFormat, Args&&... args)
		{
			Log(Level::INFO, newFormat, std::forward<Args>(args)...);
		}

		template <class... Args>
		void Warning(std::wstring_view newFormat, Args&&... args)
		{
			Log(Level::WARNING, newFormat, std::forward<Args>(args)...);
		}

		template <class... Args>
		void Error(std::wstring_view newFormat, Args&&... args)
		{
			Log(Level::ERROR_LEVEL, newFormat, std::forward<Args>(args)...);
		}

		template <class... Args>
		void Critical(std::wstring_view newFormat, Args&&... args)
		{
			Log(Level::CRITICAL, newFormat, std::forward<Args>(args)...);
		}
	}
}
