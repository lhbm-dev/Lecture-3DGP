/**
 * @file
 * @brief 시간, 디스플레이 및 이벤트 엔진 서브시스템의 일괄 설치 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/PluginBase.hpp"

namespace TUK
{
	/**
	 * @class PlatformPlugin
	 * @brief 시간, 디스플레이 및 이벤트 엔진 서브시스템의 일괄 설치 기능을 제공합니다.
	 */
	class PlatformPlugin final : public PluginBase
	{
	public:
		/**
		 * @brief 해당 플러그인이 설치될 때 호출되어 플랫폼 서브시스템을 엔진에 등록합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 모든 플랫폼 서브시스템을 등록했으면 계속 진행, 실패하면 실패
		 */
		SystemStatus OnInstall(SystemContext& context) override;

		/**
		 * @brief 해당 플러그인이 해제될 때 호출되어 설치 과정에서 등록한 연결 상태를 정리합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnUninstall([[maybe_unused]] SystemContext& context) override;
	};
}
