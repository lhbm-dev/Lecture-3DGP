/**
 * @file
 * @brief 적 전차의 지형 이동, 조준 및 발사 제어 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"

#include "TankControllerBase.hpp"

/**
 * @class EnemyTankController
 * @brief 적 전차의 지형 이동, 조준 및 발사 제어 기능을 제공합니다.
 */
class EnemyTankController : public TankControllerBase
{
public:
	using TankControllerBase::TankControllerBase;

	/**
	 * @brief 해당 컴포넌트의 첫 갱신 직전에 호출됩니다.
	 */
	void OnStart(TUK::SystemContext&) override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate(TUK::SystemContext&) override;

	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 */
	void OnLateUpdate(TUK::SystemContext&) override;

	/**
	 * @brief 적 전차에 적용하는 이동 속도를 반환합니다.
	 * @return 적 전차의 이동 속도
	 */
	[[nodiscard]] TUK::F32 GetMoveSpeed() const noexcept;

	/**
	 * @brief 지정한 값으로 적 전차의 이동 속도를 설정합니다.
	 * @param[in] value 적 전차에 적용할 이동 속도
	 */
	void SetMoveSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 지형 법선에 맞춰 차체 기울기를 정렬하는 반응 속도를 반환합니다.
	 * @return 차체 경사 정렬 속도
	 */
	[[nodiscard]] TUK::F32 GetTiltAlignSpeed() const noexcept;

	/**
	 * @brief 지형 법선에 맞춰 차체 기울기를 정렬하는 반응 속도를 설정합니다.
	 * @param[in] value 새로 설정할 차체 경사 정렬 속도
	 */
	void SetTiltAlignSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 배회 방향을 변경하는 주기를 반환합니다.
	 * @return 배회 방향 변경 주기(초)
	 */
	[[nodiscard]] TUK::F32 GetWanderInterval() const noexcept;

	/**
	 * @brief 배회 방향을 변경하는 주기를 설정합니다.
	 * @param[in] value 새로 설정할 배회 방향 변경 주기(초)
	 */
	void SetWanderInterval(TUK::F32 value) noexcept;

	/**
	 * @brief 표적을 공격할 수 있는 최대 사거리를 반환합니다.
	 * @return 공격 사거리
	 */
	[[nodiscard]] TUK::F32 GetAttackRange() const noexcept;

	/**
	 * @brief 표적을 공격할 수 있는 최대 사거리를 설정합니다.
	 * @param[in] value 새로 설정할 공격 사거리
	 */
	void SetAttackRange(TUK::F32 value) noexcept;

	/**
	 * @brief 적 전차의 발사 사이에 필요한 최소 시간 간격을 반환합니다.
	 * @return 다음 발사까지 기다리는 최소 시간 간격(초)
	 */
	[[nodiscard]] TUK::F32 GetFireInterval() const noexcept;

	/**
	 * @brief 지정한 값으로 적 전차의 연속 발사 간격을 설정합니다.
	 * @param[in] value 다음 발사까지 기다릴 최소 시간 간격(초)
	 */
	void SetFireInterval(TUK::F32 value) noexcept;

	/**
	 * @brief 적 전차가 발사하는 발사체의 비행 속도를 반환합니다.
	 * @return 발사체 비행 속도
	 */
	[[nodiscard]] TUK::F32 GetProjectileSpeed() const noexcept;

	/**
	 * @brief 적 전차가 발사하는 발사체의 비행 속도를 설정합니다.
	 * @param[in] value 새로 설정할 발사체 비행 속도
	 */
	void SetProjectileSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 적 전차가 발사하는 발사체의 최대 수명을 반환합니다.
	 * @return 발사체 최대 수명(초)
	 */
	[[nodiscard]] TUK::F32 GetProjectileLifetime() const noexcept;

	/**
	 * @brief 적 전차가 발사하는 발사체의 최대 수명을 설정합니다.
	 * @param[in] value 새로 설정할 발사체 최대 수명(초)
	 */
	void SetProjectileLifetime(TUK::F32 value) noexcept;

	/**
	 * @brief 적 전차가 발사하는 발사체의 Y축 중력 가속도를 반환합니다.
	 * @return 발사체 중력 가속도
	 */
	[[nodiscard]] TUK::F32 GetProjectileGravity() const noexcept;

	/**
	 * @brief 적 전차가 발사하는 발사체의 Y축 중력 가속도를 설정합니다.
	 * @param[in] value 새로 설정할 발사체 중력 가속도
	 */
	void SetProjectileGravity(TUK::F32 value) noexcept;

