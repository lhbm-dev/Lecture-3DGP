/**
 * @file
 * @brief 사용자 입력에 따른 플레이어의 이동, 회전 및 탄환 발사를 처리하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class PlayerMovement
 * @brief 플레이어 입력을 이동과 회전에 반영합니다.
 */
class PlayerMovement : public TUK::Component
{
public:
	~PlayerMovement() override = default;

	/**
	 * @brief 플레이어 객체에 적용하는 이동 속도를 반환합니다.
	 * @return 플레이어 객체의 현재 이동 속도
	 */
	[[nodiscard]] float GetMoveSpeed() const;

	/**
	 * @brief 지정한 값으로 플레이어 객체의 이동 속도를 설정합니다.
	 * @param newMoveSpeed 플레이어 객체에 적용할 이동 속도
	 */
	void SetMoveSpeed(float newMoveSpeed);

protected:
	/**
	 * @brief 소유 객체에 해당 컴포넌트가 연결된 직후 호출됩니다.
	 */
	void OnAttach() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

private:
	/**
	 * @brief 이동 입력에 따라 플레이어 객체가 움직이는 속도.
	 */
	float moveSpeed{ 10.0f };

	/**
	 * @brief 플레이어 객체가 방향을 바꾸는 속도.
	 */
	float rotationSpeed{ 120.0f };

	/**
	 * @brief 플레이어 객체가 연속으로 발사할 수 있는 최소 간격.
	 */
	float fireCooldown{ 0.12f };

	/**
	 * @brief 플레이어 객체의 다음 발사 시점을 판정하는 시간값.
	 */
	float fireTimer{ 0.0f };

	/**
	 * @brief 플레이어 위치에서 발사체가 생성될 지점까지의 전방 거리.
	 */
	float bulletSpawnForwardOffset{ 2.2f };

	/**
	 * @brief 플레이어 위치에서 발사체가 생성될 지점까지의 위쪽 거리.
	 */
	float bulletSpawnUpOffset{ 0.2f };
};
