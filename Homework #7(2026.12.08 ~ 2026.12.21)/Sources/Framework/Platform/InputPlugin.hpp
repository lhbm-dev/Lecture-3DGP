/**
 * @file
 * @brief 입력 서브시스템 등록과 플랫폼·디스플레이 이벤트 연결 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/PluginBase.hpp"

#include "EventSubsystem.hpp"

namespace TUK
{
	/**
	 * @class InputPlugin
	 * @brief 입력 서브시스템 등록과 플랫폼·디스플레이 이벤트 연결 기능을 제공합니다.
	 */
	class InputPlugin final : public PluginBase
	{
	public:
		/**
		 * @brief 해당 플러그인이 설치될 때 호출되어 입력 서브시스템을 등록하고 이벤트를 연결합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 설치를 마쳤으면 계속 진행, 이벤트 서브시스템이 없거나 등록에 실패하면 실패
		 */
		SystemStatus OnInstall(SystemContext& context) override;

		/**
		 * @brief 해당 플러그인이 해제될 때 호출되어 등록한 입력 및 디스플레이 이벤트 리스너를 정리합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnUninstall(SystemContext& context) override;

	private:
		/**
		 * @brief 입력 활성화 이벤트 리스너 식별자.
		 */
		EventSubsystem::ListenerId inputActivationListenerId = 0;

		/**
		 * @brief 디스플레이 생성 이벤트 리스너 식별자.
		 */
		EventSubsystem::ListenerId displayCreateListenerId = 0;

		/**
		 * @brief 디스플레이 닫힘 이벤트 리스너 식별자.
		 */
		EventSubsystem::ListenerId displayCloseListenerId = 0;

		/**
		 * @brief 디스플레이 포커스 이벤트 리스너 식별자.
		 */
		EventSubsystem::ListenerId displayFocusListenerId = 0;
	};
}
