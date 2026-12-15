/**
 * @file
 * @brief 타이틀 화면의 표시 요소와 진입 구성을 담당하는 장면을 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class Scene_Title
 * @brief 타이틀 화면의 표시 요소와 진입 동작을 구성합니다.
 */
class Scene_Title final : public TUK::Scene
{
public:
	Scene_Title() = default;
	~Scene_Title() override = default;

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
