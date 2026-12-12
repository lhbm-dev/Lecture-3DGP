#pragma once

#include "SystemStatus.hpp"
#include "Types.hpp"

namespace TUK
{
	class SystemContext;

	/**
	 * @class PluginBase
	 * @brief 관련 서브시스템 등록과 상호 이벤트 연결을 하나의 설치 단위로 제공합니다.
	 */
	class PluginBase
	{
	public:
		PluginBase() noexcept = default;
		virtual ~PluginBase() noexcept = default;

		PluginBase(const PluginBase&) = delete;
		PluginBase& operator=(const PluginBase&) = delete;

		PluginBase(PluginBase&&) = delete;
		PluginBase& operator=(PluginBase&&) = delete;

		/**
		 * @brief 담당하는 서브시스템을 등록하고 필요한 상호 이벤트 연결을 구성합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 설치를 마쳤으면 계속 진행, 선행 서브시스템 누락 등으로 실패하면 실패
		 */
		virtual SystemStatus OnInstall(SystemContext& systemContext) = 0;

		/**
		 * @brief 설치 과정에서 등록한 리스너와 연결 상태를 해제합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		virtual void OnUninstall(SystemContext& systemContext) = 0;
	};
}
