/**
 * @file
 * @brief 적 전차의 지형 이동, 조준과 발사 동작을 제어하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Resources.hpp"

/**
 * @class EnemyTankController
 * @brief 적 전차의 지형 이동, 조준 및 발사 타이밍을 제어합니다.
 */
class EnemyTankController : public TUK::Component
{
public:
	using Component::Component;

	/**
	 * @brief 해당 컴포넌트의 첫 갱신 직전에 호출됩니다.
	 */
	void OnStart() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 */
	void OnLateUpdate() override;

	/**
	 * @brief 적 전차에 적용하는 이동 속도를 반환합니다.
	 * @return 적 전차의 이동 속도
	 */
	[[nodiscard]] TUK::F32 GetMoveSpeed() const noexcept;

	/**
	 * @brief 지정한 값으로 적 전차의 이동 속도를 설정합니다.
	 * @param[in] value 적 전차에게 적용할 이동 속도
	 */
	void SetMoveSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 기울기 정렬 속도를 반환합니다.
	 * @return 기울기 정렬 속도
	 */
	[[nodiscard]] TUK::F32 GetTiltAlignSpeed() const noexcept;

	/**
	 * @brief 기울기 정렬 속도를 지정합니다.
	 * @param[in] value 새로 설정할 기울기 정렬 속도
	 */
	void SetTiltAlignSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 배회 방향을 다시 선택하는 시간 간격을 반환합니다.
	 * @return 배회 방향 전환 간격
	 */
	[[nodiscard]] TUK::F32 GetWanderInterval() const noexcept;

	/**
	 * @brief 배회 방향을 다시 선택하는 시간 간격을 지정합니다.
	 * @param[in] value 새로 설정할 배회 방향 전환 간격
	 */
	void SetWanderInterval(TUK::F32 value) noexcept;

	/**
	 * @brief 감지 범위를 반환합니다.
	 * @return 감지 범위
	 */
	[[nodiscard]] TUK::F32 GetDetectionRange() const noexcept;

	/**
	 * @brief 감지 범위를 지정합니다.
	 * @param[in] value 새로 설정할 감지 범위
	 */
	void SetDetectionRange(TUK::F32 value) noexcept;

	/**
	 * @brief 해제 범위를 반환합니다.
	 * @return 해제 범위
	 */
	[[nodiscard]] TUK::F32 GetReleaseRange() const noexcept;

	/**
	 * @brief 해제 범위를 지정합니다.
	 * @param[in] value 새로 설정할 해제 범위
	 */
	void SetReleaseRange(TUK::F32 value) noexcept;

	/**
	 * @brief 공격 범위를 반환합니다.
	 * @return 공격 범위
	 */
	[[nodiscard]] TUK::F32 GetAttackRange() const noexcept;

	/**
	 * @brief 공격 범위를 지정합니다.
	 * @param[in] value 새로 설정할 공격 범위
	 */
	void SetAttackRange(TUK::F32 value) noexcept;

	/**
	 * @brief 적 전차의 발사 사이에 필요한 최소 시간 간격을 반환합니다.
	 * @return 다음 발사까지 기다리는 최소 시간 간격
	 */
	[[nodiscard]] TUK::F32 GetFireInterval() const noexcept;

	/**
	 * @brief 지정한 값으로 적 전차의 연속 발사 간격을 설정합니다.
	 * @param[in] value 다음 발사까지 기다릴 최소 시간 간격
	 */
	void SetFireInterval(TUK::F32 value) noexcept;

	/**
	 * @brief 발사체 속도를 반환합니다.
	 * @return 발사체 속도
	 */
	[[nodiscard]] TUK::F32 GetProjectileSpeed() const noexcept;

	/**
	 * @brief 발사체 속도를 지정합니다.
	 * @param[in] value 새로 설정할 발사체 속도
	 */
	void SetProjectileSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 발사체 수명을 반환합니다.
	 * @return 발사체 수명
	 */
	[[nodiscard]] TUK::F32 GetProjectileLifetime() const noexcept;

	/**
	 * @brief 발사체 수명을 지정합니다.
	 * @param[in] value 새로 설정할 발사체 수명
	 */
	void SetProjectileLifetime(TUK::F32 value) noexcept;

