/**
 * @file
 * @brief 게임과 엔진을 생성하고 실행 결과를 반환하는 Win32 진입점을 정의합니다.
 */

#include "Precompiled.hpp"

#include "Core/MyEngine.hpp"
#include "Core/MyGame.hpp"

#include "Framework/Core.hpp"

using namespace TUK;

/**
 * @brief 과제 앱을 실행합니다.
 * @param[in] hInstance 운영체제가 전달한 실행 인스턴스 핸들
 * @param[in] hPrevInstance 이전 인스턴스 핸들(사용하지 않음)
 * @param[in] lpCmdLine 운영체제가 전달한 명령줄 인수
 * @param[in] nCmdShow 초기 창 표시 상태(사용하지 않음)
 * @return 앱 종료 코드
 */
INT APIENTRY
_tWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPTSTR lpCmdLine, _In_ INT nCmdShow)
{
	UNREFERENCED_PARAMETER(hInstance);
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(nCmdShow);
	UNREFERENCED_PARAMETER(lpCmdLine);

#ifdef _DEBUG
	AllocConsole();
	SetConsoleOutputCP(CP_UTF8);

	FILE* pFile{ nullptr };
	freopen_s(&pFile, "CONOUT$", "w", stdout);
	freopen_s(&pFile, "CONOUT$", "w", stderr);

	LOG_INFO("디버그 콘솔이 활성화되었습니다.");
#endif

	I32 exitCode = 0;
	{
		MyGame   app;
		MyEngine engine;
		exitCode = engine.Run(&app);
	}

	return exitCode;
}
