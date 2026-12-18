/**
 * @file
 * @brief 7차 과제 실행에 필요한 플랫폼 및 렌더링 플러그인 구성 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"

/**
 * @class MyEngine
 * @brief 7차 과제 실행에 필요한 플랫폼 및 렌더링 플러그인 구성 기능을 제공합니다.
 */
class MyEngine : public TUK::Engine
{
public:
	/**
	 * @brief 해당 엔진을 초기화합니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 * @return 엔진 구성을 완료했으면 계속 진행, 준비에 실패했으면 실패
	 */
	TUK::SystemStatus Startup(TUK::SystemContext& context) override;
};