	/**
	 * @brief 연속 사격 각도를 반환합니다.
	 * @return 연속 사격 각도
	 */
	[[nodiscard]] TUK::F32 GetBarrageAngle() const noexcept;

	/**
	 * @brief 연속 사격 각도를 지정합니다.
	 * @param[in] value 새로 설정할 연속 사격 각도
	 */
	void SetBarrageAngle(TUK::F32 value) noexcept;

	/**
	 * @brief 총구 오프셋을 반환합니다.
	 * @return 총구 오프셋 참조
	 */
	[[nodiscard]] const TUK::Vector3D<TUK::F32>& GetMuzzleOffset() const noexcept;

	/**
	 * @brief 총구 오프셋을 지정합니다.
	 * @param[in] value 새로 설정할 총구 오프셋
	 */
	void SetMuzzleOffset(const TUK::Vector3D<TUK::F32>& value) noexcept;

	/**
	 * @brief 조준 오프셋을 반환합니다.
	 * @return 조준 오프셋 참조
	 */
	[[nodiscard]] const TUK::Vector3D<TUK::F32>& GetAimOffset() const noexcept;

	/**
	 * @brief 조준 오프셋을 지정합니다.
	 * @param[in] value 새로 설정할 조준 오프셋
	 */
	void SetAimOffset(const TUK::Vector3D<TUK::F32>& value) noexcept;

	/**
	 * @brief 대상을 반환합니다.
	 * @return 대상 포인터
	 * @retval nullptr 설정된 추적 대상이 없는 경우
	 */
	[[nodiscard]] TUK::GameObject* GetTarget() const noexcept;

	/**
	 * @brief 대상을 지정합니다.
	 * @param[in,out] value 새로 설정할 추적 대상 게임 객체
	 */
	void SetTarget(TUK::GameObject* value) noexcept;

	/**
	 * @brief 적 전차의 현재 체력을 반환합니다.
	 * @return 적 전차의 현재 체력
	 */
	[[nodiscard]] TUK::I32 GetHealth() const noexcept;

	/**
	 * @brief 지정한 값으로 적 전차의 체력을 설정합니다.
	 * @param[in] value 적 전차에게 설정할 체력
	 */
	void SetHealth(TUK::I32 value) noexcept;

	/**
	 * @brief 적 전차에게 남은 체력이 있는지 확인합니다.
	 * @return 해당 객체의 생존 여부
	 */
	[[nodiscard]] bool IsAlive() const noexcept;

	/**
	 * @brief 지정한 피해량만큼 적 전차의 체력을 줄입니다.
	 * @param[in] amount 현재 체력에서 뺄 피해량
	 * @return 피해 적용 후 남은 체력의 소진 여부
	 */
	bool TakeDamage(TUK::I32 amount = 1) noexcept;

private:
	/**
	 * @brief 새로운 무작위 수평 배회 방향을 선택합니다.
	 */
	void ChooseWanderDirection();

	/**
	 * @brief 대상을 갱신합니다.
	 */
	void UpdateTarget();

	/**
	 * @brief 지정한 방향으로 적 전차 포탄을 생성해 발사합니다.
	 * @param[in] direction 발사체를 쏠 월드 방향 벡터
	 */
	void Fire(const TUK::Vector3D<TUK::F32>& direction);

	/**
	 * @brief 체력의 기본값.
	 */
	static constexpr TUK::I32 DEFAULT_HEALTH = 5;

	/**
	 * @brief 기본 이동 속도.
	 */
	static constexpr TUK::F32 DEFAULT_MOVE_SPEED = 8.0f;

	/**
	 * @brief 지형 법선 정렬 보간 속도 기본값.
	 */
	static constexpr TUK::F32 DEFAULT_TILT_ALIGN_SPEED = 10.0f;

	/**
	 * @brief 기본 배회 방향 전환 간격.
	 */
	static constexpr TUK::F32 DEFAULT_WANDER_INTERVAL = 2.0f;

	/**
	 * @brief 기본 표적 감지 거리.
	 */
	static constexpr TUK::F32 DEFAULT_DETECTION_RANGE = 20.0f;

