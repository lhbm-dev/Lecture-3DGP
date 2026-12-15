/**
 * @file
 * @brief 입력에 따른 플레이어 이동, 점프, 사격 및 충돌 판정을 담당하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class PlayerController
 * @brief 입력에 따른 플레이어의 이동과 공격을 처리합니다.
 */
class PlayerController final : public TUK::Component
{
public:
	PlayerController() = default;
	~PlayerController() override = default;

protected:
	/**
	 * @brief 해당 컴포넌트의 초기 준비 단계에서 호출됩니다.
	 */
	void OnAwake() override;

	/**
	 * @brief 해당 컴포넌트의 첫 일반 갱신 직전에 호출됩니다.
	 */
	void OnStart() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 * @param deltaTime 이전 갱신 이후 경과 시간
	 */
	void OnUpdate(float deltaTime) override;

	/**
	 * @brief 충돌이 시작될 때 호출됩니다.
	 * @param[in] other 충돌한 상대 충돌체
	 */
	void OnCollisionEnter(TUK::Collider* other) override;

private:
	/**
	 * @brief 지정한 바닥 제외 조건으로 플레이어 객체의 충돌을 검사합니다.
	 * @param ignoreFloor 바닥을 검사 대상에서 제외하려면 true
	 * @return 지정한 대상과 해당 객체의 충돌 여부
	 */
	[[nodiscard]] bool IsColliding(bool ignoreFloor);

	/**
	 * @brief 이동 속도.
	 */
	float moveSpeed{ 10.0f };

	/**
	 * @brief 회전 속도.
	 */
	float rotationSpeed{ 180.0f };

	/**
	 * @brief 플레이어 객체가 위아래로 움직이는 속도.
	 */
	float verticalVelocity{ 0.0f };

	/**
	 * @brief 공중에 있는 플레이어 객체의 수직 속도에 적용할 가속도.
	 */
	float gravity{ -20.0f };

	/**
	 * @brief 플레이어가 점프를 시작할 때 적용할 위쪽 속도.
	 */
	float jumpSpeed{ 8.0f };

	/**
	 * @brief 플레이어 객체가 바닥에 닿아 있는지 여부.
	 */
	bool isGrounded{ false };

	/**
	 * @brief 다음 발사가 가능한 시점을 판정하는 시간값.
	 */
	float fireTimer{ 0.0f };

	/**
	 * @brief 발사한 뒤 다음 발사까지 필요한 최소 간격.
	 */
	float fireCooldown{ 0.2f };

	/**
	 * @brief 발사체 속도.
	 */
	float projectileSpeed{ 40.0f };

	/**
	 * @brief 발사체 수명.
	 */
	float projectileLifetime{ 2.0f };

	/**
	 * @brief 게임 오버 발생 여부.
	 */
	bool gameOverTriggered{ false };
};
