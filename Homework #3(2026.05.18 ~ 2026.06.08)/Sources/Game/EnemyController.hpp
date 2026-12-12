#pragma once

#include <random>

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

	/**
	 * @brief 표시용 좌우 회전 오프셋 도 단위를 반환합니다.
	 * @return 표시용 좌우 회전 오프셋 도 단위
	 */
	[[nodiscard]] float GetVisualYawOffsetDegrees() const noexcept;

	/**
	 * @brief 표시용 좌우 회전 오프셋 도 단위를 지정합니다.
	 * @param newYawDegrees 좌우 회전 도 단위
	 */
	void SetVisualYawOffsetDegrees(float newYawDegrees) noexcept;

	/**
	 * @brief `Die`를 처리합니다.
	 */
	void Die();

protected:
	/**
	 * @brief 해당 컴포넌트의 초기 준비 단계에서 호출됩니다.
	 */
	void OnAwake() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

	/**
	 * @brief `CollisionEnter`를 알리는 이벤트에 대응합니다.
	 * @param other 연산 또는 비교에 사용할 상대 값
	 */
	void OnCollisionEnter(TUK::Collider* other) override;

private:
	/**
	 * @brief acquire 플레이어 대상을 처리합니다.
	 */
	void AcquirePlayerTarget();

	/**
	 * @brief 선 of 시야 to 플레이어 포함 여부를 확인합니다.
	 * @param newTransform 변환
	 * @return 해당 적에서 플레이어까지의 시야 확보 여부
	 */
	[[nodiscard]] bool HasLineOfSightToPlayer(TUK::Transform* newTransform) const;

	/**
	 * @brief `Wander`를 갱신합니다.
	 * @param newDeltaTime 이전 갱신 이후 경과 시간
	 * @param newTransform 변환
	 */
	void UpdateWander(float newDeltaTime, TUK::Transform* newTransform);

	/**
	 * @brief pick 새 배회 상태를 처리합니다.
	 */
	void PickNewWanderState();

	/**
	 * @brief in 방향을 이동합니다.
	 * @param newTransform 변환
	 * @param[in] direction 방향
	 * @param newSpeed 속도
	 * @param newDeltaTime 이전 갱신 이후 경과 시간
	 */
	void MoveInDirection(
		TUK::Transform*      newTransform,
		const TUK::Vector3D& direction,
		float                newSpeed,
		float                newDeltaTime);

	/**
	 * @brief 면 방향을 처리합니다.
	 * @param newTransform 변환
	 * @param[in] direction 방향
	 */
	void FaceDirection(TUK::Transform* newTransform, const TUK::Vector3D& direction);

	/**
	 * @brief 발사체를 생성해 발사합니다.
	 * @param newTransform 변환
	 * @param[in] direction 방향
	 */
	void FireProjectile(TUK::Transform* newTransform, const TUK::Vector3D& direction);

	/**
	 * @brief `SpawnExplosionParticles`를 처리합니다.
	 * @param[in] center 중심
	 */
	void SpawnExplosionParticles(const TUK::Vector3D& center);

	/**
	 * @brief 플레이어 대상.
	 */
	TUK::Transform* playerTarget{ nullptr };

	/**
	 * @brief 배회 방향.
	 */
	TUK::Vector3D wanderDirection{ TUK::Vector3D::GetForward() };

	/**
	 * @brief 배회 시간의 남은 값.
	 */
	float wanderTimeRemaining{ 0.0f };

	/**
	 * @brief 공격 타이머.
	 */
	float attackTimer{ 0.0f };

	/**
	 * @brief 이동 속도.
	 */
	float moveSpeed{ 8.0f };

	/**
	 * @brief 감지 범위.
	 */
	float detectionRange{ 180.0f };

	/**
	 * @brief chase stop 거리.
	 */
	float chaseStopDistance{ 35.0f };

	/**
	 * @brief 공격 범위.
	 */
	float attackRange{ 60.0f };

	/**
	 * @brief 공격 재사용 대기 시간.
	 */
	float attackCooldown{ 1.0f };

	/**
	 * @brief 발사체 속도.
	 */
	float projectileSpeed{ 70.0f };

	/**
	 * @brief 발사체 수명.
	 */
	float projectileLifetime{ 3.0f };

	/**
	 * @brief 배회 지속 시간 최솟값.
	 */
	float wanderDurationMin{ 1.5f };

	/**
	 * @brief 배회 지속 시간 최댓값.
	 */
	float wanderDurationMax{ 4.0f };

	/**
	 * @brief 표시용 좌우 회전 오프셋 도 단위.
	 */
	float visualYawOffsetDegrees{ 0.0f };

	/**
	 * @brief turn 속도.
	 */
	float turnSpeed{ 360.0f };

	/**
	 * @brief `Dying` 여부.
	 */
	bool isDying{ false };

	/**
	 * @brief 난수 엔진.
	 */
	std::mt19937 randomEngine{ std::random_device{}() };
};
