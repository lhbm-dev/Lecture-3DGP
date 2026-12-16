/**
 * @file
 * @brief 타이틀 메뉴와 레벨 시작·게임 종료 사용자 인터페이스 구성 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"

/**
 * @class World_Title
 * @brief 타이틀 메뉴와 레벨 시작·게임 종료 사용자 인터페이스 구성 기능을 제공합니다.
 */
class World_Title : public TUK::WorldBase
{
public:
	/**
	 * @brief 해당 월드에 들어갈 때 호출됩니다.
	 */
	void OnEnter(TUK::SystemContext&) override;
};
