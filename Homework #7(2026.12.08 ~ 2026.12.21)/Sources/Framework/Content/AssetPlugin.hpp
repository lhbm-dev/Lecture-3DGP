/**
 * @file
 * @brief 에셋 서브시스템과 표준 임포터 등록 및 월드 생명주기 이벤트 연결 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Delegate.hpp"
#include "../Core/PluginBase.hpp"

namespace TUK
{
	class WorldBase;

	/**
	 * @class AssetPlugin
	 * @brief 에셋 서브시스템과 표준 임포터 등록 및 월드 생명주기 이벤트 연결 기능을 제공합니다.
	 */
	class AssetPlugin final : public PluginBase
	{
	public:
		/**
		 * @brief 플러그인이 엔진에 설치될 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 에셋 서브시스템 등록에 성공했으면 계속 진행, 실패하면 실패
		 */
		SystemStatus OnInstall(SystemContext& context) override;

		/**
		 * @brief 플러그인이 엔진에서 해제될 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnUninstall(SystemContext& context) override;

	private:
		/**
		 * @brief 월드 진입 완료 이벤트 리스너 식별자.
		 */
		Delegate<const WorldBase*>::ListenerId enterWorldListenerId = 0;

		/**
		 * @brief 월드 퇴장 완료 이벤트 리스너 식별자.
		 */
		Delegate<WorldBase*>::ListenerId exitWorldListenerId = 0;
	};
}
