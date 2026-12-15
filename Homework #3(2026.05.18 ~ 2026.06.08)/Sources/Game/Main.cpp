/**
 * @file
 * @brief 윈도우 애플리케이션의 진입점과 기본 창 메시지 처리 루프를 정의합니다.
 */

#include "Precompiled.hpp"

#include <fcntl.h>
#include <io.h>

#include "Framework/Framework.hpp"

#include "Scene_Level0.hpp"
#include "Scene_Level1.hpp"
#include "Scene_Level2.hpp"
#include "Scene_Level3.hpp"
#include "Scene_Title.hpp"

using namespace TUK;

LRESULT CALLBACK WndProc(_In_ HWND hWnd, _In_ UINT uMsg, _In_ WPARAM wParam, _In_ LPARAM lParam)
{
	if (uMsg == WM_DESTROY)
	{
		::PostQuitMessage(0);
		return 0;
	}

	return ::DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

HWND mainWindow{ nullptr };

/**
 * @brief 과제 창을 등록하고 생성할 때 사용하는 창 클래스 이름.
 */
constexpr LPCWSTR WindowClassName{ L"Homework #3 Class" };

/**
 * @brief 과제 창의 제목 표시줄에 표시할 이름.
 */
constexpr LPCWSTR WindowTitle{ L"Homework #3(2026.05.18 ~ 2026.06.08)" };

/**
 * @brief 과제 창을 생성할 때 지정하는 너비.
 */
constexpr int WindowWidth{ 800 };

/**
 * @brief 과제 창을 생성할 때 지정하는 높이.
 */
constexpr int WindowHeight{ 600 };

/**
 * @brief 크기 조절과 최대화를 막는 과제 창 스타일.
 */
constexpr DWORD WindowStyle{ WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX };

bool isRunning{ false };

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

#if defined(_DEBUG)
	assert(::AllocConsole());

	FILE* consoleStream{ nullptr };
	freopen_s(&consoleStream, "CONOUT$", "w", stdout);
	freopen_s(&consoleStream, "CONOUT$", "w", stderr);

	Logger::Info(L"Console output initialized.");
#endif

	WNDCLASSEXW wndClass{};
	wndClass.cbSize = sizeof(WNDCLASSEXW);
	wndClass.style = CS_HREDRAW | CS_VREDRAW;
	wndClass.lpfnWndProc = WndProc;
	wndClass.hInstance = hInstance;
	wndClass.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
	wndClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
	wndClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
	wndClass.lpszClassName = WindowClassName;
	::RegisterClassExW(&wndClass);

	const int screenWidth{ ::GetSystemMetrics(SM_CXSCREEN) };
	const int screenHeight{ ::GetSystemMetrics(SM_CYSCREEN) };
	const int windowPosX{ (screenWidth - WindowWidth) / 2 };
	const int windowPosY{ (screenHeight - WindowHeight) / 2 };

	mainWindow = ::CreateWindowExW(
		0,
		WindowClassName,
		WindowTitle,
		WindowStyle,
		windowPosX,
		windowPosY,
		WindowWidth,
		WindowHeight,
		nullptr,
		nullptr,
		hInstance,
		nullptr);

	if (mainWindow == nullptr)
	{
		Logger::Critical(L"Failed to create the main window.");
		return -1;
	}

	if (!::IsWindowVisible(mainWindow))
	{
		::ShowWindow(mainWindow, nCmdShow);
		::UpdateWindow(mainWindow);
	}

	Logger::Info(L"RenderSystem initialization started.");
	if (!RenderSystem::GetInstance().Initialize(mainWindow))
	{
		Logger::Critical(L"RenderSystem initialization failed. Exiting program.");
		return -1;
	}

	Logger::Info(L"RenderSystem initialization completed.");

	Logger::Info(L"ResourceSystem initialization started.");
	ResourceSystem::GetInstance().Initialize();
	Logger::Info(L"ResourceSystem initialization completed.");

	SceneSystem::GetInstance().AddScene(L"Title", std::make_unique<Scene_Title>());
	SceneSystem::GetInstance().AddScene(L"Level0", std::make_unique<Scene_Level0>());
	SceneSystem::GetInstance().AddScene(L"Level1", std::make_unique<Scene_Level1>());
	SceneSystem::GetInstance().AddScene(L"Level2", std::make_unique<Scene_Level2>());
	SceneSystem::GetInstance().AddScene(L"Level3", std::make_unique<Scene_Level3>());
	SceneSystem::GetInstance().LoadScene(L"Title");

	Logger::Info(L"InputSystem initialization started.");
	InputSystem::GetInstance().Reset();
	Logger::Info(L"InputSystem initialization completed.");

	Logger::Info(L"PhysicsSystem initialization started.");
	PhysicsSystem::GetInstance().Reset();
	Logger::Info(L"PhysicsSystem initialization completed.");

	Logger::Info(L"TimeSystem initialization started.");
	TimeSystem::GetInstance().Reset();
	Logger::Info(L"TimeSystem initialization completed.");

	isRunning = true;

	MSG msg;
	while (isRunning)
	{
		while (::PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
			{
				isRunning = false;
				break;
			}

			::TranslateMessage(&msg);
			::DispatchMessageW(&msg);
		}

		if (!isRunning)
		{
			break;
		}

		TimeSystem& timeSystem{ TimeSystem::GetInstance() };
		timeSystem.Tick();

		while (timeSystem.GetFixedTime() >= timeSystem.GetFixedDeltaTime())
		{
			PhysicsSystem::GetInstance().Update();
			if (SceneSystem::GetInstance().IsQuitRequested())
			{
				isRunning = false;
				break;
			}

			SceneSystem::GetInstance().FixedUpdate();
			if (SceneSystem::GetInstance().IsQuitRequested())
			{
				isRunning = false;
				break;
			}

			timeSystem.GetFixedTime() -= timeSystem.GetFixedDeltaTime();
		}

		if (!isRunning)
		{
			break;
		}

		InputSystem::GetInstance().Update();
		SceneSystem::GetInstance().Update();
		if (SceneSystem::GetInstance().IsQuitRequested())
		{
			isRunning = false;
			break;
		}

		SceneSystem::GetInstance().Render();
	}

	SceneSystem::GetInstance().Release();
	ResourceSystem::GetInstance().Release();
	RenderSystem::GetInstance().Release();

	if (mainWindow != nullptr && ::IsWindow(mainWindow))
	{
		::DestroyWindow(mainWindow);
		mainWindow = nullptr;
	}

	::UnregisterClassW(wndClass.lpszClassName, wndClass.hInstance);

	return 0;
}
