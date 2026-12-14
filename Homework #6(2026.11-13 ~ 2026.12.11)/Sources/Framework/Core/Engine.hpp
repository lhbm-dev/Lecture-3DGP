#pragma once

#include "Delegate.hpp"
#include "EngineSubsystem.hpp"
#include "System.hpp"
#include "Types.hpp"

namespace TUK
{
	class App;

	/**
	 * @class Engine
	 * @brief 앱 실행과 엔진 프레임 생명주기 제어 기능을 제공합니다.
	 */
	class Engine : public System<EngineSubsystem>
	{
	public:
		/**
		 * @brief 해당 엔진을 초기화합니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 엔진 초기화 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus Startup(SystemContext& systemContext) override;

		/**
		 * @brief 엔진 서브시스템의 사전 처리와 일반 갱신, 앱 갱신, 엔진 후처리를 순서대로 실행합니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 각 단계에서 처음 반환된 종료 또는 실패 상태, 모든 단계가 끝나면 계속 진행
		 */
		SystemStatus Routine(SystemContext& systemContext) override;

		/**
		 * @brief 해당 엔진을 종료합니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void Shutdown(SystemContext& systemContext) override;

		/**
		 * @brief 지정한 타입의 플러그인을 설치하고 해당 엔진에 등록합니다.
		 * @tparam TPlugin 설치할 플러그인 타입
		 * @tparam TArgs 플러그인 생성자에 전달할 인자 타입 목록
		 * @param[in,out] systemContext 플러그인 설치에 전달할 실행 컨텍스트
		 * @param[in] args 플러그인 생성자에 전달할 인자 목록
		 * @return 새로 설치한 플러그인, 같은 타입이 이미 등록되어 있으면 기존 플러그인, 설치에 실패하면 널 값
		 */
		template <std::derived_from<PluginBase> TPlugin, class... TArgs>
		TPlugin* AddPlugin(SystemContext& systemContext, TArgs&&... args);

		/**
		 * @brief 지정한 타입의 플러그인을 해제하고 해당 엔진에서 제거합니다.
		 * @tparam TPlugin 제거할 플러그인 타입
		 * @param[in,out] systemContext 플러그인 해제에 전달할 실행 컨텍스트
		 */
		template <std::derived_from<PluginBase> TPlugin>
		void RemovePlugin(SystemContext& systemContext);

		/**
		 * @brief 지정한 타입으로 등록된 플러그인을 조회합니다.
		 * @tparam TPlugin 조회할 플러그인 타입
		 * @return 해당 타입으로 등록된 플러그인, 등록되어 있지 않으면 널 값
		 */
		template <std::derived_from<PluginBase> TPlugin>
		[[nodiscard]] TPlugin* GetPlugin() noexcept;

		/**
		 * @brief 지정한 타입으로 등록된 플러그인을 조회합니다.
		 * @tparam TPlugin 조회할 플러그인 타입
		 * @return 해당 타입으로 등록된 플러그인, 등록되어 있지 않으면 널 값
		 */
		template <std::derived_from<PluginBase> TPlugin>
		[[nodiscard]] const TPlugin* GetPlugin() const noexcept;

