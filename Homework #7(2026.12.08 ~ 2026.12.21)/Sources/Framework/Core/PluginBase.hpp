/**
 * @file
 * @brief 서브시스템과 이벤트 연결을 설치하고 해제하는 플러그인 인터페이스를 선언합니다.
 */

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
		 * @brief 해당 플러그인이 시스템에 설치될 때 호출되어 서브시스템 등록과 이벤트 연결을 수행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 설치를 마쳤으면 계속 진행, 선행 서브시스템 누락 등으로 실패하면 실패
		 */
		virtual SystemStatus OnInstall(SystemContext& context) = 0;

		/**
		 * @brief 해당 플러그인이 시스템에서 해제될 때 호출되어 등록한 리스너와 연결 상태를 정리합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		virtual void OnUninstall(SystemContext& context) = 0;
	};
}