	/**
	 * @brief 기본 표적 추적 해제 거리.
	 */
	static constexpr TUK::F32 DEFAULT_RELEASE_RANGE = 30.0f;

	/**
	 * @brief 기본 사격 개시 거리.
	 */
	static constexpr TUK::F32 DEFAULT_ATTACK_RANGE = 15.0f;

	/**
	 * @brief 기본 발사 간격.
	 */
	static constexpr TUK::F32 DEFAULT_FIRE_INTERVAL = 1.0f;

	/**
	 * @brief 일제 사격 시 좌우 발사 각도 간격.
	 */
	static constexpr TUK::F32 DEFAULT_BARRAGE_ANGLE = 8.0f;

	/**
	 * @brief 기본 포탄 이동 속도.
	 */
	static constexpr TUK::F32 DEFAULT_PROJECTILE_SPEED = 120.0f;

	/**
	 * @brief 기본 포탄 수명.
	 */
	static constexpr TUK::F32 DEFAULT_PROJECTILE_LIFETIME = 5.0f;

	/**
	 * @brief 기본 포구 로컬 오프셋.
	 */
	static inline const TUK::Vector3D<TUK::F32> DEFAULT_MUZZLE_OFFSET{ 0.0f, 2.15f, 5.18f };

	/**
	 * @brief 기본 표적 조준 오프셋.
	 */
	static inline const TUK::Vector3D<TUK::F32> DEFAULT_AIM_OFFSET{ 0.0f, 1.0f, 0.0f };

	/**
	 * @brief 적 전차의 현재 체력.
	 */
	TUK::I32 health = DEFAULT_HEALTH;

	/**
	 * @brief 적 전차가 이동할 때 적용할 기본 속도.
	 */
	TUK::F32 moveSpeed = DEFAULT_MOVE_SPEED;

	/**
	 * @brief 기울기 정렬 속도.
	 */
	TUK::F32 tiltAlignSpeed = DEFAULT_TILT_ALIGN_SPEED;

	/**
	 * @brief 배회 방향을 다시 선택하는 시간 간격.
	 */
	TUK::F32 wanderInterval = DEFAULT_WANDER_INTERVAL;

	/**
	 * @brief 감지 범위.
	 */
	TUK::F32 detectionRange = DEFAULT_DETECTION_RANGE;

	/**
	 * @brief 해제 범위.
	 */
	TUK::F32 releaseRange = DEFAULT_RELEASE_RANGE;

	/**
	 * @brief 공격 범위.
	 */
	TUK::F32 attackRange = DEFAULT_ATTACK_RANGE;

	/**
	 * @brief 연속 발사 사이의 최소 시간 간격.
	 */
	TUK::F32 fireInterval = DEFAULT_FIRE_INTERVAL;

	/**
	 * @brief 연속 사격 각도.
	 */
	TUK::F32 barrageAngle = DEFAULT_BARRAGE_ANGLE;

	/**
	 * @brief 발사체 속도.
	 */
	TUK::F32 projectileSpeed = DEFAULT_PROJECTILE_SPEED;

	/**
	 * @brief 적 전차가 발사한 발사체가 유지될 최대 시간.
	 */
	TUK::F32 projectileLifetime = DEFAULT_PROJECTILE_LIFETIME;

	/**
	 * @brief 발사 지점의 로컬 오프셋.
	 */
	TUK::Vector3D<TUK::F32> muzzleOffset = DEFAULT_MUZZLE_OFFSET;

	/**
	 * @brief 조준 오프셋.
	 */
	TUK::Vector3D<TUK::F32> aimOffset = DEFAULT_AIM_OFFSET;

	/**
	 * @brief 배회 시간의 남은 값.
	 */
	TUK::F32 wanderTimeRemaining = 0.0f;

	/**
	 * @brief 발사까지 남은 시간.
	 */
	TUK::F32 fireTimeRemaining = 0.0f;

	/**
	 * @brief 배회 방향.
	 */
	TUK::Vector3D<TUK::F32> wanderDirection = TUK::Vector3D<TUK::F32>::GetForward();

