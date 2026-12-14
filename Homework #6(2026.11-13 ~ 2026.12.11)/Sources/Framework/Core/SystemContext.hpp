/**
 * @file
 * @brief 현재 실행 중인 엔진과 앱 및 각 서브시스템에 접근하는 인터페이스를 선언합니다.
 */

#pragma once

#include "App.hpp"
#include "Engine.hpp"

namespace TUK
{
	/**
	 * @class SystemContext
	 * @brief 현재 실행 중인 엔진과 앱 및 각 서브시스템에 접근하는 기능을 제공합니다.
	 */
	class SystemContext final
	{
	public:
		SystemContext() = delete;

		/**
		 * @brief 지정한 엔진과 앱을 참조하는 실행 컨텍스트를 초기화합니다.
		 * @param[in] engine 현재 실행을 구동하는 엔진
		 * @param[in] app 현재 엔진이 구동하는 앱
		 */
		SystemContext(Engine& engine, App& app) noexcept;
		~SystemContext() noexcept = default;

		SystemContext(const SystemContext&) = delete;
		SystemContext& operator=(const SystemContext&) = delete;

		SystemContext(SystemContext&&) = delete;
		SystemContext& operator=(SystemContext&&) = delete;

		/**
		 * @brief 해당 실행을 구동하는 엔진을 조회합니다.
		 * @return 현재 실행을 구동하는 엔진
		 */
		[[nodiscard]] Engine& GetEngine() const noexcept;

		/**
		 * @brief 해당 실행에서 엔진이 구동하는 앱을 조회합니다.
		 * @return 현재 엔진이 구동하는 앱
		 */
		[[nodiscard]] App& GetApp() const noexcept;

		/**
		 * @brief 지정한 타입으로 등록된 엔진 서브시스템을 조회합니다.
		 * @tparam TSubsystem 조회할 엔진 서브시스템 타입
		 * @return 지정한 타입으로 등록된 엔진 서브시스템, 등록되어 있지 않으면 널 값
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetEngineSubsystem() const noexcept;

		/**
		 * @brief 지정한 타입으로 등록된 앱 서브시스템을 조회합니다.
		 * @tparam TSubsystem 조회할 앱 서브시스템 타입
		 * @return 지정한 타입으로 등록된 앱 서브시스템, 등록되어 있지 않으면 널 값
		 */
		template <std::derived_from<AppSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* GetAppSubsystem() const noexcept;

		/**
		 * @brief 지정한 타입 또는 그 파생 타입의 엔진 서브시스템을 찾습니다.
		 * @tparam TSubsystem 찾을 엔진 서브시스템의 기반 또는 파생 타입
		 * @return 일치하거나 파생된 엔진 서브시스템, 없으면 널 값
		 */
		template <std::derived_from<EngineSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* FindEngineSubsystemByType() const noexcept;

		/**
		 * @brief 지정한 타입 또는 그 파생 타입의 앱 서브시스템을 찾습니다.
		 * @tparam TSubsystem 찾을 앱 서브시스템의 기반 또는 파생 타입
		 * @return 일치하거나 파생된 앱 서브시스템, 없으면 널 값
		 */
		template <std::derived_from<AppSubsystem> TSubsystem>
		[[nodiscard]] TSubsystem* FindAppSubsystemByType() const noexcept;

	private:
		/**
		 * @brief 현재 실행을 구동하는 엔진.
		 */
		Engine& engine;

		/**
		 * @brief 현재 엔진이 구동하는 앱.
		 */
		App& app;
	};

	inline SystemContext::SystemContext(Engine& engine, App& app) noexcept
		: engine(engine)
		, app(app)
	{
	}

	inline Engine& SystemContext::GetEngine() const noexcept
	{
		return engine;
	}

	inline App& SystemContext::GetApp() const noexcept
	{
		return app;
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	TSubsystem* SystemContext::GetEngineSubsystem() const noexcept
	{
		return engine.GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	TSubsystem* SystemContext::GetAppSubsystem() const noexcept
	{
		return app.GetSubsystem<TSubsystem>();
	}

	template <std::derived_from<EngineSubsystem> TSubsystem>
	TSubsystem* SystemContext::FindEngineSubsystemByType() const noexcept
	{
		return engine.FindSubsystemByType<TSubsystem>();
	}

	template <std::derived_from<AppSubsystem> TSubsystem>
	TSubsystem* SystemContext::FindAppSubsystemByType() const noexcept
	{
		return app.FindSubsystemByType<TSubsystem>();
	}
}