		/**
		 * @brief 지정한 타입의 서브시스템을 해당 엔진에 추가합니다.
		 * @tparam TSubsystem 추가할 서브시스템 타입
		 * @return 새로 추가한 서브시스템, 같은 타입이 이미 등록되어 있으면 기존 서브시스템
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		TSubsystem* AddSubsystem();

		/**
		 * @brief 지정한 타입의 서브시스템을 종료하고 해당 엔진에서 제거합니다.
		 * @tparam TSubsystem 제거할 서브시스템 타입
		 * @param[in,out] systemContext 서브시스템의 종료 콜백에 전달할 실행 컨텍스트
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		void RemoveSubsystem(SystemContext& systemContext);

		/**
		 * @brief 지정한 타입의 서브시스템을 해당 엔진에서 조회합니다.
		 * @tparam TSubsystem 조회할 서브시스템 타입
		 * @return 해당 타입으로 등록된 서브시스템, 등록되어 있지 않으면 널 값
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetSubsystem() noexcept;

		/**
		 * @brief 지정한 타입의 서브시스템을 해당 엔진에서 조회합니다.
		 * @tparam TSubsystem 조회할 서브시스템 타입
		 * @return 해당 타입으로 등록된 서브시스템, 등록되어 있지 않으면 널 값
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] const TSubsystem* GetSubsystem() const noexcept;

		/**
		 * @brief 지정한 타입 또는 그 파생 타입으로 등록된 서브시스템을 찾습니다.
		 * @tparam TSubsystem 찾을 서브시스템의 기반 또는 파생 타입
		 * @return 일치하거나 파생된 첫 번째 서브시스템, 없으면 널 값
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* FindSubsystemByType() noexcept;

		/**
		 * @brief 지정한 타입 또는 그 파생 타입으로 등록된 서브시스템을 찾습니다.
		 * @tparam TSubsystem 찾을 서브시스템의 기반 또는 파생 타입
		 * @return 일치하거나 파생된 첫 번째 서브시스템, 없으면 널 값
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] const TSubsystem* FindSubsystemByType() const noexcept;

		/**
		 * @brief 지정한 타입의 서브시스템이 추가될 때 호출할 콜백을 등록합니다.
		 * @tparam TSubsystem 추가 통지를 구독할 서브시스템 타입
		 * @param[in] callback 서브시스템이 추가될 때 호출할 콜백
		 * @return 등록한 추가 통지 리스너의 식별자
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemAdded(Action<TSubsystem*> callback);

		/**
		 * @brief 지정한 타입의 서브시스템이 추가될 때 호출할 멤버 함수 콜백을 등록합니다.
		 * @tparam TSubsystem 추가 통지를 구독할 서브시스템 타입
		 * @tparam TObject 콜백 멤버 함수를 소유한 객체 타입
		 * @param[in] object 콜백을 호출할 대상 객체
		 * @param[in] method 대상 객체에서 호출할 멤버 함수 포인터
		 * @return 등록한 추가 통지 리스너의 식별자
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem, class TObject>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemAdded(TObject* object, void (TObject::*method)(TSubsystem*));

		/**
		 * @brief 지정한 타입의 서브시스템이 제거될 때 호출할 콜백을 등록합니다.
		 * @tparam TSubsystem 제거 통지를 구독할 서브시스템 타입
		 * @param[in] callback 서브시스템이 제거될 때 호출할 콜백
		 * @return 등록한 제거 통지 리스너의 식별자
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemRemoved(Action<TSubsystem*> callback);

		/**
		 * @brief 지정한 타입의 서브시스템이 제거될 때 호출할 멤버 함수 콜백을 등록합니다.
		 * @tparam TSubsystem 제거 통지를 구독할 서브시스템 타입
		 * @tparam TObject 콜백 멤버 함수를 소유한 객체 타입
		 * @param[in] object 콜백을 호출할 대상 객체
		 * @param[in] method 대상 객체에서 호출할 멤버 함수 포인터
		 * @return 등록한 제거 통지 리스너의 식별자
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem, class TObject>
		Delegate<EngineSubsystem*>::ListenerId OnSubsystemRemoved(
			TObject* object,
			void (TObject::*method)(TSubsystem*));

		/**
		 * @brief 해당 엔진과 앱을 시작하고 종료 조건에 도달할 때까지 프레임을 실행합니다.
		 * @param[in] target 실행할 앱
		 * @return 생명주기에서 반환된 종료 코드
		 */
		[[nodiscard]] I32 Run(App* target);

	private:
		/**
		 * @brief 앱을 갱신하기 전에 각 엔진 서브시스템의 사전 프레임 처리를 실행합니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus PreTick(SystemContext& systemContext);

		/**
		 * @brief 앱을 갱신하기 전에 각 엔진 서브시스템의 일반 프레임 처리를 실행합니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus Tick(SystemContext& systemContext);

		/**
		 * @brief 앱 갱신이 끝난 뒤 각 엔진 서브시스템의 프레임 후처리를 실행합니다.
		 * @param[in,out] systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus PostTick(SystemContext& systemContext);

		/**
		 * @brief 해당 엔진이 구동할 앱.
		 */
		App* app;
	};

	template <std::derived_from<PluginBase> TPlugin, class... TArgs>
	TPlugin* Engine::AddPlugin(SystemContext& systemContext, TArgs&&... args)
	{
		return System::AddPlugin<TPlugin>(systemContext, std::forward<TArgs>(args)...);
	}

	template <std::derived_from<PluginBase> TPlugin>
	void Engine::RemovePlugin(SystemContext& systemContext)
	{
		System::RemovePlugin<TPlugin>(systemContext);
	}

	template <std::derived_from<PluginBase> TPlugin>
	TPlugin* Engine::GetPlugin() noexcept
	{
		return System::GetPlugin<TPlugin>();
	}

	template <std::derived_from<PluginBase> TPlugin>
	const TPlugin* Engine::GetPlugin() const noexcept
	{
		return System::GetPlugin<TPlugin>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	TSubsystem* Engine::AddSubsystem()
	{
		return System::AddSubsystem<TSubsystem>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	void Engine::RemoveSubsystem(SystemContext& systemContext)
	{
		System::RemoveSubsystem<TSubsystem>(systemContext);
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
	TSubsystem* Engine::FindSubsystemByType() noexcept
	{
		return System::FindSubsystemByType<TSubsystem>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	const TSubsystem* Engine::FindSubsystemByType() const noexcept
	{
		return System::FindSubsystemByType<TSubsystem>();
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
}
