/**
 * @file
 * @brief Win32 창 클래스 등록과 디스플레이 생성·조회·정리 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "DisplaySubsystem.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Engine.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"
#include "../Core/Types.hpp"

#include "DisplayEvents.hpp"
#include "EventSubsystem.hpp"
#include "InputEvents.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 시스템 컨텍스트를 저장하는 창 추가 데이터의 오프셋.
		 */
		constexpr I32 CONTEXT_OFFSET = 0;

		/**
		 * @struct WindowCreateParams
		 * @brief Win32 창 생성 시 창 프로시저에 전달할 디스플레이와 실행 컨텍스트를 정의합니다.
		 */
		struct WindowCreateParams
		{
			/**
			 * @brief 새로 생성되는 창에 연결할 디스플레이.
			 */
			Display* display;

			/**
			 * @brief 창 프로시저에서 서브시스템에 접근할 실행 컨텍스트.
			 */
			SystemContext* context;
		};

		/**
		 * @brief 지정한 Win32 창의 추가 데이터 슬롯에 포인터 값을 기록합니다.
		 * @param[in] hWnd 포인터를 기록할 Win32 창 핸들
		 * @param[in] index 기록할 창 추가 데이터 슬롯 인덱스
		 * @param[in] pointer 슬롯에 저장할 포인터 값
		 * @return 슬롯 기록 성공 여부
		 */
		[[nodiscard]] bool SetWindowPointer(HWND hWnd, I32 index, const void* pointer) noexcept
		{
			SetLastError(ERROR_SUCCESS);
			return SetWindowLongPtrW(hWnd, index, reinterpret_cast<LONG_PTR>(pointer)) != 0 ||
				   GetLastError() == ERROR_SUCCESS;
		}
	}

	LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
	{
		ASSERT_FMT(hWnd, "hWnd가 nullptr입니다.");

		if (message == WM_NCCREATE)
		{
			const CREATESTRUCTW* creation = reinterpret_cast<const CREATESTRUCTW*>(lParam);
			ASSERT_FMT(creation, "creation이 nullptr입니다.");

			const auto* params = static_cast<const WindowCreateParams*>(creation->lpCreateParams);
			if (!params || !params->display || !params->context)
			{
				return FALSE;
			}

			if (!SetWindowPointer(hWnd, CONTEXT_OFFSET, params->context))
			{
				return FALSE;
			}

			if (!SetWindowPointer(hWnd, GWLP_USERDATA, params->display))
			{
				SetWindowLongPtrW(hWnd, CONTEXT_OFFSET, 0);
				return FALSE;
			}

			params->display->hWnd = hWnd;

			return DefWindowProcW(hWnd, message, wParam, lParam);
		}

		Display* display = reinterpret_cast<Display*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
		if (!display)
		{
			return DefWindowProcW(hWnd, message, wParam, lParam);
		}

		const auto*     context = reinterpret_cast<const SystemContext*>(GetWindowLongPtrW(hWnd, CONTEXT_OFFSET));
		EventSubsystem* eventSubsystem = context ? context->GetEngineSubsystem<EventSubsystem>() : nullptr;

		switch (message)
		{
			case WM_ACTIVATEAPP:
			{
				if (eventSubsystem)
				{
					eventSubsystem->PushEvent(InputActivationEvent{ display, static_cast<bool>(wParam) });
				}

				return DefWindowProcW(hWnd, message, wParam, lParam);
			}
			case WM_CREATE:
			{
				if (eventSubsystem)
				{
					eventSubsystem->PushEvent(DisplayCreateEvent{ display });
				}

				return 0;
			}
			case WM_SIZE:
			{
				if (eventSubsystem)
				{
					eventSubsystem->PushEvent(
						DisplayResizeEvent{ display, Vector2D<I32>{ LOWORD(lParam), HIWORD(lParam) } });
				}

				return 0;
			}
			case WM_MOVE:
			{
				if (eventSubsystem)
				{
					eventSubsystem->PushEvent(
						DisplayMoveEvent{ display, Vector2D<I32>{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) } });
				}

				return 0;
			}
			case WM_SETFOCUS: [[fallthrough]];
			case WM_KILLFOCUS:
			{
				if (eventSubsystem)
				{
					eventSubsystem->PushEvent(DisplayFocusEvent{ display, message == WM_SETFOCUS });
				}

				return 0;
			}
			case WM_CLOSE:
			{
				display->SetShouldClose(true);
				if (eventSubsystem)
				{
					eventSubsystem->PushEvent(DisplayCloseEvent{ display });
				}

				return DefWindowProcW(hWnd, message, wParam, lParam);
			}
			case WM_DESTROY:
			{
				if (eventSubsystem)
				{
					eventSubsystem->PushEvent(DisplayDestroyEvent{ display->GetID() });
				}

				return 0;
			}
			case WM_NCDESTROY:
			{
				SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
				SetWindowLongPtrW(hWnd, CONTEXT_OFFSET, 0);
				display->hWnd = nullptr;
				return 0;
			}
			default:
			{
				return DefWindowProcW(hWnd, message, wParam, lParam);
			}
		}

		std::unreachable();
	}

	SystemStatus DisplaySubsystem::OnStartup([[maybe_unused]] SystemContext& context)
	{
		LoadStringW(instance, IDS_WNDCLASS, wndClassName, static_cast<I32>(std::size(wndClassName)));

		WNDCLASSEXW windowClass{};
		windowClass.cbSize = sizeof(windowClass);
		windowClass.cbWndExtra = sizeof(LONG_PTR);
		windowClass.lpfnWndProc = WindowProc;
		windowClass.hInstance = instance;
		windowClass.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(IDI_HOMEWORK06));
		windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
		windowClass.lpszClassName = wndClassName;
		windowClass.hIconSm = windowClass.hIcon;

		wndClass = RegisterClassExW(&windowClass);
		if (wndClass == 0)
		{
			LOG_ERROR("윈도우 클래스 등록에 실패했습니다 (Win32 오류: {}).", GetLastError());
			return SystemStatus::FAILURE;
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus DisplaySubsystem::OnPreTick([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus DisplaySubsystem::OnTick([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus DisplaySubsystem::OnPostTick([[maybe_unused]] SystemContext& context)
	{
		const USize removed = std::erase_if(
			displays,
			[](const std::unique_ptr<Display>& display)
			{
				return display->ShouldClose();
			});
		if (removed != 0 && displays.empty())
		{
			return SystemStatus::SUCCESS;
		}

		return SystemStatus::CONTINUE;
	}

	void DisplaySubsystem::OnShutdown([[maybe_unused]] SystemContext& context)
	{
		displays.clear();
		if (wndClass)
		{
			UnregisterClassW(wndClassName, instance);
			wndClass = 0;
		}

		instance = nullptr;
	}

	std::expected<Display*, std::string> DisplaySubsystem::CreateDisplay(
		SystemContext&        context,
		const DisplayOptions& options) noexcept
	{
		std::unique_ptr<Display> newWindow = std::make_unique<Display>(nullptr);
		WindowCreateParams       params{ newWindow.get(), &context };

		HWND hWnd = CreateWindowExW(
			options.styleEx,
			wndClassName,
			options.caption,
			options.style,
			options.position.GetX(),
			options.position.GetY(),
			options.size.GetX(),
			options.size.GetY(),
			nullptr,
			nullptr,
			instance,
			&params);

		if (!hWnd)
		{
			return std::unexpected(std::format("윈도우 생성에 실패했습니다 (Win32 오류: {}).", GetLastError()));
		}

		Display* pointer = newWindow.get();
		displays.push_back(std::move(newWindow));

		ShowWindow(hWnd, options.show);
		UpdateWindow(hWnd);

		return pointer;
	}

	void DisplaySubsystem::DestroyDisplay(Display* display) noexcept
	{
		ASSERT_FMT(display, "삭제할 디스플레이가 nullptr입니다.");

		std::erase_if(
			displays,
			[display](const std::unique_ptr<Display>& item)
			{
				return item.get() == display;
			});
	}

	USize DisplaySubsystem::GetDisplayCount() const noexcept
	{
		return displays.size();
	}

	Display* DisplaySubsystem::GetDisplay(USize index) noexcept
	{
		return index < displays.size() ? displays[index].get() : nullptr;
	}

	const Display* DisplaySubsystem::GetDisplay(USize index) const noexcept
	{
		return index < displays.size() ? displays[index].get() : nullptr;
	}

	Display* DisplaySubsystem::FindDisplayByHWND(HWND hWnd) noexcept
	{
		const auto result = std::ranges::find_if(
			displays,
			[hWnd](const auto& display)
			{
				return display->GetHWND() == hWnd;
			});
		return result != displays.end() ? result->get() : nullptr;
	}

	const Display* DisplaySubsystem::FindDisplayByHWND(HWND hWnd) const noexcept
	{
		const auto result = std::ranges::find_if(
			displays,
			[hWnd](const auto& display)
			{
				return display->GetHWND() == hWnd;
			});
		return result != displays.end() ? result->get() : nullptr;
	}

	Display* DisplaySubsystem::FindDisplayByID(Display::ID id) noexcept
	{
		const auto result = std::ranges::find_if(
			displays,
			[id](const auto& display)
			{
				return display->GetID() == id;
			});
		return result != displays.end() ? result->get() : nullptr;
	}

	const Display* DisplaySubsystem::FindDisplayByID(Display::ID id) const noexcept
	{
		const auto result = std::ranges::find_if(
			displays,
			[id](const auto& display)
			{
				return display->GetID() == id;
			});
		return result != displays.end() ? result->get() : nullptr;
	}

	bool DisplaySubsystem::IsDisplayValid(const Display* display) const noexcept
	{
		if (!display)
		{
			return false;
		}

		return std::ranges::any_of(
			displays,
			[display](const auto& item)
			{
				return item.get() == display;
			});
	}

	bool DisplaySubsystem::IsDisplayValid(HWND hWnd) const noexcept
	{
		return FindDisplayByHWND(hWnd) != nullptr;
	}

	bool DisplaySubsystem::IsDisplayValid(Display::ID id) const noexcept
	{
		return FindDisplayByID(id) != nullptr;
	}
}