	/**
	 * @brief 지정한 메시와 머티리얼을 발사할 투사체에 연결합니다.
	 * @param[in] mesh 투사체 메시
	 * @param[in] material 투사체 머티리얼
	 */
	void SetProjectileAssets(const TUK::MeshAsset* mesh, const TUK::MaterialAsset* material) noexcept;

	/**
	 * @brief 탄막 발사 시 좌우로 퍼지는 확산 각도를 반환합니다.
	 * @return 탄막 확산 각도(도)
	 */
	[[nodiscard]] TUK::F32 GetBarrageAngle() const noexcept;

	/**
	 * @brief 탄막 발사 시 좌우로 퍼지는 확산 각도를 설정합니다.
	 * @param[in] value 새로 설정할 탄막 확산 각도(도)
	 */
	void SetBarrageAngle(TUK::F32 value) noexcept;

	/**
	 * @brief 중립 자세의 차체 로컬 좌표에서 포구 위치를 반환합니다.
	 * @return 차체 로컬 포구 위치
	 */
	[[nodiscard]] const TUK::Vector3D<TUK::F32>& GetMuzzleOffset() const noexcept;

	/**
	 * @brief 중립 자세의 차체 로컬 좌표에서 포구 위치를 설정합니다.
	 * @param[in] value 차체 로컬 포구 위치
	 */
	void SetMuzzleOffset(const TUK::Vector3D<TUK::F32>& value) noexcept;

	/**
	 * @brief 표적 중심에서 조준할 지점까지의 오프셋을 반환합니다.
	 * @return 표적 조준 오프셋 참조
	 */
	[[nodiscard]] const TUK::Vector3D<TUK::F32>& GetAimOffset() const noexcept;

	/**
	 * @brief 표적 중심에서 조준할 지점까지의 오프셋을 설정합니다.
	 * @param[in] value 새로 설정할 표적 조준 오프셋
	 */
	void SetAimOffset(const TUK::Vector3D<TUK::F32>& value) noexcept;

private:
	/**
	 * @brief 기본 이동 속도.
	 */
	static constexpr TUK::F32 DEFAULT_MOVE_SPEED = 8.0f;

	/**
	 * @brief 차체의 초당 수평 조향 각도.
	 */
	static constexpr TUK::F32 HULL_TURN_SPEED = 100.0f;

	/**
	 * @brief 포탑의 초당 수평 조준 각도.
	 */
	static constexpr TUK::F32 TURRET_TURN_SPEED = 90.0f;

	/**
	 * @brief 포신의 초당 상하 조준 각도.
	 */
	static constexpr TUK::F32 GUN_TURN_SPEED = 55.0f;

	/**
	 * @brief 차체보다 낮은 목표를 향해 포신을 내릴 수 있는 각도.
	 */
	static constexpr TUK::F32 MAX_GUN_DEPRESSION = 16.0f;

	/**
	 * @brief 발사에 허용하는 포신 조준 오차 3도의 코사인.
	 */
	static constexpr TUK::F32 MIN_FIRE_ALIGNMENT = 0.99863f;

	/**
	 * @brief 발사에 허용하는 차체 수평 정렬 오차 25도의 코사인.
	 */
	static constexpr TUK::F32 MIN_HULL_FIRE_ALIGNMENT = 0.9063f;

	/**
	 * @brief 최대 사거리보다 안쪽에서 추적을 멈출 거리의 배율.
	 */
	static constexpr TUK::F32 ENGAGEMENT_RANGE_RATIO = 0.80f;

	/**
	 * @brief 기본 차체 경사 정렬 속도.
	 */
	static constexpr TUK::F32 DEFAULT_TILT_ALIGN_SPEED = 10.0f;

	/**
	 * @brief 기본 배회 방향 변경 주기.
	 */
	static constexpr TUK::F32 DEFAULT_WANDER_INTERVAL = 2.0f;

	/**
	 * @brief 기본 공격 사거리.
	 */
	static constexpr TUK::F32 DEFAULT_ATTACK_RANGE = 110.0f;

	/**
	 * @brief 기본 발사 간격.
	 */
	static constexpr TUK::F32 DEFAULT_FIRE_INTERVAL = 1.0f;

	/**
	 * @brief 기본 탄막 확산 각도.
	 */
	static constexpr TUK::F32 DEFAULT_BARRAGE_ANGLE = 8.0f;

	/**
	 * @brief 기본 발사체 속도.
	 */
	static constexpr TUK::F32 DEFAULT_PROJECTILE_SPEED = 120.0f;

	/**
	 * @brief 기본 발사체 수명.
	 */
	static constexpr TUK::F32 DEFAULT_PROJECTILE_LIFETIME = 5.0f;

