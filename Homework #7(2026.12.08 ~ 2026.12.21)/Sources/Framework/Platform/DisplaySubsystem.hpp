/**
 * @file
 * @brief Win32 창 클래스 등록과 디스플레이 생성·조회·정리 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/EngineSubsystem.hpp"
#include "../Core/Types.hpp"

#include "Display.hpp"
#include "DisplayOptions.hpp"

namespace TUK
{
	/**
	 * @brief Win32 창 메시지를 처리하고 대응하는 디스플레이·입력 이벤트를 발행합니다.
	 * @param[in] hWnd 메시지를 수신한 Win32 창 핸들
	 * @param[in] message 수신한 Win32 메시지 코드
	 * @param[in] wParam 메시지의 첫 번째 추가 매개변수
	 * @param[in] lParam 메시지의 두 번째 추가 매개변수
	 * @return 메시지 처리 결과 값
	 */
	LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

	/**
	 * @class DisplaySubsystem
	 * @brief Win32 창 클래스 등록과 디스플레이 생성·조회·정리 기능을 제공합니다.
	 */
	class DisplaySubsystem : public EngineSubsystem
	{
	public:
		DisplaySubsystem() noexcept;

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return Win32 창 클래스 등록 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus OnStartup([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 프레임의 엔진 처리 시작 시 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 계속 진행 상태
		 */
		SystemStatus OnPreTick([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 앱의 프레임 갱신에 앞서 엔진의 일반 처리 단계에서 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 계속 진행 상태
		 */
		SystemStatus OnTick([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 앱의 프레임 갱신이 끝난 뒤 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 마지막 디스플레이가 닫히면 정상 종료, 아니면 계속 진행
		 */
		SystemStatus OnPostTick([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnShutdown([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 지정한 옵션에 맞춰 창을 생성하고 디스플레이를 등록합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @param[in] options 새 창의 크기와 표시 방식을 정할 옵션
		 * @return 등록한 디스플레이, 창 생성에 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<Display*, std::string> CreateDisplay(
			SystemContext&        context,
			const DisplayOptions& options) noexcept;

		/**
		 * @brief 지정한 디스플레이를 닫고 등록 목록에서 제거합니다.
		 * @param[in] display 닫고 등록을 해제할 디스플레이
		 */
		void DestroyDisplay(Display* display) noexcept;

		/**
		 * @brief 등록된 디스플레이를 순회할 수 있는 범위를 반환합니다.
		 * @return 해당 서브시스템에 등록된 디스플레이 목록
		 */
		[[nodiscard]] auto GetDisplays() noexcept;

		/**
		 * @brief 등록된 디스플레이를 순회할 수 있는 범위를 반환합니다.
		 * @return 해당 서브시스템에 등록된 디스플레이 목록
		 */
		[[nodiscard]] auto GetDisplays() const noexcept;

		/**
		 * @brief 현재 등록된 디스플레이의 수를 반환합니다.
		 * @return 현재 등록된 디스플레이 수
		 */
		[[nodiscard]] USize GetDisplayCount() const noexcept;

		/**
		 * @brief 등록 목록에서 지정한 위치의 디스플레이를 조회합니다.
		 * @param[in] index 등록 목록에서 조회할 위치
		 * @return 지정한 위치의 디스플레이, 범위 밖이면 널 값
		 */
		[[nodiscard]] Display* GetDisplay(USize index) noexcept;

		/**
		 * @brief 등록 목록에서 지정한 위치의 디스플레이를 조회합니다.
		 * @param[in] index 등록 목록에서 조회할 위치
		 * @return 지정한 위치의 디스플레이, 범위 밖이면 널 값
		 */
		[[nodiscard]] const Display* GetDisplay(USize index) const noexcept;

		/**
		 * @brief 지정한 Win32 창 핸들에 해당하는 디스플레이를 찾습니다.
		 * @param[in] hWnd 조회할 Win32 창 핸들
		 * @return 일치하는 디스플레이 포인터, 없으면 널 값
		 */
		[[nodiscard]] Display* FindDisplayByHWND(HWND hWnd) noexcept;

		/**
		 * @brief 지정한 Win32 창 핸들에 해당하는 디스플레이를 찾습니다.
		 * @param[in] hWnd 조회할 Win32 창 핸들
		 * @return 일치하는 디스플레이 포인터, 없으면 널 값
		 */
		[[nodiscard]] const Display* FindDisplayByHWND(HWND hWnd) const noexcept;

		/**
		 * @brief 지정한 식별자에 해당하는 디스플레이를 찾습니다.
		 * @param[in] id 조회할 디스플레이 식별자
		 * @return 일치하는 디스플레이의 비소유 포인터
		 * @retval nullptr 일치하는 디스플레이가 없는 경우
		 */
		[[nodiscard]] Display* FindDisplayByID(Display::ID id) noexcept;

		/**
		 * @brief 지정한 식별자에 해당하는 디스플레이를 찾습니다.
		 * @param[in] id 조회할 디스플레이 식별자
		 * @return 일치하는 디스플레이의 읽기 전용 포인터
		 * @retval nullptr 일치하는 디스플레이가 없는 경우
		 */
		[[nodiscard]] const Display* FindDisplayByID(Display::ID id) const noexcept;

		/**
		 * @brief 지정한 디스플레이가 등록되어 있는지 확인합니다.
		 * @param[in] display 등록 여부를 확인할 디스플레이
		 * @return 동일한 디스플레이의 등록 여부
		 */
		[[nodiscard]] bool IsDisplayValid(const Display* display) const noexcept;

		/**
		 * @brief 지정한 창 핸들에 대응하는 디스플레이가 등록되어 있는지 확인합니다.
		 * @param[in] hWnd 디스플레이를 식별할 Win32 창 핸들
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
		 * @brief 등록할 Win32 창 클래스 이름 버퍼의 최대 길이.
		 */
		static constexpr USize WNDCLASS_NAME_LENGTH = 256;

		/**
		 * @brief 현재 실행 파일의 Win32 모듈 인스턴스 핸들.
		 */
		HINSTANCE instance;

		/**
		 * @brief 등록한 Win32 창 클래스의 이름 문자열.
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

	inline auto DisplaySubsystem::GetDisplays() const noexcept
	{
		return displays | std::views::transform(
							  [](const std::unique_ptr<Display>& displayPtr) -> const Display*
							  {
								  return displayPtr.get();
							  });
	}
}
