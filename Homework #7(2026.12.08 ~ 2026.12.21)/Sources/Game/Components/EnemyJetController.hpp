/**
 * @file
 * @brief 적 비행체의 이동, 공격 대상 선택과 발사 제어 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"

#include "JetControllerBase.hpp"

/**
 * @class EnemyJetController
 * @brief 적 비행체의 이동, 공격 대상 선택과 발사 제어 기능을 제공합니다.
 */
class EnemyJetController final : public JetControllerBase
{
public:
	/**
	 * @struct CrashContact
	 * @brief 추락 중 기체가 부딪힌 표면의 정보를 정의합니다.
	 */
	struct CrashContact
	{
		/**
		 * @brief 접촉한 표면을 소유한 액터.
		 */
		TUK::Actor* target = nullptr;

		/**
		 * @brief 접촉점의 월드 위치.
		 */
		TUK::Vector3D<TUK::F32> point{};

		/**
		 * @brief 접촉한 표면의 바깥쪽 월드 단위 법선.
		 */
		TUK::Vector3D<TUK::F32> normal{};
	};

	explicit EnemyJetController(TUK::Actor* owner) noexcept;

	/**
	 * @brief 추락을 시작하는 체력 상한을 최대 체력의 30%로 계산합니다.
	 * @param[in] maxHealth 적 헬기의 최대 체력
	 * @return 추락을 시작하는 최대 현재 체력
	 */
	[[nodiscard]] static TUK::I32 GetCrashHealthThreshold(TUK::I32 maxHealth) noexcept;

	/**
	 * @brief 파괴 직전에 기록한 추락 접촉 정보를 반환합니다.
	 * @return 추락 접촉 정보, 확인된 접촉점이 없으면 널 값
	 */
	[[nodiscard]] const CrashContact* GetCrashContact() const noexcept;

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
	 * @brief 기본 이동 속도.
	 */
	static constexpr TUK::F32 DEFAULT_MOVE_SPEED = 14.0f;

	/**
	 * @brief 교전 거리에서 좌우 측면 기동에 사용하는 속도.
	 */
	static constexpr TUK::F32 STRAFE_SPEED = 9.0f;

	/**
	 * @brief 수직 상승·하강에 사용하는 최대 속도.
	 */
	static constexpr TUK::F32 VERTICAL_SPEED = 8.0f;

	/**
	 * @brief 기본 수평 회전 속도(초당 도).
	 */
	static constexpr TUK::F32 DEFAULT_ROTATION_SPEED = 75.0f;

	/**
	 * @brief 기본 방향 전환 주기(초).
	 */
	static constexpr TUK::F32 DEFAULT_DIRECTION_CHANGE_INTERVAL = 4.0f;

	/**
	 * @brief 기본 최소 비행 고도.
	 */
	static constexpr TUK::F32 DEFAULT_MIN_ALTITUDE = 25.0f;

	/**
	 * @brief 지표면 위에서 유지할 최대 순항 고도.
	 */
	static constexpr TUK::F32 DEFAULT_MAX_ALTITUDE = 45.0f;

	/**
	 * @brief 기본 공격 사거리.
	 */
	static constexpr TUK::F32 DEFAULT_ATTACK_RANGE = 135.0f;

	/**
	 * @brief 교전 시 표적과 유지하려는 이상적 수평 거리.
	 */
	static constexpr TUK::F32 PREFERRED_COMBAT_DISTANCE = 85.0f;

	/**
	 * @brief 표적에게 더 이상 다가가지 않고 후진으로 거리를 벌릴 최소 수평 거리.
	 */
	static constexpr TUK::F32 MIN_COMBAT_DISTANCE = 52.0f;

	/**
	 * @brief 기본 발사 간격(초).
	 */
	static constexpr TUK::F32 DEFAULT_FIRE_INTERVAL = 0.45f;

	/**
	 * @brief 기본 탄막 확산 각도(도).
	 */
	static constexpr TUK::F32 DEFAULT_BARRAGE_ANGLE = 8.0f;

	/**
	 * @brief 발사에 허용하는 수평 정면 정렬 오차 10도의 코사인.
	 */
	static constexpr TUK::F32 MIN_FIRE_HORIZONTAL_ALIGNMENT = 0.9848f;

	/**
	 * @brief 발사에 허용하는 기체 실제 전방과 표적 방향의 3D 정렬 오차 15도의 코사인.
	 */
	static constexpr TUK::F32 MIN_FIRE_3D_ALIGNMENT = 0.9659f;

	/**
	 * @brief 기관포 사격이 가능한 최대 상하 고저각 15도의 사인.
	 */
	static constexpr TUK::F32 MAX_FIRE_PITCH_SIN = 0.2588f;

