#pragma once

#include <concepts>
#include <functional>

#include "System.hpp"
#include "EngineSubsystem.hpp"

namespace TUK
{
	class App;

	/**
	 * @class Engine
	 * @brief 앱 실행을 시작하고 엔진 프레임과 종료 순서를 제어합니다.
	 */
	class Engine : public System
	{
	public:
		/**
		 * @brief `Engine` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param app 앱
		 */
		explicit Engine(App& app) noexcept;

		/**
		 * @brief `Run`를 처리합니다.
		 * @return 엔진이 종료될 때 반환하는 종료 코드
		 */
		[[nodiscard]] I32 Run();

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
		 * @brief 지정한 형식의 서브시스템을 해당 엔진에서 조회합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @return 지정한 형식으로 등록된 엔진 서브시스템의 포인터
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetSubsystem();

		/**
		 * @brief 지정한 형식의 서브시스템을 해당 엔진에서 조회합니다.
		 * @tparam TSubsystem 등록하거나 조회할 서브시스템 타입
		 * @return 지정한 형식으로 등록된 엔진 서브시스템의 포인터
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] const TSubsystem* GetSubsystem() const;

		/**
		 * @brief `Subsystems`를 반환합니다.
		 * @return `Subsystems`
		 */
		[[nodiscard]] auto GetSubsystems();

		/**
		 * @brief `Subsystems`를 반환합니다.
		 * @return `Subsystems`
		 */
		[[nodiscard]] const auto GetSubsystems() const;

		/**
		 * @brief 인스턴스를 반환합니다.
		 * @return 인스턴스 참조
		 */
		[[nodiscard]] static Engine& GetInstance();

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
		App* app = nullptr;
	};

	inline Engine::Engine(App& app) noexcept
		: app(&app)
	{
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	TSubsystem* Engine::AddSubsystem()
	{
		return System::AddSubsystem<TSubsystem>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	TSubsystem* Engine::GetSubsystem()
	{
		return System::GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	const TSubsystem* Engine::GetSubsystem() const
	{
		return System::GetSubsystem<TSubsystem>();
	}

	inline auto Engine::GetSubsystems()
	{
		return System::GetSubsystems<EngineSubsystem>();
	}

	inline const auto Engine::GetSubsystems() const
	{
		return System::GetSubsystems<EngineSubsystem>();
	}

	inline Engine& Engine::GetInstance()
	{
		return *instance;
	}
}
