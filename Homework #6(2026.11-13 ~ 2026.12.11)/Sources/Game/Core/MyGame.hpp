/**
 * @file
 * @brief 게임 실행에 필요한 플러그인, 입력 액션, 월드 및 디스플레이 구성 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"

/**
 * @class MyGame
 * @brief 게임 실행에 필요한 플러그인, 입력 액션, 월드 및 디스플레이 구성 기능을 제공합니다.
 */
class MyGame : public TUK::App
{
public:
	/**
	 * @brief 해당 게임을 초기화합니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 * @return 게임 실행에 필요한 구성을 마쳤는지 나타내는 시작 상태
	 */
	TUK::SystemStatus Startup(TUK::SystemContext& context) override;
};
