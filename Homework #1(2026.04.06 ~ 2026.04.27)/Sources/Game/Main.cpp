/**
 * @file
 * @brief Win32 애플리케이션의 진입점과 소프트웨어 렌더링 게임 루프를 정의합니다.
 */

#include "Precompiled.hpp"

#include "Framework/Framework.hpp"

#include "Scene_Game.hpp"

using namespace TUK;

/**
 * @brief 과제 앱을 실행합니다.
 * @param hInstance 운영체제가 전달한 실행 인스턴스 핸들
 * @param hPrevInstance 이전 인스턴스 핸들(사용하지 않음)
 * @param lpCmdLine 운영체제가 전달한 명령줄 인수
 * @param nCmdShow 운영체제가 지정한 초기 창 표시 상태
 * @return 초기화 실패 시 -1, 정상 종료 시 0
 */
INT APIENTRY wWinMain(
	_In_ HINSTANCE     hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR        lpCmdLine,
	_In_ INT           nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

#ifdef _DEBUG
	if (AllocConsole())
	{
		FILE* pFile{ nullptr };
		freopen_s(&pFile, "CONOUT$", "w", stdout);
		freopen_s(&pFile, "CONOUT$", "w", stderr);

		Logger::Trace("콘솔 창이 생성되었습니다, 로그를 출력합니다...");
		Logger::Info("로그 출력이 정상적으로 이루어지고 있습니다.");
	}
#endif

	// 윈도우 초기화.
	Logger::Trace("윈도우 초기화가 진행 중입니다...");
	{
		Window::Options options{ .hInstance = hInstance,
								 .className = L"Homework #1 Class",
								 .title = L"Homework #1",
								 .x = CW_USEDEFAULT,
								 .y = CW_USEDEFAULT,
								 .width = 1280,
								 .height = 720,
								 .isFullscreen = false,
								 .isResizable = false,
								 .isBorderless = false,
								 .isVSync = false };

		if (!Window::Initialize(options))
		{
			Logger::Critical("윈도우 초기화에 실패했습니다! 오류 코드: %d", GetLastError());
			return -1;
		}

		Logger::Info("윈도우 초기화가 완료되었습니다.");
	}

	// 렌더러 초기화.
	Logger::Trace("렌더러 초기화가 진행 중입니다...");
	{
		Renderer::Options options{ .hWnd = Window::GetHWND(),
								   .width = 1280,
								   .height = 720,
								   .clearColor = ColorRGBA::GetBlack() };

		if (!Renderer::Initialize(options))
		{
			Logger::Critical("렌더러 초기화에 실패했습니다! 오류 코드: %d", GetLastError());
			return -1;
		}

		Renderer::SetPolygonMode(Renderer::PolygonMode::SOLID);

		Logger::Info("렌더러 초기화가 완료되었습니다.");
	}

	Timer::Initialize();

	Scene_Game scene;
	scene.Load();

	while (!Window::ShouldClose())
	{
		Input::Update();
		Timer::Update();

		Window::PollEvent();

#if defined(_DEBUG)
		// 디버그 빌드에서는 창 제목에 초당 프레임 수를 표시합니다.
		WCHAR title[256];
		swprintf_s(title, L"Homework #1 - FPS: %.1f", Timer::GetFPS());

		Window::SetTitle(title);

		if (Input::IsKeyPressed(VK_RETURN))
		{
			if (Renderer::GetPolygonMode() == Renderer::PolygonMode::SOLID)
			{
				Renderer::SetPolygonMode(Renderer::PolygonMode::WIRE);
				Logger::Info("폴리곤 모드가 와이어프레임으로 변경되었습니다.");
			}
			else
			{
				Renderer::SetPolygonMode(Renderer::PolygonMode::SOLID);
				Logger::Info("폴리곤 모드가 솔리드로 변경되었습니다.");
			}
		}
#endif

		scene.Update();
		Renderer::Reset();
		scene.Render();
		Renderer::Present();
	}

	scene.Unload();

	Renderer::Terminate();
	Window::Terminate();

	return 0;
}
