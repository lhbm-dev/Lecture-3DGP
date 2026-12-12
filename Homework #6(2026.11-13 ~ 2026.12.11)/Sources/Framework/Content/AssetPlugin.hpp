#pragma once

#include "../Core/Delegate.hpp"
#include "../Core/PluginBase.hpp"

namespace TUK
{
	class World;

	/**
	 * @class AssetPlugin
	 * @brief 에셋 서브시스템과 표준 임포터를 등록하고 월드 진입·퇴장 이벤트를 연결합니다.
	 */
	class AssetPlugin final : public PluginBase
	{
	public:
		/**
		 * @brief 에셋 서브시스템과 임포터를 등록하고, 렌더·월드 서브시스템이 있으면 GPU 임포터와 생명주기 이벤트를 연결합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 에셋 서브시스템 등록에 성공했으면 계속 진행, 실패하면 실패
		 */
		SystemStatus OnInstall(SystemContext& systemContext) override;

		/**
		 * @brief 설치 시 등록한 월드 진입·퇴장 리스너를 해제합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnUninstall(SystemContext& systemContext) override;

	private:
		/**
		 * @brief 월드 진입 이벤트 리스너 식별자.
		 */
		Delegate<World*>::ListenerId enterWorldListenerId = 0;

		/**
		 * @brief 월드 퇴장 이벤트 리스너 식별자.
		 */
		Delegate<World*>::ListenerId exitWorldListenerId = 0;
	};
}
