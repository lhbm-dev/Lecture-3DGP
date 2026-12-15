/**
 * @file
 * @brief 콘솔 창에 심각도별 진단 로그를 출력하는 정적 로거 클래스를 선언합니다.
 */

#pragma once

namespace TUK
{
	/**
	 * @class Logger
	 * @brief 메시지의 심각도에 따라 진단 로그를 기록합니다.
	 */
	class Logger
	{
		STATIC_CLASS(Logger)
	public:
		/**
		 * @brief TRACE 수준의 세부 추적 로그를 출력합니다.
		 * @param[in] format 출력할 서식 문자열
		 */
		static void Trace(const char* format, ...);

		/**
		 * @brief INFO 수준의 일반 정보 로그를 출력합니다.
		 * @param[in] format 출력할 서식 문자열
		 */
		static void Info(const char* format, ...);

		/**
		 * @brief WARNING 수준의 경고 로그를 출력합니다.
		 * @param[in] format 출력할 서식 문자열
		 */
		static void Warning(const char* format, ...);

		/**
		 * @brief ERROR 수준의 오류 로그를 출력합니다.
		 * @param[in] format 출력할 서식 문자열
		 */
		static void Error(const char* format, ...);

		/**
		 * @brief CRITICAL 수준의 치명적 오류 로그를 출력합니다.
		 * @param[in] format 출력할 서식 문자열
		 */
		static void Critical(const char* format, ...);

	private:
		/**
		 * @brief 지정한 심각도 표시와 색상으로 로그 메시지를 콘솔에 출력합니다.
		 * @param[in] level 로그 심각도 표시 문자열
		 * @param consoleColor 콘솔 텍스트 색상 속성
		 * @param[in] format 출력할 서식 문자열
		 * @param args 서식 문자열에 바인딩할 가변 인자 목록
		 */
		static void Log(const char* level, WORD consoleColor, const char* format, va_list args);
	};
}
