/**
 * @file
 * @brief Win32 창 생성·메시지 펌핑·정리를 담당하는 `DisplaySubsystem` 클래스를 선언합니다.
 */

#pragma once

#include <expected>
#include <functional>
#include <memory>
#include <ranges>
#include <string>
#include <vector>

#include "../Core/Common.hpp"
#include "../Core/EngineSubsystem.hpp"

#include "Display.hpp"
#include "DisplayOptions.hpp"

namespace TUK
{
	LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

	/**
	 * @class DisplaySubsystem
	 * @brief Win32 창 클래스 등록, 창 생성 및 메시지 처리를 담당합니다.
	 */
	class DisplaySubsystem : public EngineSubsystem
	{
	public:
		DisplaySubsystem() noexcept;
		~DisplaySubsystem() noexcept override = default;

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @return 윈도우 클래스 등록 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus OnStartup() override;

		/**
		 * @brief 프레임의 엔진 처리 시작 시 호출됩니다.
		 * @return 계속 진행 상태
		 */
		SystemStatus OnPreTick() override;

		/**
		 * @brief 앱의 프레임 갱신에 앞서 엔진의 일반 처리 단계에서 호출됩니다.
		 * @return 계속 진행 상태
		 */
		SystemStatus OnTick() override;

		/**
		 * @brief 앱의 프레임 갱신이 끝난 뒤 호출됩니다.
		 * @return 마지막 디스플레이가 닫히면 정상 종료, 아니면 계속 진행
		 */
		SystemStatus OnPostTick() override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 */
		void OnShutdown() override;

		/**
		 * @brief 지정한 옵션에 맞춰 창을 생성하고 디스플레이를 등록합니다.
		 * @param[in] options 새 창의 크기와 표시 방식을 정할 옵션
		 * @return 등록한 디스플레이, 창 생성에 실패하면 오류 메시지
		 */
		std::expected<Display*, std::string> CreateDisplay(const DisplayOptions& options) noexcept;

		/**
		 * @brief 지정한 디스플레이를 닫고 등록 목록에서 제거합니다.
		 * @param[in,out] display 닫고 등록을 해제할 디스플레이
		 */
		void DestroyDisplay(Display& display) noexcept;

		/**
		 * @brief 등록된 디스플레이 포인터 뷰를 반환합니다.
		 * @return 등록된 디스플레이 포인터들을 순회하는 뷰
		 */
		[[nodiscard]] auto GetDisplays() noexcept;

		/**
		 * @brief 등록된 디스플레이의 읽기 전용 포인터 뷰를 반환합니다.
		 * @return 등록된 디스플레이 상수 포인터들을 순회하는 뷰
		 */
		[[nodiscard]] const auto GetDisplays() const noexcept;

		/**
		 * @brief 현재 등록된 디스플레이의 수를 반환합니다.
		 * @return 현재 등록된 디스플레이 수
		 */
		[[nodiscard]] USize GetDisplayCount() const noexcept;

		/**
		 * @brief 등록 목록에서 지정한 위치의 디스플레이를 조회합니다.
		 * @param[in] index 등록 목록에서 조회할 인덱스
		 * @return 지정한 위치에 등록된 디스플레이 참조
		 */
		[[nodiscard]] Display& GetDisplay(USize index) noexcept;

		/**
		 * @brief 등록 목록에서 지정한 위치의 읽기 전용 디스플레이를 조회합니다.
		 * @param[in] index 등록 목록에서 조회할 인덱스
		 * @return 지정한 위치에 등록된 디스플레이 상수 참조
		 */
		[[nodiscard]] const Display& GetDisplay(USize index) const noexcept;

		/**
		 * @brief 지정한 Win32 창 핸들에 해당하는 디스플레이를 조회합니다.
		 * @param[in] hWnd 조회할 Win32 창 핸들
		 * @return 일치하는 디스플레이의 포인터
		 * @retval nullptr 일치하는 디스플레이가 없는 경우
		 */
		[[nodiscard]] Display* FindDisplayByHWND(HWND hWnd) noexcept;

