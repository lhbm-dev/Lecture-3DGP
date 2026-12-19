/**
 * @file
 * @brief 입력 상태를 전차 이동, 조준 및 발사 동작으로 변환하는 제어 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"

#include "TankControllerBase.hpp"

class PlayerCameraController;

/**
 * @class PlayerTankController
 * @brief 입력 상태를 전차 이동, 조준 및 발사 동작으로 변환하는 제어 기능을 제공합니다.
 */
class PlayerTankController : public TankControllerBase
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
	 * @brief 해당 컴포넌트를 제거할 때 호출됩니다.
	 */
	void OnDestroy(TUK::SystemContext&) override;

	/**
	 * @brief 초기화할 때 포신을 1인칭 추적 대상으로 연결할 카메라를 설정합니다.
	 * @param[in] value 플레이어 전차의 카메라 제어 컴포넌트
	 */
	void SetCameraController(PlayerCameraController* value) noexcept;

	/**
	 * @brief 플레이어 전차에 적용하는 이동 속도를 반환합니다.
	 * @return 플레이어 전차의 이동 속도
	 */
	[[nodiscard]] TUK::F32 GetMoveSpeed() const noexcept;

	/**
	 * @brief 지정한 값으로 플레이어 전차의 이동 속도를 설정합니다.
	 * @param[in] value 플레이어 전차에 적용할 이동 속도
	 */
	void SetMoveSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 가속 중 플레이어 전차의 이동 속도에 적용하는 배율을 반환합니다.
	 * @return 가속 중 기본 이동 속도에 곱하는 배율
	 */
	[[nodiscard]] TUK::F32 GetBoostMultiplier() const noexcept;

	/**
	 * @brief 지정한 값으로 가속 중 기본 이동 속도에 적용할 배율을 설정합니다.
	 * @param[in] value 가속 중 기본 이동 속도에 곱할 배율
	 */
	void SetBoostMultiplier(TUK::F32 value) noexcept;

	/**
	 * @brief 플레이어 전차의 초당 차체 회전 속도를 반환합니다.
	 * @return 차체 회전 속도(초당 도)
	 */
	[[nodiscard]] TUK::F32 GetRotationSpeed() const noexcept;

	/**
	 * @brief 플레이어 전차의 초당 차체 회전 속도를 설정합니다.
	 * @param[in] value 새로 설정할 차체 회전 속도(초당 도)
	 */
	void SetRotationSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 포탑과 포신 조준에 적용하는 마우스 감도를 반환합니다.
	 * @return 마우스 조준 감도
	 */
	[[nodiscard]] TUK::F32 GetMouseSensitivity() const noexcept;

	/**
	 * @brief 포탑과 포신 조준에 적용할 마우스 감도를 설정합니다.
	 * @param[in] value 새로 설정할 마우스 조준 감도
	 */
	void SetMouseSensitivity(TUK::F32 value) noexcept;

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
	 * @brief 플레이어 전차가 발사하는 발사체의 비행 속도를 반환합니다.
	 * @return 발사체 비행 속도
	 */
	[[nodiscard]] TUK::F32 GetProjectileSpeed() const noexcept;

	/**
	 * @brief 플레이어 전차가 발사하는 발사체의 비행 속도를 설정합니다.
	 * @param[in] value 새로 설정할 발사체 비행 속도
	 */
	void SetProjectileSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 플레이어 전차가 발사하는 발사체의 최대 수명을 반환합니다.
	 * @return 발사체 최대 수명(초)
	 */
	[[nodiscard]] TUK::F32 GetProjectileLifetime() const noexcept;

	/**
	 * @brief 플레이어 전차가 발사하는 발사체의 최대 수명을 설정합니다.
	 * @param[in] value 새로 설정할 발사체 최대 수명(초)
	 */
	void SetProjectileLifetime(TUK::F32 value) noexcept;

	/**
	 * @brief 플레이어 전차가 발사하는 발사체의 Y축 중력 가속도를 반환합니다.
	 * @return 발사체 중력 가속도
	 */
	[[nodiscard]] TUK::F32 GetProjectileGravity() const noexcept;

	/**
	 * @brief 플레이어 전차가 발사하는 발사체의 Y축 중력 가속도를 설정합니다.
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
	 * @brief 중립 자세 차체 기준의 포구 로컬 오프셋을 반환합니다.
	 * @return 포구 로컬 오프셋 참조
	 */
	[[nodiscard]] const TUK::Vector3D<TUK::F32>& GetMuzzleOffset() const noexcept;

	/**
	 * @brief 중립 자세 차체 기준의 포구 로컬 오프셋을 설정합니다.
	 * @param[in] value 새로 설정할 포구 로컬 오프셋
	 */
	void SetMuzzleOffset(const TUK::Vector3D<TUK::F32>& value) noexcept;

	/**
	 * @brief 한 탄창에 장전되는 최대 포탄 수를 반환합니다.
	 * @return 탄창 최대 포탄 수
	 */
	[[nodiscard]] TUK::I32 GetMagazineCapacity() const noexcept;

	/**
	 * @brief 현재 탄창에 남아 있는 포탄 수를 반환합니다.
	 * @return 남은 포탄 수
	 */
	[[nodiscard]] TUK::I32 GetAmmoRemaining() const noexcept;

	/**
	 * @brief 한 발 발사한 뒤 다음 발사까지 기다려야 하는 전체 간격(초)을 반환합니다.
	 * @return 발사 간격(초)
	 */
	[[nodiscard]] TUK::F32 GetFireInterval() const noexcept;

	/**
	 * @brief 탄창을 모두 소진했을 때 필요한 전체 재장전 시간(초)을 반환합니다.
	 * @return 전체 재장전 시간(초)
	 */
	[[nodiscard]] TUK::F32 GetReloadDuration() const noexcept;

	/**
	 * @brief 한 발 발사 뒤 대기 시간이 바뀔 때 호출되는 이벤트를 반환합니다.
	 * @return 다음 발사까지 남은 초를 전달하는 델리게이트
	 */
	[[nodiscard]] TUK::Delegate<TUK::F32>& OnFireCooldownChanged() noexcept;

	/**
	 * @brief 탄창 재장전 대기 시간이 바뀔 때 호출되는 이벤트를 반환합니다.
	 * @return 재장전 완료까지 남은 초를 전달하는 델리게이트
	 */
	[[nodiscard]] TUK::Delegate<TUK::F32>& OnReloadTimeChanged() noexcept;

	/**
	 * @brief 현재 유효한 포커싱 표적을 반환합니다.
	 * @return 포커싱 중인 적 전차, 해제되었으면 널 포인터
	 */
	[[nodiscard]] const TUK::Actor* GetFocusTarget() const noexcept;

