#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif

#include "../Core/AppSubsystem.hpp"
#include "../Core/Types.hpp"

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
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 입력 인터페이스 초기화 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus OnStartup([[maybe_unused]] SystemContext& systemContext) override;

		/**
		 * @brief 앱의 프레임 갱신이 시작될 때 호출됩니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnEarlyUpdate([[maybe_unused]] SystemContext& systemContext) override;

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnFixedUpdate([[maybe_unused]] SystemContext& systemContext) override;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnUpdate([[maybe_unused]] SystemContext& systemContext) override;

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnLateUpdate([[maybe_unused]] SystemContext& systemContext) override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnShutdown([[maybe_unused]] SystemContext& systemContext) override;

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
		 * @return 이름이 일치하는 입력 동작, 등록되어 있지 않으면 널 값
		 */
		[[nodiscard]] InputAction* GetAction(std::string_view name) noexcept;

		/**
		 * @brief 지정한 이름으로 등록된 입력 동작을 조회합니다.
		 * @param[in] name 조회할 입력 동작의 등록 이름
		 * @return 이름이 일치하는 입력 동작, 등록되어 있지 않으면 널 값
		 */
		[[nodiscard]] const InputAction* GetAction(std::string_view name) const noexcept;

		/**
		 * @brief 디스플레이 생성 이벤트가 전달될 때 활성 디스플레이를 갱신합니다.
		 * @param[in] event 생성된 디스플레이를 담은 이벤트 정보
		 */
		void OnDisplayCreate(const DisplayCreateEvent& event);

		/**
		 * @brief 디스플레이 닫힘 이벤트가 전달될 때 활성 디스플레이와 입력 상태를 정리합니다.
		 * @param[in] event 닫힌 디스플레이를 담은 이벤트 정보
		 */
		void OnDisplayClose(const DisplayCloseEvent& event);

		/**
		 * @brief 디스플레이 포커스 변경 이벤트가 전달될 때 입력 활성 상태와 커서 고정을 갱신합니다.
		 * @param[in] event 포커스 변경 디스플레이와 상태를 담은 이벤트 정보
		 */
		void OnDisplayFocus(const DisplayFocusEvent& event);

		/**
		 * @brief 앱 입력 활성화 상태 변경 이벤트가 전달될 때 입력 수집 상태를 동기화합니다.
		 * @param[in] event 변경된 입력 활성 상태를 담은 이벤트 정보
		 */
		void OnInputActivation(const InputActivationEvent& event);

		/**
		 * @brief 현재 입력의 대상이 되는 디스플레이를 반환합니다.
		 * @return 현재 입력을 받을 디스플레이, 활성 디스플레이가 없으면 널 값
		 */
		[[nodiscard]] const Display* GetActiveDisplay() const noexcept;

		/**
		 * @brief 현재 입력 상태를 확인할 수 있는 공급자를 반환합니다.
		 * @return 현재 키와 마우스 상태를 제공하는 입력 공급자, 활성 디스플레이가 없으면 널 값
		 */
		[[nodiscard]] const InputProvider* GetProvider() const noexcept;

		/**
		 * @brief 이번 갱신에서 지정한 키를 처음 눌렀는지 확인합니다.
		 * @param[in] keyCode 눌림 시작을 확인할 키 코드
		 * @return 이번 갱신의 지정 키 눌림 여부
		 */
		[[nodiscard]] bool IsKeyPressed(KeyCode keyCode) const noexcept;

		/**
		 * @brief 지정한 키를 현재 누르고 있는지 확인합니다.
		 * @param[in] keyCode 현재 눌림을 확인할 키 코드
		 * @return 지정한 키의 현재 눌림 여부
		 */
		[[nodiscard]] bool IsKeyHeld(KeyCode keyCode) const noexcept;

		/**
		 * @brief 이번 갱신에서 지정한 마우스 버튼을 처음 눌렀는지 확인합니다.
		 * @param[in] button 눌림 시작을 확인할 마우스 버튼 코드
		 * @return 이번 갱신의 지정 마우스 버튼 눌림 여부
		 */
		[[nodiscard]] bool IsMouseButtonPressed(ButtonCode button) const noexcept;

		/**
		 * @brief 이번 갱신에서 누적된 마우스 커서 이동량을 반환합니다.
		 * @return 가로·세로 방향의 마우스 이동량
		 */
		[[nodiscard]] Vector2D<I32> GetMousePositionDelta() const noexcept;

		/**
		 * @brief 지정한 값에 따라 커서 경계 고정 기능을 켜거나 끕니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @param[in] enabled 커서 고정을 활성화하려면 참, 해제하려면 거짓
		 */
		void EnableCursorBlock(SystemContext& systemContext, bool enabled) noexcept;

		/**
		 * @brief 커서 이동을 제한할 클라이언트 영역 경계를 설정합니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @param[in] boundary 커서를 제한할 클라이언트 영역 사각형
		 */
		void SetCursorBoundary(SystemContext& systemContext, const D3D12_RECT& boundary) noexcept;

		/**
		 * @brief 현재 활성 디스플레이와 고정 설정에 맞춰 Win32 커서 가두기 영역을 갱신합니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void UpdateCursorClip(SystemContext& systemContext) noexcept;

	private:
		/**
		 * @brief 커서 표시 여부를 설정합니다.
		 * @param[in] visible 커서를 표시하려면 참, 숨기려면 거짓
		 */
		void SetCursorVisible(bool visible) noexcept;

		/**
		 * @brief 키보드 입력 상태를 수집해 공급자에 기록합니다.
		 * @param[in,out] targetProvider 키보드 상태를 기록할 입력 공급자
		 */
		void PollKeyboard(InputProvider& targetProvider) noexcept;

		/**
		 * @brief 마우스 입력 상태를 수집해 공급자에 기록합니다.
		 * @param[in,out] targetProvider 마우스 상태를 기록할 입력 공급자
		 */
		void PollMouse(InputProvider& targetProvider) noexcept;

		/**
		 * @brief 입력 상태를 초기 상태로 되돌립니다.
		 */
		void ResetInputState() noexcept;

		/**
		 * @brief 커서가 창 경계 안에 고정되어 있는지 여부.
		 */
		bool cursorClipped = false;

		/**
		 * @brief 커서 고정 기능 활성화 여부.
		 */
		bool cursorBlockEnabled = false;

		/**
		 * @brief 커서 이동을 제한할 클라이언트 영역 경계.
		 */
		D3D12_RECT cursorBoundary{};

		/**
		 * @brief 커서를 숨긴 누적 호출 횟수.
		 */
		I32 cursorHideCalls = 0;

		/**
		 * @brief 장치 입력 수집에 사용하는 GameInput 인터페이스 포인터.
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
		 * @brief 입력 수집 및 평가 기능의 활성화 여부.
		 */
		bool isInputEnabled = true;

		/**
		 * @brief 포커스 복귀 직후 이전 프레임 입력 기록을 동기화해야 하는지 여부.
		 */
		bool needsInputSync = false;

		/**
		 * @brief 직전 프레임의 마우스 누적 위치·휠 기록 보유 여부.
		 */
		bool hasMouseHistory = false;

		/**
		 * @brief 직전 갱신 시점의 마우스 누적 위치 값.
		 */
		Vector2D<I32> lastMousePosition{};

		/**
		 * @brief 직전 갱신 시점의 마우스 휠 누적 값.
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