	/**
	 * @brief 지형 경사에 맞춰 부드럽게 보간된 상향 법선 벡터.
	 */
	TUK::Vector3D<TUK::F32> smoothedUp = TUK::Vector3D<TUK::F32>::GetUp();

	/**
	 * @brief 대상.
	 */
	TUK::GameObject* target = nullptr;

	/**
	 * @brief 적 전차가 생성한 발사체를 그릴 메시.
	 */
	const TUK::MeshAsset* projectileMesh = nullptr;

	/**
	 * @brief 적 전차가 생성한 발사체에 적용할 머티리얼.
	 */
	const TUK::MaterialAsset* projectileMaterial = nullptr;
};

inline TUK::F32 EnemyTankController::GetMoveSpeed() const noexcept
{
	return moveSpeed;
}

inline void EnemyTankController::SetMoveSpeed(TUK::F32 value) noexcept
{
	moveSpeed = value;
}

inline TUK::F32 EnemyTankController::GetTiltAlignSpeed() const noexcept
{
	return tiltAlignSpeed;
}

inline void EnemyTankController::SetTiltAlignSpeed(TUK::F32 value) noexcept
{
	tiltAlignSpeed = value;
}

inline TUK::F32 EnemyTankController::GetWanderInterval() const noexcept
{
	return wanderInterval;
}

inline void EnemyTankController::SetWanderInterval(TUK::F32 value) noexcept
{
	wanderInterval = value;
}

inline TUK::F32 EnemyTankController::GetDetectionRange() const noexcept
{
	return detectionRange;
}

inline void EnemyTankController::SetDetectionRange(TUK::F32 value) noexcept
{
	detectionRange = value;
}

inline TUK::F32 EnemyTankController::GetReleaseRange() const noexcept
{
	return releaseRange;
}

inline void EnemyTankController::SetReleaseRange(TUK::F32 value) noexcept
{
	releaseRange = value;
}

inline TUK::F32 EnemyTankController::GetAttackRange() const noexcept
{
	return attackRange;
}

inline void EnemyTankController::SetAttackRange(TUK::F32 value) noexcept
{
	attackRange = value;
}

inline TUK::F32 EnemyTankController::GetFireInterval() const noexcept
{
	return fireInterval;
}

inline void EnemyTankController::SetFireInterval(TUK::F32 value) noexcept
{
	fireInterval = value;
}

inline TUK::F32 EnemyTankController::GetProjectileSpeed() const noexcept
{
	return projectileSpeed;
}

inline void EnemyTankController::SetProjectileSpeed(TUK::F32 value) noexcept
{
	projectileSpeed = value;
}

inline TUK::F32 EnemyTankController::GetProjectileLifetime() const noexcept
{
	return projectileLifetime;
}

inline void EnemyTankController::SetProjectileLifetime(TUK::F32 value) noexcept
{
	projectileLifetime = value;
}

inline TUK::F32 EnemyTankController::GetBarrageAngle() const noexcept
{
	return barrageAngle;
}

inline void EnemyTankController::SetBarrageAngle(TUK::F32 value) noexcept
{
	barrageAngle = value;
}

inline const TUK::Vector3D<TUK::F32>& EnemyTankController::GetMuzzleOffset() const noexcept
{
	return muzzleOffset;
}

inline void EnemyTankController::SetMuzzleOffset(const TUK::Vector3D<TUK::F32>& value) noexcept
{
	muzzleOffset = value;
}

inline const TUK::Vector3D<TUK::F32>& EnemyTankController::GetAimOffset() const noexcept
{
	return aimOffset;
}

inline void EnemyTankController::SetAimOffset(const TUK::Vector3D<TUK::F32>& value) noexcept
{
	aimOffset = value;
}

inline void EnemyTankController::SetTarget(TUK::GameObject* value) noexcept
{
	target = value;
}

inline TUK::I32 EnemyTankController::GetHealth() const noexcept
{
	return health;
}

inline void EnemyTankController::SetHealth(TUK::I32 value) noexcept
{
	health = std::max(0, value);
}

inline bool EnemyTankController::IsAlive() const noexcept
{
	return health > 0;
}

inline bool EnemyTankController::TakeDamage(TUK::I32 amount) noexcept
{
	health = std::max(0, health - amount);
	return health <= 0;
}
