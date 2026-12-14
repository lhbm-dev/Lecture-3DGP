/**
 * @file
 * @brief 플랫폼 입력 수집과 포커스·액션·커서 제어 서브시스템을 선언합니다.
 */

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include "../Core/AppSubsystem.hpp"
#include "../Core/Common.hpp"

#include "DisplayEvents.hpp"
#include "InputAction.hpp"
#include "InputEvents.hpp"
#include "InputProvider.hpp"

namespace TUK
{
	class Display;

	/**
	 * @class InputSubsystem
	 * @brief 플랫폼 입력 수집과 포커스·입력 액션·커서 상태 관리 기능을 제공합니다.
	 */
	class InputSubsystem : public AppSubsystem
	{
	public:
		InputSubsystem() noexcept;

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @return 입력 인터페이스 초기화 결과에 따른 계속 진행 또는 실패 상태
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
		 * @brief 입력 처리가 활성화되어 있는지 확인합니다.
		 * @return 입력 처리 활성화 여부
		 */
		[[nodiscard]] bool IsInputEnabled() const noexcept;

		/**
		 * @brief 지정한 값에 따라 입력 처리를 켜거나 끕니다.
		 * @param[in] value 입력을 처리하려면 참, 차단하려면 거짓
		 */
		void SetInputEnabled(bool value) noexcept;

		/**
		 * @brief 지정한 이름으로 입력 동작을 등록합니다.
		 * @param[in] name 입력 동작을 등록하고 조회할 이름
		 * @return 등록한 입력 동작, 같은 이름이 이미 등록되어 있으면 기존 입력 동작
		 */
		InputAction* AddAction(std::string_view name);

		/**
		 * @brief 지정한 이름으로 등록된 입력 동작을 제거합니다.
		 * @param[in] name 제거할 입력 동작의 등록 이름
		 */
		void RemoveAction(std::string_view name) noexcept;

		/**
		 * @brief 지정한 이름으로 등록된 입력 동작을 조회합니다.
		 * @param[in] name 조회할 입력 동작의 등록 이름
		 * @return 이름이 일치하는 입력 동작 포인터
		 * @retval nullptr 지정한 이름의 입력 동작이 등록되지 않은 경우
		 */
		[[nodiscard]] InputAction* GetAction(std::string_view name) noexcept;

		/**
		 * @brief 지정한 이름으로 등록된 입력 동작을 조회합니다.
		 * @param[in] name 조회할 입력 동작의 등록 이름
		 * @return 이름이 일치하는 입력 동작 포인터
		 * @retval nullptr 지정한 이름의 입력 동작이 등록되지 않은 경우
		 */
		[[nodiscard]] const InputAction* GetAction(std::string_view name) const noexcept;

		/**
		 * @brief 디스플레이 생성을 알리는 이벤트에 대응합니다.
		 * @param[in] event 디스플레이 생성 이벤트 정보
		 */
		void OnDisplayCreate(const DisplayCreateEvent& event);

		/**
		 * @brief 디스플레이 닫기를 알리는 이벤트에 대응합니다.
		 * @param[in] event 디스플레이 닫힘 이벤트 정보
		 */
		void OnDisplayClose(const DisplayCloseEvent& event);

		/**
		 * @brief 디스플레이의 입력 포커스 변경 이벤트에 대응합니다.
		 * @param[in] event 디스플레이 포커스 이벤트 정보
		 */
		void OnDisplayFocus(const DisplayFocusEvent& event);

		/**
		 * @brief 창의 입력 활성화 상태 변경 이벤트에 대응합니다.
		 * @param[in] event 입력 활성화 이벤트 정보
		 */
		void OnInputActivation(const InputActivationEvent& event);

		/**
		 * @brief 현재 입력의 대상이 되는 디스플레이를 반환합니다.
		 * @return 현재 입력을 받을 디스플레이 포인터
		 * @retval nullptr 활성 디스플레이가 없는 경우
		 */
		[[nodiscard]] const Display* GetActiveDisplay() const noexcept;

		/**
		 * @brief 현재 입력 상태를 확인할 수 있는 공급자를 반환합니다.
		 * @return 현재 키와 마우스 상태를 제공하는 입력 공급자 포인터
		 * @retval nullptr 활성 디스플레이가 없는 경우
		 */
		[[nodiscard]] const InputProvider* GetProvider() const noexcept;

	private:
		/**
		 * @brief GameInput으로부터 키보드 입력 상태를 읽어 공급자에 기록합니다.
		 * @param[in,out] targetProvider 읽은 키보드 상태를 기록할 입력 공급자
		 */
		void PollKeyboard(InputProvider& targetProvider) noexcept;

		/**
		 * @brief GameInput으로부터 마우스 입력 상태를 읽어 공급자에 기록합니다.
		 * @param[in,out] targetProvider 읽은 마우스 상태를 기록할 입력 공급자
		 */
		void PollMouse(InputProvider& targetProvider) noexcept;

		/**
		 * @brief 입력 상태를 초기 상태로 되돌립니다.
		 */
		void ResetInputState() noexcept;

		/**
		 * @brief GameInput 입력 인터페이스 객체.
		 */
		Microsoft::WRL::ComPtr<GameInput::v3::IGameInput> gameInput;

		/**
		 * @brief 현재 입력을 받는 디스플레이.
		 */
		const Display* activeDisplay = nullptr;

		/**
		 * @brief 키와 마우스의 현재 상태를 기록하는 입력 공급자.
		 */
		InputProvider provider{};

		/**
		 * @brief 등록 이름으로 입력 동작을 조회하는 목록.
		 */
		std::unordered_map<std::string, std::unique_ptr<InputAction>> actions;

		/**
		 * @brief 입력 활성 여부.
		 */
		bool isInputEnabled = true;

		/**
		 * @brief 포커스 전환 직후 입력 이력 동기화 필요 여부.
		 */
		bool needsInputSync = false;

		/**
		 * @brief 직전 프레임의 마우스 누적 상태 보유 여부.
		 */
		bool hasMouseHistory = false;

		/**
		 * @brief 직전 갱신에서 기록된 마우스 누적 좌표.
		 */
		Vector2D<I32> lastMousePosition{};

		/**
		 * @brief 직전 갱신에서 기록된 마우스 휠 누적 값.
		 */
		Vector2D<I32> lastMouseWheel{};
	};

	inline InputSubsystem::InputSubsystem() noexcept
		: AppSubsystem(0)
	{
	}

	inline bool InputSubsystem::IsInputEnabled() const noexcept
	{
		return isInputEnabled;
	}

	inline const Display* InputSubsystem::GetActiveDisplay() const noexcept
	{
		return activeDisplay;
	}

	inline const InputProvider* InputSubsystem::GetProvider() const noexcept
	{
		return activeDisplay ? &provider : nullptr;
	}
}
