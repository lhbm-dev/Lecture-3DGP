/**
 * @file
 * @brief 렌더링 서브시스템 등록과 디스플레이 이벤트 연결 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/PluginBase.hpp"

#include "../Platform/EventSubsystem.hpp"

namespace TUK
{
	/**
	 * @class RenderPlugin
	 * @brief 렌더링 서브시스템 등록과 디스플레이 이벤트 연결 기능을 제공합니다.
	 */
	class RenderPlugin final : public PluginBase
	{
	public:
		/**
		 * @brief 플러그인이 엔진에 설치될 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 설치를 마쳤으면 계속 진행, 이벤트 서브시스템이 없거나 등록에 실패하면 실패
		 */
		SystemStatus OnInstall(SystemContext& context) override;

		/**
		 * @brief 플러그인이 엔진에서 해제될 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnUninstall(SystemContext& context) override;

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