private:
	/**
	 * @brief 포커싱을 시작하고 유지할 수 있는 최대 월드 거리.
	 */
	static constexpr TUK::F32 FOCUS_RANGE = 190.0f;

	/**
	 * @brief 포커싱 중 포탑의 초당 최대 수평 회전 각도(도).
	 */
	static constexpr TUK::F32 FOCUS_TURRET_TURN_SPEED = 180.0f;

	/**
	 * @brief 포커싱 중 포신의 초당 최대 상하 회전 각도(도).
	 */
	static constexpr TUK::F32 FOCUS_GUN_TURN_SPEED = 90.0f;

	/**
	 * @brief 포커싱 중 포신을 아래로 내릴 수 있는 최대 각도(도).
	 */
	static constexpr TUK::F32 FOCUS_MAX_GUN_DEPRESSION = 8.0f;

	/**
	 * @brief 기본 이동 속도.
	 */
	static constexpr TUK::F32 DEFAULT_MOVE_SPEED = 12.0f;

	/**
	 * @brief 기본 가속 배율.
	 */
	static constexpr TUK::F32 DEFAULT_BOOST_MULTIPLIER = 2.0f;

	/**
	 * @brief 기본 회전 속도.
	 */
	static constexpr TUK::F32 DEFAULT_ROTATION_SPEED = 90.0f;

	/**
	 * @brief 기본 마우스 조준 감도.
	 */
	static constexpr TUK::F32 DEFAULT_MOUSE_SENSITIVITY = 0.1f;

	/**
	 * @brief 포신 메시가 화면을 가리지 않도록 포구 앞에 둘 카메라 거리.
	 */
	static constexpr TUK::F32 FIRST_PERSON_MUZZLE_CLEARANCE = 0.15f;

	/**
	 * @brief 기본 차체 경사 정렬 속도.
	 */
	static constexpr TUK::F32 DEFAULT_TILT_ALIGN_SPEED = 10.0f;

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
	 * @brief 포탄 명중 시 대상에게 입히는 피해량.
	 */
	static constexpr TUK::I32 SHELL_DAMAGE = 6;

	/**
	 * @brief 한 탄창에 장전되는 포탄 수.
	 */
	static constexpr TUK::I32 MAGAZINE_CAPACITY = 5;

	/**
	 * @brief 한 발 발사 후 다음 발사까지 필요한 대기 시간(초).
	 */
	static constexpr TUK::F32 FIRE_INTERVAL = 1.0f;

	/**
	 * @brief 탄창을 모두 소진했을 때 5발을 충전하는 데 필요한 재장전 시간(초).
	 */
	static constexpr TUK::F32 RELOAD_DURATION = 2.5f;

	/**
	 * @brief 기본 총구 로컬 오프셋.
	 */
	static inline const TUK::Vector3D<TUK::F32> DEFAULT_MUZZLE_OFFSET{ 0.0f, 2.33f, 6.43f };

	/**
	 * @brief 장전이 끝났으면 포신 방향으로 발사체를 생성하고 장전을 시작합니다.
	 */
	void Fire();

	/**
	 * @brief 가장 가까운 적 전차를 선택하고 체력 변경 이벤트를 구독합니다.
	 */
	void SelectFocusTarget();

	/**
	 * @brief 표적을 해제하고 남아 있는 체력 이벤트 구독을 정리합니다.
	 */
	void ClearFocusTarget() noexcept;

	/**
	 * @brief 현재 위치에 가장 가까운 활성 적 전차를 찾습니다.
	 * @return 조준할 적 전차, 대상이 없으면 널 포인터
	 */
	[[nodiscard]] TUK::Actor* FindClosestEnemyTank() noexcept;

	/**
	 * @brief 포커싱 표적과의 거리와 탄도 특성을 반영해 포탑과 포신을 회전시킵니다.
	 * @param[in] deltaTime 회전에 적용할 경과 시간(초)
	 */
	void UpdateFocusAim(TUK::F32 deltaTime) noexcept;

	/**
	 * @brief 플레이어 전차가 이동할 때 적용할 기본 속도.
	 */
	TUK::F32 moveSpeed = DEFAULT_MOVE_SPEED;

	/**
	 * @brief 가속 중 기본 이동 속도에 곱할 배율.
	 */
	TUK::F32 boostMultiplier = DEFAULT_BOOST_MULTIPLIER;

	/**
	 * @brief 초당 차체 회전 속도.
	 */
	TUK::F32 rotationSpeed = DEFAULT_ROTATION_SPEED;

	/**
	 * @brief 포탑과 포신 조준에 적용할 마우스 감도.
	 */
	TUK::F32 mouseSensitivity = DEFAULT_MOUSE_SENSITIVITY;

	/**
	 * @brief 차체 경사 정렬 반응 속도.
	 */
	TUK::F32 tiltAlignSpeed = DEFAULT_TILT_ALIGN_SPEED;

	/**
	 * @brief 차체의 현재 수평(요) 회전.
	 */
	TUK::Quaternion<TUK::F32> yawRotation = TUK::Quaternion<TUK::F32>::GetIdentity();

	/**
	 * @brief 1인칭 포신 추적을 연결할 카메라 제어 컴포넌트.
	 */
	PlayerCameraController* cameraController = nullptr;

	/**
	 * @brief 발사체 비행 속도.
	 */
	TUK::F32 projectileSpeed = DEFAULT_PROJECTILE_SPEED;

	/**
	 * @brief 플레이어 전차가 발사한 발사체가 유지될 최대 시간(초).
	 */
	TUK::F32 projectileLifetime = DEFAULT_PROJECTILE_LIFETIME;

	/**
	 * @brief 플레이어 전차가 발사한 발사체에 적용할 Y축 중력 가속도.
	 */
	TUK::F32 projectileGravity = DEFAULT_PROJECTILE_GRAVITY;

	/**
	 * @brief 현재 탄창에 남아 있는 포탄 수.
	 */
	TUK::I32 ammoRemaining = MAGAZINE_CAPACITY;

	/**
	 * @brief 한 발 발사 후 다음 발사까지 남은 대기 시간(초).
	 */
	TUK::F32 fireCooldownRemaining = 0.0f;

	/**
	 * @brief 탄창 소진 후 재장전 완료까지 남은 시간(초).
	 */
	TUK::F32 reloadTimeRemaining = 0.0f;

	/**
	 * @brief 발사 간격 대기 시간 변경을 알리는 이벤트.
	 */
	TUK::Delegate<TUK::F32> onFireCooldownChanged;

	/**
	 * @brief 탄창 재장전 대기 시간의 변경을 알리는 이벤트.
	 */
	TUK::Delegate<TUK::F32> onReloadTimeChanged;

	/**
	 * @brief 발사 지점의 로컬 오프셋.
	 */
	TUK::Vector3D<TUK::F32> muzzleOffset = DEFAULT_MUZZLE_OFFSET;

	/**
	 * @brief 플레이어 전차가 생성한 발사체를 그릴 메시.
	 */
	const TUK::MeshAsset* projectileMesh = nullptr;

	/**
	 * @brief 플레이어 전차가 생성한 발사체에 적용할 머티리얼.
	 */
	const TUK::MaterialAsset* projectileMaterial = nullptr;

	/**
	 * @brief 현재 포탑과 포신이 추적하는 적 전차.
	 */
	const TUK::Actor* focusTarget = nullptr;

	/**
	 * @brief 현재 표적의 체력 변경 이벤트 구독 식별자.
	 */
	TUK::I32 focusHealthListenerId = 0;

	/**
	 * @brief 표적의 체력 변경 이벤트에서 조준 해제를 요청했는지 여부.
	 */
	bool focusReleaseRequested = false;
};

