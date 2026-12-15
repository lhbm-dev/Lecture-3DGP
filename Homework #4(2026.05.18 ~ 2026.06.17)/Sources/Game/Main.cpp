/**
 * @file
 * @brief Win32 진입점에서 게임 앱과 엔진을 생성하고 실행 루프를 시작합니다.
 */

#include "Precompiled.hpp"

#include "MyEngine.hpp"
#include "MyGame.hpp"

using namespace TUK;

/**
 * @brief 엔진이 구동할 과제 앱.
 */
static MyGame app;

/**
 * @brief 과제 앱을 구동할 엔진.
 */
static MyEngine engine(app);

/**
 * @brief Win32 애플리케이션 진입점에서 과제 앱 실행 루프를 시작합니다.
 * @param[in] hInstance 운영체제가 전달한 실행 인스턴스 핸들
 * @param[in] hPrevInstance 이전 인스턴스 핸들 (사용하지 않음)
 * @param[in] lpCmdLine 운영체제가 전달한 명령줄 인수 문자열
 * @param[in] nCmdShow 운영체제가 지정한 초기 창 표시 상태
 * @return 앱 종료 코드
 */
INT APIENTRY wWinMain(
	_In_ HINSTANCE     hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR        lpCmdLine,
	_In_ INT           nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	return engine.Run();
}
