/**
 * @file
 * @brief 앱 실행과 엔진 프레임 생명주기 제어 인터페이스를 선언합니다.
 */

#pragma once

#include "EngineSubsystem.hpp"
#include "System.hpp"
#include "Types.hpp"

namespace TUK
{
	class App;

	/**
	 * @class Engine
	 * @brief 앱 실행과 엔진 프레임 생명주기 제어 기능을 제공합니다.
	 */
	class Engine : public System<EngineSubsystem>
	{
	public:
		/**
		 * @brief 해당 엔진을 초기화합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 엔진 초기화 결과에 따른 계속 진행 또는 실패 상태
		 */
		SystemStatus Startup(SystemContext& context) override;

		/**
		 * @brief 엔진 서브시스템의 사전 처리와 일반 갱신, 앱 갱신, 엔진 후처리를 순서대로 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 각 단계에서 처음 반환된 종료 또는 실패 상태, 모든 단계가 끝나면 계속 진행
		 */
		SystemStatus Routine(SystemContext& context) override;

		/**
		 * @brief 해당 엔진을 종료합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void Shutdown(SystemContext& context) override;

		/**
		 * @brief 해당 엔진과 앱을 시작하고 종료 조건에 도달할 때까지 프레임을 실행합니다.
		 * @param[in] target 실행할 앱
		 * @return 생명주기에서 반환된 종료 코드
		 */
		[[nodiscard]] I32 Run(App* target);

	private:
		/**
		 * @brief 앱을 갱신하기 전에 각 엔진 서브시스템의 사전 프레임 처리를 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus PreTick(SystemContext& context);

		/**
		 * @brief 앱을 갱신하기 전에 각 엔진 서브시스템의 일반 프레임 처리를 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus Tick(SystemContext& context);

		/**
		 * @brief 앱 갱신이 끝난 뒤 각 엔진 서브시스템의 프레임 후처리를 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 서브시스템이 요청한 첫 종료 또는 실패 상태, 모두 마치면 계속 진행
		 */
		SystemStatus PostTick(SystemContext& context);

		/**
		 * @brief 해당 엔진이 구동할 앱.
		 */
		App* app = nullptr;
	};
}
