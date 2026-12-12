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
	 * @brief 월드 서브시스템을 등록하고 렌더링 서브시스템의 프레임 렌더 콜백과 연결합니다.
	 * @tparam TWorldSubsystem 설치할 월드 서브시스템 타입
	 */
	template <std::derived_from<WorldSubsystem> TWorldSubsystem = WorldSubsystem>
	class WorldPlugin final : public PluginBase
	{
	public:
		/**
		 * @brief 월드 서브시스템을 앱에 등록하고 렌더 서브시스템이 있으면 렌더링 콜백을 연결합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 월드 서브시스템 등록에 성공했으면 계속 진행, 실패하면 실패
		 */
		SystemStatus OnInstall(SystemContext& systemContext) override;

		/**
		 * @brief 설치 시 등록한 월드 렌더링 리스너를 해제합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnUninstall(SystemContext& systemContext) override;

	private:
		/**
		 * @brief 월드 렌더링 콜백 리스너 식별자.
		 */
		Delegate<SystemContext&>::ListenerId renderWorldListenerId = 0;
	};

	template <std::derived_from<WorldSubsystem> TWorldSubsystem>
	SystemStatus WorldPlugin<TWorldSubsystem>::OnInstall(SystemContext& systemContext)
	{
		TWorldSubsystem* worldSubsystem = systemContext.GetApp().AddSubsystem<TWorldSubsystem>();
		if (!worldSubsystem)
		{
			LOG_ERROR("월드 서브시스템을 추가하지 못했습니다.");
			return SystemStatus::FAILURE;
		}

		if (RenderSubsystem* renderSubsystem = systemContext.GetEngineSubsystem<RenderSubsystem>())
		{
			renderWorldListenerId = renderSubsystem->OnRender().AddListener([worldSubsystem](SystemContext& context)
			{
				worldSubsystem->PreRender(context);
				worldSubsystem->Render(context);
				worldSubsystem->PostRender(context);
			});
		}

		return SystemStatus::CONTINUE;
	}

	template <std::derived_from<WorldSubsystem> TWorldSubsystem>
	void WorldPlugin<TWorldSubsystem>::OnUninstall(SystemContext& systemContext)
	{
		if (renderWorldListenerId == 0)
		{
			return;
		}

		if (RenderSubsystem* renderSubsystem = systemContext.GetEngineSubsystem<RenderSubsystem>())
		{
			renderSubsystem->OnRender().RemoveListener(renderWorldListenerId);
		}
		renderWorldListenerId = 0;
	}
}
