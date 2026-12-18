/**
 * @file
 * @brief 월드 서브시스템 등록과 렌더 서브시스템의 프레임 렌더 콜백 연결 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/App.hpp"
#include "../Core/Delegate.hpp"
#include "../Core/Logger.hpp"
#include "../Core/PluginBase.hpp"
#include "../Core/SystemContext.hpp"

#include "../Graphics/RenderSubsystem.hpp"

#include "WorldSubsystem.hpp"

namespace TUK
{
	/**
	 * @class WorldPlugin
	 * @brief 월드 서브시스템 등록과 렌더 서브시스템의 프레임 렌더 콜백 연결 기능을 제공합니다.
	 * @tparam TWorldSubsystem 설치할 월드 서브시스템 타입
	 */
	template <std::derived_from<WorldSubsystem> TWorldSubsystem = WorldSubsystem>
	class WorldPlugin final : public PluginBase
	{
	public:
		/**
		 * @brief 해당 플러그인이 설치될 때 호출되어 월드 서브시스템을 등록하고 렌더 콜백을 연결합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 월드 서브시스템 등록에 성공했으면 계속 진행, 실패하면 실패
		 */
		SystemStatus OnInstall(SystemContext& context) override;

		/**
		 * @brief 해당 플러그인이 해제될 때 호출되어 등록한 월드 렌더링 리스너를 정리합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnUninstall(SystemContext& context) override;

	private:
		/**
		 * @brief 월드 렌더링 콜백 리스너 식별자.
		 */
		Delegate<SystemContext&>::ListenerId renderWorldListenerId = 0;
	};

	template <std::derived_from<WorldSubsystem> TWorldSubsystem>
	SystemStatus WorldPlugin<TWorldSubsystem>::OnInstall(SystemContext& context)
	{
		TWorldSubsystem* worldSubsystem = context.GetApp().AddSubsystem<TWorldSubsystem>();
		if (!worldSubsystem)
		{
			LOG_ERROR("월드 서브시스템을 추가하지 못했습니다.");
			return SystemStatus::FAILURE;
		}

		if (RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>())
		{
			renderWorldListenerId = renderSubsystem->OnRender().AddListener(
				[worldSubsystem](SystemContext& context)
				{
					worldSubsystem->PreRender(context);
					worldSubsystem->Render(context);
					worldSubsystem->PostRender(context);
				});
		}

		return SystemStatus::CONTINUE;
	}

	template <std::derived_from<WorldSubsystem> TWorldSubsystem>
	void WorldPlugin<TWorldSubsystem>::OnUninstall(SystemContext& context)
	{
		if (renderWorldListenerId == 0)
		{
			return;
		}

		if (RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>())
		{
			renderSubsystem->OnRender().RemoveListener(renderWorldListenerId);
		}

		renderWorldListenerId = 0;
	}
}