		/**
		 * @brief 지정한 Win32 창 핸들에 해당하는 디스플레이를 조회합니다.
		 * @param[in] hWnd 조회할 Win32 창 핸들
		 * @return 일치하는 디스플레이의 상수 포인터
		 * @retval nullptr 일치하는 디스플레이가 없는 경우
		 */
		[[nodiscard]] const Display* FindDisplayByHWND(HWND hWnd) const noexcept;

		/**
		 * @brief 지정한 디스플레이 식별자에 해당하는 디스플레이를 조회합니다.
		 * @param[in] id 조회할 디스플레이 고유 식별자
		 * @return 일치하는 디스플레이의 포인터
		 * @retval nullptr 일치하는 디스플레이가 없는 경우
		 */
		[[nodiscard]] Display* FindDisplayByID(Display::ID id) noexcept;

		/**
		 * @brief 지정한 디스플레이 식별자에 해당하는 디스플레이를 조회합니다.
		 * @param[in] id 조회할 디스플레이 고유 식별자
		 * @return 일치하는 디스플레이의 상수 포인터
		 * @retval nullptr 일치하는 디스플레이가 없는 경우
		 */
		[[nodiscard]] const Display* FindDisplayByID(Display::ID id) const noexcept;

		/**
		 * @brief 지정한 디스플레이가 등록되어 있는지 확인합니다.
		 * @param[in] display 등록 여부를 확인할 디스플레이
		 * @return 동일한 디스플레이의 등록 여부
		 */
		[[nodiscard]] bool IsDisplayValid(const Display& display) const noexcept;

		/**
		 * @brief 지정한 창 핸들에 대응하는 디스플레이가 등록되어 있는지 확인합니다.
		 * @param[in] hWnd 디스플레이를 식별할 창 핸들
		 * @return 해당 창 핸들에 대응하는 디스플레이의 등록 여부
		 */
		[[nodiscard]] bool IsDisplayValid(HWND hWnd) const noexcept;

		/**
		 * @brief 지정한 식별자의 디스플레이가 등록되어 있는지 확인합니다.
		 * @param[in] id 등록 여부를 확인할 디스플레이 식별자
		 * @return 지정한 식별자의 디스플레이 등록 여부
		 */
		[[nodiscard]] bool IsDisplayValid(Display::ID id) const noexcept;

	private:
		/**
		 * @brief Win32 창 클래스 이름 버퍼의 최대 길이.
		 */
		static constexpr USize WNDCLASS_NAME_LENGTH = 256;

		/**
		 * @brief 현재 모듈의 Win32 애플리케이션 인스턴스 핸들.
		 */
		HINSTANCE instance;

		/**
		 * @brief 윈도우 클래스 이름.
		 */
		WCHAR wndClassName[WNDCLASS_NAME_LENGTH];

		/**
		 * @brief 새 창을 생성할 때 사용하는 등록된 창 클래스 식별자.
		 */
		ATOM wndClass;

		/**
		 * @brief 해당 서브시스템에 등록된 디스플레이 목록.
		 */
		std::vector<std::unique_ptr<Display>> displays;
	};

	inline DisplaySubsystem::DisplaySubsystem() noexcept
		: EngineSubsystem(10)
		, instance(GetModuleHandleW(nullptr))
		, wndClassName{}
		, wndClass{}
	{
	}

	inline auto DisplaySubsystem::GetDisplays() noexcept
	{
		return displays | std::views::transform(
							  [](const std::unique_ptr<Display>& displayPtr) -> Display*
							  {
								  return displayPtr.get();
							  });
	}

	inline const auto DisplaySubsystem::GetDisplays() const noexcept
	{
		return displays | std::views::transform(
							  [](const std::unique_ptr<Display>& displayPtr) -> const Display*
							  {
								  return displayPtr.get();
							  });
	}
}
