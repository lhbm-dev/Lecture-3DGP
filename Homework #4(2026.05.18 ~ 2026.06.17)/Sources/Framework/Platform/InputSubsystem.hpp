/**
 * @file
 * @brief 디스플레이별 입력 공급자를 관리하고 폴링하는 `InputSubsystem` 클래스를 선언합니다.
 */

#pragma once

#include <unordered_map>

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>

#include "../Core/AppSubsystem.hpp"
#include "../Core/Common.hpp"

#include "DisplayEvents.hpp"
#include "InputEvents.hpp"
#include "InputProvider.hpp"

namespace TUK
{

	class Display;

	/**
	 * @class InputSubsystem
	 * @brief 플랫폼 입력을 수집하고 포커스, 입력 액션 및 커서 상태를 관리합니다.
	 */
	class InputSubsystem : public AppSubsystem
	{
	public:
		InputSubsystem() noexcept;
		~InputSubsystem() noexcept override = default;

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @return 계속 진행 상태
		 */
		SystemStatus OnStartup() override;

		/**
		 * @brief 앱의 프레임 갱신이 시작될 때 호출됩니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnEarlyUpdate() override;

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnFixedUpdate() override;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnUpdate() override;

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnLateUpdate() override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 */
		void OnShutdown() override;

		/**
		 * @brief 지정한 디스플레이에 대응하는 입력 공급자를 등록합니다.
		 * @param[in] display 입력을 수집할 대상 디스플레이
		 */
		void AddProvider(const Display& display);

		/**
		 * @brief 현재 활성 디스플레이의 클라이언트 영역 크기를 반환합니다.
		 * @return 활성 디스플레이의 클라이언트 영역 너비와 높이
		 */
		[[nodiscard]] Vector2D<I32> GetClientSize() const noexcept;

		/**
		 * @brief 지정한 디스플레이에 연결된 입력 공급자를 제거합니다.
		 * @param[in] display 연결을 해제할 디스플레이
		 */
		void RemoveProvider(const Display& display);

		/**
		 * @brief 디스플레이가 생성되었을 때 입력 공급자를 추가합니다.
		 * @param[in] event 디스플레이 생성 이벤트 정보
		 */
		void OnCreate(const DisplayCreateEvent& event);

		/**
		 * @brief 디스플레이가 닫힐 때 연결된 입력 공급자를 제거합니다.
		 * @param[in] event 디스플레이 닫힘 이벤트 정보
		 */
		void OnClose(const DisplayCloseEvent& event);

		/**
		 * @brief 디스플레이 포커스 변경 시 활성 디스플레이 상태를 갱신합니다.
		 * @param[in] event 디스플레이 포커스 이벤트 정보
		 */
		void OnFocus(const DisplayFocusEvent& event);

		/**
		 * @brief 입력 활성화 이벤트에 따라 활성 디스플레이의 입력 상태를 처리합니다.
		 * @param[in] event 입력 활성화 이벤트 정보
		 */
		void OnActivation(const InputActivationEvent& event);

		/**
		 * @brief 현재 활성 디스플레이에 연결된 입력 공급자 포인터를 반환합니다.
		 * @return 활성 디스플레이의 입력 공급자 상수 포인터
		 * @retval nullptr 활성 디스플레이 또는 등록된 공급자가 없는 경우
		 */
		[[nodiscard]] const InputProvider* GetProvider() const noexcept;

		/**
		 * @brief 지정한 디스플레이에 연결된 입력 공급자 포인터를 반환합니다.
		 * @param[in] display 입력 공급자를 조회할 디스플레이
		 * @return 지정한 디스플레이의 입력 공급자 상수 포인터
		 * @retval nullptr 해당 디스플레이에 등록된 공급자가 없는 경우
		 */
		[[nodiscard]] const InputProvider* GetProvider(const Display& display) const noexcept;

	private:
		/**
		 * @brief Win32 키보드 상태를 폴링해 지정한 입력 공급자에 반영합니다.
		 * @param[in,out] provider 키 상태를 기록할 입력 공급자
		 */
		void PollKeyboard(InputProvider& provider) noexcept;

		/**
		 * @brief Win32 마우스 버튼 및 커서 위치 상태를 폴링해 지정한 입력 공급자에 반영합니다.
		 * @param[in,out] provider 마우스 상태를 기록할 입력 공급자
		 */
		void PollMouse(InputProvider& provider) noexcept;

		/**
		 * @brief 현재 입력을 받는 디스플레이 포인터.
		 */
		const Display* activeDisplay;

		/**
		 * @brief 디스플레이별 입력 공급자 매핑 테이블.
		 */
		std::unordered_map<const Display*, InputProvider> providers;

		/**
		 * @brief 마우스 기록 여부.
		 */
		bool hasMouseHistory;

		/**
		 * @brief 직전 마우스 위치.
		 */
		Vector2D<I32> lastMousePosition;
	};

	inline InputSubsystem::InputSubsystem() noexcept
		: AppSubsystem(0)
		, activeDisplay(nullptr)
		, providers()
		, hasMouseHistory(false)
		, lastMousePosition()
	{
	}

	inline const InputProvider* InputSubsystem::GetProvider() const noexcept
	{
		return activeDisplay ? GetProvider(*activeDisplay) : nullptr;
	}

	inline const InputProvider* InputSubsystem::GetProvider(const Display& display) const noexcept
	{
		const auto it = providers.find(&display);
		return it != providers.end() ? &it->second : nullptr;
	}
}
