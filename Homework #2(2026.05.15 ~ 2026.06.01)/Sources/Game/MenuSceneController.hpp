/**
 * @file
 * @brief 스테이지 선택 메뉴 화면의 마우스 피킹과 장면 전환 입력을 처리하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class MenuSceneController
 * @brief 메뉴 항목과 선택 입력에 따른 장면 전환을 처리합니다.
 */
class MenuSceneController final : public TUK::Component
{
public:
	MenuSceneController() = default;
	~MenuSceneController() override = default;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 * @param deltaTime 이전 갱신 이후 경과 시간
	 */
	void OnUpdate(float deltaTime) override;

	/**
	 * @brief 카메라를 지정합니다.
	 * @param[in] newCamera 마우스 피킹 광선 생성에 사용할 카메라
	 */
	void SetCamera(TUK::Camera* newCamera) noexcept;

private:
	/**
	 * @brief 카메라.
	 */
	TUK::Camera* camera{ nullptr };
};
