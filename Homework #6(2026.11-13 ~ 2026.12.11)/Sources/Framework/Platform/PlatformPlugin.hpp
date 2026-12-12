#pragma once

#include "../Core/PluginBase.hpp"

namespace TUK
{
	/**
	 * @class PlatformPlugin
	 * @brief 시간, 디스플레이 및 이벤트 엔진 서브시스템을 한 번에 설치합니다.
	 */
	class PlatformPlugin final : public PluginBase
	{
	public:
		/**
		 * @brief 시간, 디스플레이, 이벤트 서브시스템을 엔진에 등록합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 모든 플랫폼 서브시스템을 등록했으면 계속 진행, 실패하면 실패
		 */
		SystemStatus OnInstall(SystemContext& systemContext) override;

		/**
		 * @brief 설치 과정에서 등록한 연결 상태를 해제합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnUninstall([[maybe_unused]] SystemContext& systemContext) override;
	};
}
