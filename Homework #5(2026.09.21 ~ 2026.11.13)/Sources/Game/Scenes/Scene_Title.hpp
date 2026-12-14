/**
 * @file
 * @brief 타이틀 화면의 배경 연출과 스테이지 선택 UI를 구성하는 장면을 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"

/**
 * @class Scene_Title
 * @brief 타이틀 화면의 표시 요소와 진입 동작을 구성합니다.
 */
class Scene_Title : public TUK::Scene
{
public:
	using Scene::Scene;

	/**
	 * @brief 해당 장면에 들어갈 때 호출됩니다.
	 */
	void OnEnter() override;
};
