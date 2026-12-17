/**
 * @file
 * @brief 게임 측 서브시스템 관리와 프레임 갱신 제어 인터페이스를 선언합니다.
 */

#pragma once

#include "AppSubsystem.hpp"
#include "System.hpp"
#include "SystemStatus.hpp"

namespace TUK
{
	/**
	 * @class App
	 * @brief 게임 측 서브시스템 관리와 프레임 갱신 제어 기능을 제공합니다.
	 */
	class App : public System<AppSubsystem>
	{
	public:
		/**
		 * @brief 해당 앱을 초기화합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 앱 초기화 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus Startup(SystemContext& context) override;

		/**
		 * @brief 앱 서브시스템의 사전 갱신, 고정 주기 갱신, 일반 갱신, 후처리를 순서대로 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 각 단계에서 처음 반환된 종료 또는 실패 상태, 모든 단계가 끝나면 계속 진행
		 */
		SystemStatus Routine(SystemContext& context) override;

		/**
		 * @brief 해당 앱을 종료합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void Shutdown(SystemContext& context) override;

	private:
		/**
		 * @brief 고정 주기 및 일반 갱신에 앞서 앱 서브시스템의 사전 갱신을 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus EarlyUpdate(SystemContext& context);

		/**
		 * @brief 앱 서브시스템에 한 번의 고정 주기 갱신을 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus FixedUpdate(SystemContext& context);

		/**
		 * @brief 고정 주기 처리가 끝난 뒤 앱 서브시스템의 일반 프레임 갱신을 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus Update(SystemContext& context);

		/**
		 * @brief 일반 갱신이 끝난 뒤 앱 서브시스템의 후처리를 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus LateUpdate(SystemContext& context);
	};
}
