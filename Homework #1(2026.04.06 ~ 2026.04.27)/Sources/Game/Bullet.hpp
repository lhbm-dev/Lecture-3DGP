/**
 * @file
 * @brief 탄환의 직진 이동과 수명 만료 처리를 담당하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class Bullet
 * @brief 탄환의 이동과 수명을 갱신합니다.
 */
class Bullet final : public TUK::Component
{
public:
	~Bullet() override = default;

protected:
	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

private:
	/**
	 * @brief 속도.
	 */
	float speed{ 100.0f };

	/**
	 * @brief 경과 시간.
	 */
	float elapsedTime{ 0.0f };

	/**
	 * @brief 수명.
	 */
	float lifetime{ 2.5f };
};
