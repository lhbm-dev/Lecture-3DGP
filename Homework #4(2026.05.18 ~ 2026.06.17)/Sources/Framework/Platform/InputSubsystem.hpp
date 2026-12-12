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
		 * @brief `Provider`를 추가합니다.
		 * @param[in] display 디스플레이
		 */
		void AddProvider(const Display& display);

		/**
		 * @brief 클라이언트 영역 크기를 반환합니다.
		 * @return 클라이언트 영역 크기
		 */
		[[nodiscard]] Vector2D<I32> GetClientSize() const noexcept;

		/**
		 * @brief `Provider`를 제거합니다.
		 * @param[in] display 디스플레이
		 */
		void RemoveProvider(const Display& display);

		/**
		 * @brief `Create`를 알리는 이벤트에 대응합니다.
		 * @param[in] event 이벤트
		 */
		void OnCreate(const DisplayCreateEvent& event);

		/**
		 * @brief 닫기를 알리는 이벤트에 대응합니다.
		 * @param[in] event 이벤트
		 */
		void OnClose(const DisplayCloseEvent& event);

		/**
		 * @brief `Focus`를 알리는 이벤트에 대응합니다.
		 * @param[in] event 이벤트
		 */
		void OnFocus(const DisplayFocusEvent& event);

		/**
		 * @brief `Activation`를 알리는 이벤트에 대응합니다.
		 * @param[in] event 이벤트
		 */
		void OnActivation(const InputActivationEvent& event);

		/**
		 * @brief 현재 입력 상태를 확인할 수 있는 공급자를 반환합니다.
		 * @return 현재 키와 마우스 상태를 제공하는 입력 공급자
		 */
		[[nodiscard]] const InputProvider* GetProvider() const noexcept;

		/**
		 * @brief 현재 입력 상태를 확인할 수 있는 공급자를 반환합니다.
		 * @param[in] display 디스플레이
		 * @return 현재 키와 마우스 상태를 제공하는 입력 공급자
		 */
		[[nodiscard]] const InputProvider* GetProvider(const Display& display) const noexcept;

	private:
		/**
		 * @brief `Keyboard`에 대해 상태를 확인합니다.
		 * @param provider `provider`
		 */
		void PollKeyboard(InputProvider& provider) noexcept;

		/**
		 * @brief 마우스에 대해 상태를 확인합니다.
		 * @param provider `provider`
		 */
		void PollMouse(InputProvider& provider) noexcept;

		/**
		 * @brief 현재 입력을 받는 디스플레이.
		 */
		const Display* activeDisplay;

		/**
		 * @brief `providers`를 찾기 위한 연관 자료구조.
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
