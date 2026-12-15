/**
 * @file
 * @brief 적 게임 객체의 추적 이동, 중력 적용 및 피격 폭발 처리를 담당하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class EnemyController
 * @brief 적 객체의 이동과 공격 동작을 제어합니다.
 */
class EnemyController final : public TUK::Component
{
public:
	EnemyController() = default;
	~EnemyController() override = default;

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
	 * @brief 지정한 바닥 제외 조건으로 적 객체의 충돌을 검사합니다.
	 * @param ignoreFloor 바닥을 검사 대상에서 제외하려면 true
	 * @return 지정한 대상과 해당 객체의 충돌 여부
	 */
	[[nodiscard]] bool IsColliding(bool ignoreFloor);

	/**
	 * @brief 지정한 위치에 폭발 파티클을 생성합니다.
	 * @param[in] origin 폭발이 발생한 월드 위치
	 */
	void SpawnExplosionParticles(const TUK::Vector3D& origin);

	/**
	 * @brief 이동 속도.
	 */
	float moveSpeed{ 5.0f };

	/**
	 * @brief 감지 범위.
	 */
	float detectionRange{ 15.0f };

	/**
	 * @brief 회전 속도.
	 */
	float rotationSpeed{ 120.0f };

	/**
	 * @brief 적 객체가 위아래로 움직이는 속도.
	 */
	float verticalVelocity{ 0.0f };

	/**
	 * @brief 공중에 있는 적 객체의 수직 속도에 적용할 가속도.
	 */
	float gravity{ -20.0f };

	/**
	 * @brief 적 객체가 바닥에 닿아 있는지 여부.
	 */
	bool isGrounded{ false };

	/**
	 * @brief 적 객체가 플레이어를 감지했는지 여부.
	 */
	bool hasDetectedPlayer{ false };
};
