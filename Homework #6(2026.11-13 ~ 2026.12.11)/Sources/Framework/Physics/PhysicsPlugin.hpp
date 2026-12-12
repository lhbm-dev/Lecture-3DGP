#pragma once

#include "../Core/PluginBase.hpp"

namespace TUK
{
	/**
	 * @class PhysicsPlugin
	 * @brief 물리 서브시스템을 앱에 설치합니다.
	 */
	class PhysicsPlugin final : public PluginBase
	{
	public:
		/**
		 * @brief 물리 서브시스템을 앱에 등록합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 물리 서브시스템을 등록했으면 계속 진행, 실패하면 실패
		 */
		SystemStatus OnInstall(SystemContext& systemContext) override;

		/**
		 * @brief 설치 과정에서 등록한 연결 상태를 해제합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnUninstall([[maybe_unused]] SystemContext& systemContext) override;
	};
}
