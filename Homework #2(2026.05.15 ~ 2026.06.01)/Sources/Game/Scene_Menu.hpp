/**
 * @file
 * @brief 스테이지 선택 메뉴 화면의 표시 요소와 조작 대상을 구성하는 장면을 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class Scene_Menu
 * @brief 메뉴 장면의 표시 요소와 조작 대상을 구성합니다.
 */
class Scene_Menu final : public TUK::Scene
{
public:
	Scene_Menu() = default;
	~Scene_Menu() override = default;

protected:
	/**
	 * @brief 해당 장면을 불러오는 단계에서 호출됩니다.
	 */
	void OnLoad() override;

	/**
	 * @brief 해당 장면을 내리는 단계에서 호출됩니다.
	 */
	void OnUnload() override;
};