	/**
	 * @brief 표적 바로 아래·위에서 수직 사격을 막기 위한 최소 수평 사격 거리.
	 */
	static constexpr TUK::F32 MIN_FIRE_HORIZONTAL_DISTANCE = 18.0f;

	/**
	 * @brief 전후 이동 시 기수가 기울어지는 최대 각도(도).
	 */
	static constexpr TUK::F32 MAX_TILT_PITCH_DEGREES = 14.0f;

	/**
	 * @brief 측면 이동 및 선회 시 기체가 옆으로 기울어지는 최대 각도(도).
	 */
	static constexpr TUK::F32 MAX_TILT_ROLL_DEGREES = 20.0f;

	/**
	 * @brief 비행 속도가 목표 속도로 수렴하는 보간 속도.
	 */
	static constexpr TUK::F32 VELOCITY_SMOOTH_SPEED = 3.0f;

	/**
	 * @brief 이동 기울기가 목표 각도로 수렴하는 보간 속도.
	 */
	static constexpr TUK::F32 TILT_SMOOTH_SPEED = 5.0f;

	/**
	 * @brief 기본 총구 로컬 오프셋.
	 */
	static inline const TUK::Vector3D<TUK::F32> DEFAULT_MUZZLE_OFFSET{ 0.0f, 0.0f, 5.2f };

	/**
	 * @brief 현재 월드의 유효한 지형을 조회합니다.
	 * @return 접근할 수 있는 지형 컴포넌트
	 * @retval nullptr 현재 월드에 유효한 지형이 없는 경우
	 */
	[[nodiscard]] const TUK::Terrain* GetTerrain() const noexcept;

	/**
	 * @brief 현재 체력이 추락 기준에 도달했는지 확인합니다.
	 * @return 추락을 시작할 체력인지 여부
	 */
	[[nodiscard]] bool ShouldStartCrash() const noexcept;

	/**
	 * @brief 제어를 잃은 기체를 낙하시키고 지형이나 건물에 닿으면 파괴합니다.
	 * @param[in,out] context 충돌 검사에 사용할 시스템 컨텍스트
	 * @param[in] deltaTime 프레임 경과 시간(초)
	 */
	void UpdateCrash(TUK::SystemContext& context, TUK::F32 deltaTime);

	/**
	 * @brief 순찰 시 사용할 새 수평 비행 각도와 목표 고도를 선택합니다.
	 */
	void SelectRandomDirection();

	/**
	 * @brief 지정한 총구 위치에서 조준 방향을 중심으로 발사체 세 개를 발사합니다.
	 * @param[in] position 총구의 월드 위치
	 * @param[in] direction 발사 방향
	 */
	void Fire(const TUK::Vector3D<TUK::F32>& position, const TUK::Vector3D<TUK::F32>& direction);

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
	 * @brief 현재 기수가 바라보는 수평 회전 각도(도).
	 */
	TUK::F32 yawDegrees = 0.0f;

	/**
	 * @brief 순찰 중 기수가 선회해 향할 목표 수평 각도(도).
	 */
	TUK::F32 targetYawDegrees = 0.0f;

	/**
	 * @brief 순찰 중 지표면 위에서 유지할 목표 고도.
	 */
	TUK::F32 targetAltitude = DEFAULT_MIN_ALTITUDE + 10.0f;

	/**
	 * @brief 교전 시 좌우 측면 기동 방향(+1 오른쪽, -1 왼쪽).
	 */
	TUK::F32 strafeDirection = 1.0f;

	/**
	 * @brief 교전 중 측면 기동 방향을 전환할 때까지 남은 시간(초).
	 */
	TUK::F32 strafeSwitchTimeRemaining = 0.0f;

	/**
	 * @brief 전후 이동에 따른 현재 기수 기울기 각도(도).
	 */
	TUK::F32 tiltPitchDegrees = 0.0f;

	/**
	 * @brief 측면 이동 및 선회에 따른 현재 동체 뱅크 각도(도).
	 */
	TUK::F32 tiltRollDegrees = 0.0f;

	/**
	 * @brief 관성이 반영된 현재 월드 비행 속도.
	 */
	TUK::Vector3D<TUK::F32> currentVelocity{};

	/**
	 * @brief 기체가 제어를 잃고 추락 중인지 여부.
	 */
	bool isCrashing = false;

	/**
	 * @brief 제어를 잃은 뒤 경과한 시간(초).
	 */
	TUK::F32 crashElapsed = 0.0f;

	/**
	 * @brief 사망 이벤트의 그을음 투영에 사용할 추락 접촉 정보.
	 */
	CrashContact crashContact{};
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