inline void PlayerTankController::SetCameraController(PlayerCameraController* value) noexcept
{
	cameraController = value;
}

inline TUK::F32 PlayerTankController::GetMoveSpeed() const noexcept
{
	return moveSpeed;
}

inline void PlayerTankController::SetMoveSpeed(TUK::F32 value) noexcept
{
	moveSpeed = value;
}

inline TUK::F32 PlayerTankController::GetBoostMultiplier() const noexcept
{
	return boostMultiplier;
}

inline void PlayerTankController::SetBoostMultiplier(TUK::F32 value) noexcept
{
	boostMultiplier = value;
}

inline TUK::F32 PlayerTankController::GetRotationSpeed() const noexcept
{
	return rotationSpeed;
}

inline void PlayerTankController::SetRotationSpeed(TUK::F32 value) noexcept
{
	rotationSpeed = value;
}

inline TUK::F32 PlayerTankController::GetMouseSensitivity() const noexcept
{
	return mouseSensitivity;
}

inline void PlayerTankController::SetMouseSensitivity(TUK::F32 value) noexcept
{
	mouseSensitivity = value;
}

inline TUK::F32 PlayerTankController::GetTiltAlignSpeed() const noexcept
{
	return tiltAlignSpeed;
}

inline void PlayerTankController::SetTiltAlignSpeed(TUK::F32 value) noexcept
{
	tiltAlignSpeed = value;
}

