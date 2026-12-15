/**
 * @file
 * @brief 적 게임 객체의 배회, 추적, 공격 및 피격 처리를 담당하는 컴포넌트를 선언합니다.
 */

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
	 * @brief 적의 사망을 처리하고 폭발 파티클을 생성한 뒤 객체를 제거합니다.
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
	 * @brief 충돌이 시작될 때 호출됩니다.
	 * @param[in] other 충돌한 상대 충돌체
	 */
	void OnCollisionEnter(TUK::Collider* other) override;

private:
	/**
	 * @brief 장면에서 추적 대상 플레이어를 찾아 설정합니다.
	 */
	void AcquirePlayerTarget();

	/**
	 * @brief 현재 적 위치에서 플레이어까지의 시야가 확보되었는지 확인합니다.
	 * @param[in] newTransform 시야 검사의 기준이 되는 적 변환
	 * @return 해당 적에서 플레이어까지의 시야 확보 여부
	 */
	[[nodiscard]] bool HasLineOfSightToPlayer(TUK::Transform* newTransform) const;

	/**
	 * @brief 배회 이동 상태를 갱신합니다.
	 * @param newDeltaTime 이전 갱신 이후 경과 시간
	 * @param[in,out] newTransform 이동시킬 적 객체의 변환
	 */
	void UpdateWander(float newDeltaTime, TUK::Transform* newTransform);

	/**
	 * @brief 다음 배회 이동 방향과 지속 시간을 무작위로 선택합니다.
	 */
	void PickNewWanderState();

	/**
	 * @brief 지정한 방향으로 정해진 속도와 경과 시간에 따라 이동합니다.
	 * @param[in,out] newTransform 이동시킬 적 객체의 변환
	 * @param[in] direction 이동 방향
	 * @param newSpeed 이동 속도
	 * @param newDeltaTime 이전 갱신 이후 경과 시간
	 */
	void MoveInDirection(
		TUK::Transform*      newTransform,
		const TUK::Vector3D& direction,
		float                newSpeed,
		float                newDeltaTime);

	/**
	 * @brief 지정한 수평 방향을 바라보도록 회전을 맞춥니다.
	 * @param[in,out] newTransform 회전시킬 적 객체의 변환
	 * @param[in] direction 바라볼 목표 방향
	 */
	void FaceDirection(TUK::Transform* newTransform, const TUK::Vector3D& direction);

	/**
	 * @brief 발사체를 생성해 발사합니다.
	 * @param[in] newTransform 발사 기준이 되는 적 객체의 변환
	 * @param[in] direction 발사 방향
	 */
	void FireProjectile(TUK::Transform* newTransform, const TUK::Vector3D& direction);

	/**
	 * @brief 지정한 위치에 폭발 파티클을 생성합니다.
	 * @param[in] center 폭발이 발생한 중심 위치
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
	 * @brief 플레이어 추적을 멈추고 거리를 유지할 최소 거리.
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
	 * @brief 방향 전환 회전 속도.
	 */
	float turnSpeed{ 360.0f };

	/**
	 * @brief 적의 사망 처리가 시작되었는지 여부.
	 */
	bool isDying{ false };

	/**
	 * @brief 난수 엔진.
	 */
	std::mt19937 randomEngine{ std::random_device{}() };
};
