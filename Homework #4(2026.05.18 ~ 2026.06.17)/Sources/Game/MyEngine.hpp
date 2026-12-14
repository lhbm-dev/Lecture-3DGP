/**
 * @file
 * @brief 과제 전용 엔진 초기화 클래스 `MyEngine`을 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"

/**
 * @class MyEngine
 * @brief 프로그램의 엔진 초기화와 실행 제어를 구성합니다.
 */
class MyEngine : public TUK::Engine
{
	using Engine::Engine;

public:
	/**
	 * @brief 해당 엔진을 초기화합니다.
	 * @return 엔진 구성을 완료했으면 계속 진행, 준비에 실패했으면 실패
	 */
	TUK::SystemStatus Startup() override;
};
