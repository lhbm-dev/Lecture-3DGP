#pragma once

namespace TUK
{
	/**
	 * @class Logger
	 * @brief 메시지의 심각도에 따라 진단 로그를 기록합니다.
	 */
	class Logger
	{
		/**
		 * @brief `Logger`.
		 */
		STATIC_CLASS(Logger)
	public:
		/**
		 * @brief `Trace`를 처리합니다.
		 * @param[in] format 형식
		 */
		static void Trace(const char* format, ...);

		/**
		 * @brief `Info`를 처리합니다.
		 * @param[in] format 형식
		 */
		static void Info(const char* format, ...);

		/**
		 * @brief `Warning`를 처리합니다.
		 * @param[in] format 형식
		 */
		static void Warning(const char* format, ...);

		/**
		 * @brief 오류를 처리합니다.
		 * @param[in] format 형식
		 */
		static void Error(const char* format, ...);

		/**
		 * @brief `Critical`를 처리합니다.
		 * @param[in] format 형식
		 */
		static void Critical(const char* format, ...);

	private:
		/**
		 * @brief `Log`를 처리합니다.
		 * @param[in] level 레벨
		 * @param consoleColor 콘솔 색상
		 * @param[in] format 형식
		 * @param args 호출 대상에 전달할 인자 목록
		 */
		static void Log(const char* level, WORD consoleColor, const char* format, va_list args);
	};
}
