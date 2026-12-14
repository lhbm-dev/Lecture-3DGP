/**
 * @file
 * @brief 적 비행체의 이동, 공격 대상 선택과 발사 제어 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"

#include "JetControllerBase.hpp"

/**
 * @class EnemyJetController
 * @brief 적 비행체의 이동, 공격 대상 선택과 발사 제어 기능을 제공합니다.
 */
class EnemyJetController final : public JetControllerBase
{
public:
	/**
	 * @brief 지정한 엔티티에 연결된 적 전투기 제어 컴포넌트를 생성합니다.
	 * @param[in] owner 해당 컴포넌트를 소유할 엔티티
	 */
	explicit EnemyJetController(TUK::Entity* owner) noexcept;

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
	 * @brief 무작위 비행 방향을 전환하는 주기를 반환합니다.
	 * @return 비행 방향 전환 주기(초)
	 */
	[[nodiscard]] TUK::F32 GetDirectionChangeInterval() const noexcept;

	/**
	 * @brief 무작위 비행 방향을 전환하는 주기를 설정합니다.
	 * @param[in] value 새로 설정할 비행 방향 전환 주기(초)
	 */
	void SetDirectionChangeInterval(TUK::F32 value) noexcept;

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
	 * @brief 적 전투기의 발사 사이에 필요한 최소 시간 간격을 반환합니다.
	 * @return 다음 발사까지 기다리는 최소 시간 간격(초)
	 */
	[[nodiscard]] TUK::F32 GetFireInterval() const noexcept;

	/**
	 * @brief 지정한 값으로 적 전투기의 연속 발사 간격을 설정합니다.
	 * @param[in] value 다음 발사까지 기다릴 최소 시간 간격(초)
	 */
	void SetFireInterval(TUK::F32 value) noexcept;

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
	 * @brief 지표면 위에서 유지할 최소 비행 고도를 반환합니다.
	 * @return 최소 비행 고도
	 */
	[[nodiscard]] TUK::F32 GetMinAltitude() const noexcept;

	/**
	 * @brief 지표면 위에서 유지할 최소 비행 고도를 설정합니다.
	 * @param[in] value 새로 설정할 최소 비행 고도
	 */
	void SetMinAltitude(TUK::F32 value) noexcept;

private:
	/**
	 * @brief 현재 월드의 유효한 지형을 조회합니다.
	 * @return 접근할 수 있는 지형 컴포넌트
	 * @retval nullptr 현재 월드에 유효한 지형이 없는 경우
	 */
	[[nodiscard]] const TUK::Terrain* GetTerrain() const noexcept;

	/**
	 * @brief 무작위 비행 방향을 선택해 목표 회전을 갱신합니다.
	 */
	void SelectRandomDirection();

	/**
	 * @brief 지정한 총구 위치에서 조준 방향을 중심으로 발사체 세 개를 발사합니다.
	 * @param[in] position 총구의 월드 위치
	 * @param[in] direction 발사 방향
	 */
	void Fire(const TUK::Vector3D<TUK::F32>& position, const TUK::Vector3D<TUK::F32>& direction);

	/**
	 * @brief 기본 이동 속도.
	 */
	static constexpr TUK::F32 DEFAULT_MOVE_SPEED = 14.0f;

	/**
	 * @brief 기본 회전 속도.
	 */
	static constexpr TUK::F32 DEFAULT_ROTATION_SPEED = 90.0f;

	/**
	 * @brief 기본 방향 전환 주기(초).
	 */
	static constexpr TUK::F32 DEFAULT_DIRECTION_CHANGE_INTERVAL = 3.0f;

	/**
	 * @brief 기본 최소 비행 고도.
	 */
	static constexpr TUK::F32 DEFAULT_MIN_ALTITUDE = 25.0f;

	/**
	 * @brief 기본 공격 사거리.
	 */
	static constexpr TUK::F32 DEFAULT_ATTACK_RANGE = 35.0f;

	/**
	 * @brief 기본 발사 간격(초).
	 */
	static constexpr TUK::F32 DEFAULT_FIRE_INTERVAL = 1.0f;

	/**
	 * @brief 기본 탄막 확산 각도(도).
	 */
	static constexpr TUK::F32 DEFAULT_BARRAGE_ANGLE = 8.0f;

	/**
	 * @brief 기본 총구 로컬 오프셋.
	 */
	static inline const TUK::Vector3D<TUK::F32> DEFAULT_MUZZLE_OFFSET{ 0.0f, 0.0f, 5.2f };

	/**
	 * @brief 비행 방향 전환 주기(초).
	 */
	TUK::F32 directionChangeInterval = DEFAULT_DIRECTION_CHANGE_INTERVAL;

	/**
	 * @brief 지표면 위에서 유지할 최소 비행 고도.
	 */
	TUK::F32 minAltitude = DEFAULT_MIN_ALTITUDE;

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
	 * @brief 다음 비행 방향 전환까지 남은 시간(초).
	 */
	TUK::F32 directionChangeTimeRemaining = 0.0f;

	/**
	 * @brief 다음 발사까지 남은 시간(초).
	 */
	TUK::F32 fireTimeRemaining = 0.0f;

	/**
	 * @brief 기체가 보간해 향할 목표 회전.
	 */
	TUK::Quaternion<TUK::F32> targetRotation{};
};

inline TUK::F32 EnemyJetController::GetDirectionChangeInterval() const noexcept
{
	return directionChangeInterval;
}

inline void EnemyJetController::SetDirectionChangeInterval(TUK::F32 value) noexcept
{
	directionChangeInterval = value;
}

inline TUK::F32 EnemyJetController::GetAttackRange() const noexcept
{
	return attackRange;
}

inline void EnemyJetController::SetAttackRange(TUK::F32 value) noexcept
{
	attackRange = value;
}

inline TUK::F32 EnemyJetController::GetFireInterval() const noexcept
{
	return fireInterval;
}

inline void EnemyJetController::SetFireInterval(TUK::F32 value) noexcept
{
	fireInterval = value;
}

inline TUK::F32 EnemyJetController::GetBarrageAngle() const noexcept
{
	return barrageAngle;
}

inline void EnemyJetController::SetBarrageAngle(TUK::F32 value) noexcept
{
	barrageAngle = value;
}

inline TUK::F32 EnemyJetController::GetMinAltitude() const noexcept
{
	return minAltitude;
}

inline void EnemyJetController::SetMinAltitude(TUK::F32 value) noexcept
{
	minAltitude = std::max(0.0f, value);
}
