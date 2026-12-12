#pragma once

#include "../Core/PluginBase.hpp"

#include "../Platform/EventSubsystem.hpp"

namespace TUK
{
	/**
	 * @class RenderPlugin
	 * @brief 렌더링 서브시스템을 등록하고 디스플레이 생성·닫힘 이벤트를 연결합니다.
	 */
	class RenderPlugin final : public PluginBase
	{
	public:
		/**
		 * @brief 렌더링 서브시스템을 엔진에 등록하고 이벤트 서브시스템과 연결합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 설치를 마쳤으면 계속 진행, 이벤트 서브시스템이 없거나 등록에 실패하면 실패
		 */
		SystemStatus OnInstall(SystemContext& systemContext) override;

		/**
		 * @brief 설치 시 등록한 디스플레이 이벤트 리스너를 해제합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnUninstall(SystemContext& systemContext) override;

	private:
		/**
		 * @brief 디스플레이 생성 이벤트 리스너 식별자.
		 */
		EventSubsystem::ListenerId displayCreateListenerId = 0;

		/**
		 * @brief 디스플레이 닫힘 이벤트 리스너 식별자.
		 */
		EventSubsystem::ListenerId displayCloseListenerId = 0;
	};
}
