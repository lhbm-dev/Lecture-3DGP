#pragma once

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"

/**
 * @class World_Title
 * @brief 타이틀 메뉴와 각 레벨을 시작하거나 게임을 종료하는 사용자 인터페이스를 구성합니다.
 */
class World_Title : public TUK::World
{
public:
	/**
	 * @brief 해당 월드에 들어갈 때 호출됩니다.
	 */
	void OnEnter(TUK::SystemContext&) override;
};
