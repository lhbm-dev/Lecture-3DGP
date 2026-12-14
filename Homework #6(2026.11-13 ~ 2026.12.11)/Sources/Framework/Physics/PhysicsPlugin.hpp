/**
 * @file
 * @brief 물리 서브시스템을 앱에 설치하는 플러그인 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/PluginBase.hpp"

namespace TUK
{
	/**
	 * @class PhysicsPlugin
	 * @brief 물리 서브시스템을 앱에 설치하는 플러그인 기능을 제공합니다.
	 */
	class PhysicsPlugin final : public PluginBase
	{
	public:
		/**
		 * @brief 해당 플러그인이 설치될 때 호출되어 물리 서브시스템을 앱에 등록합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 물리 서브시스템을 등록했으면 계속 진행, 실패하면 실패
		 */
		SystemStatus OnInstall(SystemContext& context) override;

		/**
		 * @brief 해당 플러그인이 해제될 때 호출되어 설치 과정에서 등록한 연결 상태를 정리합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnUninstall([[maybe_unused]] SystemContext& context) override;
	};
}