inline TUK::F32 PlayerTankController::GetProjectileSpeed() const noexcept
{
	return projectileSpeed;
}

inline void PlayerTankController::SetProjectileSpeed(TUK::F32 value) noexcept
{
	projectileSpeed = value;
}

inline TUK::F32 PlayerTankController::GetProjectileLifetime() const noexcept
{
	return projectileLifetime;
}

inline void PlayerTankController::SetProjectileLifetime(TUK::F32 value) noexcept
{
	projectileLifetime = value;
}

inline TUK::F32 PlayerTankController::GetProjectileGravity() const noexcept
{
	return projectileGravity;
}

inline void PlayerTankController::SetProjectileGravity(TUK::F32 value) noexcept
{
	projectileGravity = value;
}

inline const TUK::Vector3D<TUK::F32>& PlayerTankController::GetMuzzleOffset() const noexcept
{
	return muzzleOffset;
}

inline void PlayerTankController::SetMuzzleOffset(const TUK::Vector3D<TUK::F32>& value) noexcept
{
	muzzleOffset = value;
}

inline TUK::I32 PlayerTankController::GetMagazineCapacity() const noexcept
{
	return MAGAZINE_CAPACITY;
}

inline TUK::I32 PlayerTankController::GetAmmoRemaining() const noexcept
{
	return ammoRemaining;
}

inline TUK::F32 PlayerTankController::GetFireInterval() const noexcept
{
	return FIRE_INTERVAL;
}

inline TUK::F32 PlayerTankController::GetReloadDuration() const noexcept
{
	return RELOAD_DURATION;
}

inline TUK::Delegate<TUK::F32>& PlayerTankController::OnFireCooldownChanged() noexcept
{
	return onFireCooldownChanged;
}

inline TUK::Delegate<TUK::F32>& PlayerTankController::OnReloadTimeChanged() noexcept
{
	return onReloadTimeChanged;
}