	/**
	 * @brief 기본 발사체 Y축 중력 가속도.
	 */
	static constexpr TUK::F32 DEFAULT_PROJECTILE_GRAVITY = -9.81f;

	/**
	 * @brief 포탄 지형 명중 시 폭발 빌보드 크기.
	 */
	static constexpr TUK::F32 SHELL_TERRAIN_EXPLOSION_SIZE = 12.5f;

	/**
	 * @brief 포탄 대상 명중 시 폭발 빌보드 크기.
	 */
	static constexpr TUK::F32 SHELL_TARGET_EXPLOSION_SIZE = 18.0f;

	/**
	 * @brief 포탄 지형 명중 시 그을음 데칼 크기.
	 */
	static constexpr TUK::F32 SHELL_TERRAIN_SCORCH_SIZE = 12.0f;

	/**
	 * @brief 포탄 대상·건물 명중 시 메시 표면 그을음 크기.
	 */
	static constexpr TUK::F32 SHELL_IMPACT_SCORCH_SIZE = 4.35f;

	/**
	 * @brief 기본 총구 로컬 오프셋.
	 */
	static inline const TUK::Vector3D<TUK::F32> DEFAULT_MUZZLE_OFFSET{ 0.0f, 2.15f, 5.18f };

	/**
	 * @brief 기본 조준점 오프셋.
	 */
	static inline const TUK::Vector3D<TUK::F32> DEFAULT_AIM_OFFSET{ 0.0f, 1.0f, 0.0f };

	/**
	 * @brief 무작위 배회 방향을 선택하고 남은 배회 시간을 초기화합니다.
	 */
	void ChooseWanderDirection();

	/**
	 * @brief 포구에서 포신 방향을 중심으로 발사체를 생성합니다.
	 * @param[in] position 포구의 월드 좌표
	 * @param[in] direction 포신의 월드 방향
	 */
	void Fire(const TUK::Vector3D<TUK::F32>& position, const TUK::Vector3D<TUK::F32>& direction);

	/**
	 * @brief 적 전차가 이동할 때 적용할 기본 속도.
	 */
	TUK::F32 moveSpeed = DEFAULT_MOVE_SPEED;

	/**
	 * @brief 차체 경사 정렬 반응 속도.
	 */
	TUK::F32 tiltAlignSpeed = DEFAULT_TILT_ALIGN_SPEED;

	/**
	 * @brief 배회 방향 변경 주기(초).
	 */
	TUK::F32 wanderInterval = DEFAULT_WANDER_INTERVAL;

	/**
	 * @brief 표적을 공격할 수 있는 최대 사거리.
	 */
	TUK::F32 attackRange = DEFAULT_ATTACK_RANGE;

	/**
	 * @brief 발사 간격(초).
	 */
	TUK::F32 fireInterval = DEFAULT_FIRE_INTERVAL;

	/**
	 * @brief 탄막 발사 확산 각도(도).
	 */
	TUK::F32 barrageAngle = DEFAULT_BARRAGE_ANGLE;

	/**
	 * @brief 발사체 비행 속도.
	 */
	TUK::F32 projectileSpeed = DEFAULT_PROJECTILE_SPEED;

	/**
	 * @brief 적 전차가 발사한 발사체가 유지될 최대 시간(초).
	 */
	TUK::F32 projectileLifetime = DEFAULT_PROJECTILE_LIFETIME;

	/**
	 * @brief 적 전차가 발사한 발사체에 적용할 Y축 중력 가속도.
	 */
	TUK::F32 projectileGravity = DEFAULT_PROJECTILE_GRAVITY;

	/**
	 * @brief 발사 지점의 로컬 오프셋.
	 */
	TUK::Vector3D<TUK::F32> muzzleOffset = DEFAULT_MUZZLE_OFFSET;

	/**
	 * @brief 표적 중심 기준 조준점 오프셋.
	 */
	TUK::Vector3D<TUK::F32> aimOffset = DEFAULT_AIM_OFFSET;

	/**
	 * @brief 다음 배회 방향 전환까지 남은 시간(초).
	 */
	TUK::F32 wanderTimeRemaining = 0.0f;

	/**
	 * @brief 다음 발사까지 남은 시간(초).
	 */
	TUK::F32 fireTimeRemaining = 0.0f;

	/**
	 * @brief 현재 배회 이동 방향 벡터.
	 */
	TUK::Vector3D<TUK::F32> wanderDirection = TUK::Vector3D<TUK::F32>::GetForward();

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

inline TUK::F32 EnemyTankController::GetProjectileGravity() const noexcept
{
	return projectileGravity;
}

inline void EnemyTankController::SetProjectileGravity(TUK::F32 value) noexcept
{
	projectileGravity = value;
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
