/**
 * @file
 * @brief 앱 실행 루프 관리와 엔진 프레임 제어 인터페이스를 선언합니다.
 */

#pragma once

#include "Common.hpp"
#include "EngineSubsystem.hpp"
#include "System.hpp"

namespace TUK
{
	class App;

	/**
	 * @class Engine
	 * @brief 앱 실행 루프 관리와 엔진 프레임·종료 순서 제어 기능을 제공합니다.
	 */
	class Engine : public System<EngineSubsystem>
	{
	public:
		/**
		 * @brief 해당 엔진과 등록된 엔진 서브시스템을 초기화합니다.
		 * @return 엔진 초기화 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus Startup() override;

		/**
		 * @brief 한 프레임 동안 엔진 서브시스템 처리와 앱 갱신을 순서대로 실행합니다.
		 * @return 프레임 처리 결과에 따른 계속 진행, 종료 또는 실패 상태
		 */
		SystemStatus Routine() override;

		/**
		 * @brief 등록된 엔진 서브시스템과 해당 엔진을 종료합니다.
		 */
		void Shutdown() override;

		/**
		 * @brief 지정한 타입의 서브시스템을 해당 엔진에 추가합니다.
		 * @tparam TSubsystem 추가할 엔진 서브시스템 타입
		 * @return 새로 추가한 서브시스템, 이미 등록되어 있으면 기존 서브시스템 포인터
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		TSubsystem* AddSubsystem();

		/**
		 * @brief 지정한 타입의 서브시스템을 해당 엔진에서 제거합니다.
		 * @tparam TSubsystem 제거할 엔진 서브시스템 타입
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		void RemoveSubsystem();

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 엔진에서 조회합니다.
		 * @tparam TSubsystem 조회할 엔진 서브시스템 타입
		 * @return 지정한 형식으로 등록된 엔진 서브시스템 포인터
		 * @retval nullptr 해당 타입의 서브시스템이 등록되지 않은 경우
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetSubsystem() noexcept;

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 엔진에서 조회합니다.
		 * @tparam TSubsystem 조회할 엔진 서브시스템 타입
		 * @return 지정한 형식으로 등록된 엔진 서브시스템 포인터
		 * @retval nullptr 해당 타입의 서브시스템이 등록되지 않은 경우
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] const TSubsystem* GetSubsystem() const noexcept;

		/**
		 * @brief 지정한 타입의 엔진 서브시스템이 추가될 때 호출할 콜백을 등록합니다.
		 * @tparam TSubsystem 감시할 엔진 서브시스템 타입
		 * @param[in] callback 서브시스템이 추가될 때 호출할 콜백
		 * @return 등록 해제에 사용할 리스너 식별자
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemAdded(Action<TSubsystem*> callback);

		/**
		 * @brief 지정한 타입의 엔진 서브시스템이 추가될 때 호출할 멤버 함수를 등록합니다.
		 * @tparam TSubsystem 감시할 엔진 서브시스템 타입
		 * @tparam TObject 멤버 함수를 호출할 대상 객체 타입
		 * @param[in] object 멤버 함수를 호출할 대상 객체
		 * @param[in] method 서브시스템이 추가될 때 호출할 멤버 함수 포인터
		 * @return 등록 해제에 사용할 리스너 식별자
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem, class TObject>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemAdded(TObject* object, void (TObject::*method)(TSubsystem*));

		/**
		 * @brief 지정한 타입의 엔진 서브시스템이 제거될 때 호출할 콜백을 등록합니다.
		 * @tparam TSubsystem 감시할 엔진 서브시스템 타입
		 * @param[in] callback 서브시스템이 제거될 때 호출할 콜백
		 * @return 등록 해제에 사용할 리스너 식별자
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemRemoved(Action<TSubsystem*> callback);

		/**
		 * @brief 지정한 타입의 엔진 서브시스템이 제거될 때 호출할 멤버 함수를 등록합니다.
		 * @tparam TSubsystem 감시할 엔진 서브시스템 타입
		 * @tparam TObject 멤버 함수를 호출할 대상 객체 타입
		 * @param[in] object 멤버 함수를 호출할 대상 객체
		 * @param[in] method 서브시스템이 제거될 때 호출할 멤버 함수 포인터
		 * @return 등록 해제에 사용할 리스너 식별자
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem, class TObject>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemRemoved(
			TObject* object,
			void (TObject::*method)(TSubsystem*));

		/**
		 * @brief 지정한 앱을 초기화한 뒤 종료될 때까지 메인 루프를 실행합니다.
		 * @param[in,out] target 해당 엔진이 구동할 앱 포인터
		 * @return 엔진이 종료될 때 반환하는 종료 코드
		 */
		[[nodiscard]] I32 Run(App* target);

		/**
		 * @brief 현재 실행 중인 엔진 인스턴스를 반환합니다.
		 * @return 현재 실행 중인 엔진 인스턴스 참조
		 */
		[[nodiscard]] static Engine& GetInstance() noexcept;

	private:
		/**
		 * @brief 앱을 갱신하기 전에 각 엔진 서브시스템의 사전 프레임 처리를 실행합니다.
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus PreTick();

		/**
		 * @brief 앱을 갱신하기 전에 각 엔진 서브시스템의 일반 프레임 처리를 실행합니다.
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus Tick();

		/**
		 * @brief 앱 갱신이 끝난 뒤 각 엔진 서브시스템의 프레임 후처리를 실행합니다.
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus PostTick();

		/**
		 * @brief 현재 실행 중인 엔진의 전역 인스턴스 포인터.
		 */
		inline static Engine* instance = nullptr;

		/**
		 * @brief 해당 엔진이 구동하는 앱 포인터.
		 */
		App* app;
	};

	template <std::derived_from<EngineSubsystem> TSubsystem>
	TSubsystem* Engine::AddSubsystem()
	{
		return System::AddSubsystem<TSubsystem>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	void Engine::RemoveSubsystem()
	{
		System::RemoveSubsystem<TSubsystem>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	TSubsystem* Engine::GetSubsystem() noexcept
	{
		return System::GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	const TSubsystem* Engine::GetSubsystem() const noexcept
	{
		return System::GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	Delegate<EngineSubsystem*>::ListenerId Engine::OnSubsystemAdded(Action<TSubsystem*> callback)
	{
		return System::OnSubsystemAdded<TSubsystem>(std::move(callback));
	}

	template <std::derived_from<EngineSubsystem> TSubsystem, class TObject>
	Delegate<EngineSubsystem*>::ListenerId Engine::OnSubsystemAdded(
		TObject* object,
		void (TObject::*method)(TSubsystem*))
	{
		return System::OnSubsystemAdded<TSubsystem>(object, method);
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	Delegate<EngineSubsystem*>::ListenerId Engine::OnSubsystemRemoved(Action<TSubsystem*> callback)
	{
		return System::OnSubsystemRemoved<TSubsystem>(std::move(callback));
	}

	template <std::derived_from<EngineSubsystem> TSubsystem, class TObject>
	Delegate<EngineSubsystem*>::ListenerId Engine::OnSubsystemRemoved(
		TObject* object,
		void (TObject::*method)(TSubsystem*))
	{
		return System::OnSubsystemRemoved<TSubsystem>(object, method);
	}

	inline Engine& Engine::GetInstance() noexcept
	{
		ASSERT_FMT(instance, "Engine 인스턴스가 초기화되지 않았습니다.");

		return *instance;
	}
}
