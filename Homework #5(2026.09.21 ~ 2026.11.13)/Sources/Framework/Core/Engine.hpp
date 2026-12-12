#pragma once

#include "Common.hpp"
#include "EngineSubsystem.hpp"
#include "System.hpp"

namespace TUK
{
	class App;

	/**
	 * @class Engine
	 * @brief 앱 실행을 시작하고 엔진 프레임과 종료 순서를 제어합니다.
	 */
	class Engine : public System<EngineSubsystem>
	{
	public:
		/**
		 * @brief 해당 엔진을 초기화합니다.
		 * @return 엔진 초기화 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus Startup() override;

		/**
		 * @brief `Routine`를 처리합니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus Routine() override;

		/**
		 * @brief 해당 엔진을 종료합니다.
		 */
		void Shutdown() override;

		/**
		 * @brief 서브시스템을 추가합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @return 처리 결과가 가리키는 대상의 포인터
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		TSubsystem* AddSubsystem();

		/**
		 * @brief 서브시스템을 제거합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		void RemoveSubsystem();

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 엔진에서 조회합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @return 지정한 형식으로 등록된 엔진 서브시스템의 포인터
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetSubsystem() noexcept;

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 엔진에서 조회합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @return 지정한 형식으로 등록된 엔진 서브시스템의 포인터
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] const TSubsystem* GetSubsystem() const noexcept;

		/**
		 * @brief 서브시스템 추가를 알리는 이벤트에 대응합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @param callback 콜백
		 * @return 서브시스템 추가 통지에 등록한 리스너의 식별자
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemAdded(Action<TSubsystem*> callback);

		/**
		 * @brief 서브시스템 추가를 알리는 이벤트에 대응합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @tparam TObject 객체에 사용할 타입
		 * @param object 객체
		 * @param method `method`
		 * @return 서브시스템 추가 통지에 등록한 리스너의 식별자
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem, class TObject>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemAdded(TObject* object, void (TObject::*method)(TSubsystem*));

		/**
		 * @brief 서브시스템 제거를 알리는 이벤트에 대응합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @param callback 콜백
		 * @return 서브시스템 제거 통지에 등록한 리스너의 식별자
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemRemoved(Action<TSubsystem*> callback);

		/**
		 * @brief 서브시스템 제거를 알리는 이벤트에 대응합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @tparam TObject 객체에 사용할 타입
		 * @param object 객체
		 * @param method `method`
		 * @return 서브시스템 제거 통지에 등록한 리스너의 식별자
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem, class TObject>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemRemoved(
			TObject* object,
			void (TObject::*method)(TSubsystem*));

		/**
		 * @brief `Run`를 처리합니다.
		 * @param target 대상
		 * @return 엔진이 종료될 때 반환하는 종료 코드
		 */
		[[nodiscard]] I32 Run(App* target);

		/**
		 * @brief 인스턴스를 반환합니다.
		 * @return 인스턴스 참조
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
		 * @brief 공유 인스턴스.
		 */
		inline static Engine* instance = nullptr;

		/**
		 * @brief 앱.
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
