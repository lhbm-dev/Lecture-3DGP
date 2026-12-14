/**
 * @file
 * @brief 플레이어 입력에 따라 전차 이동, 조준과 발사를 제어하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Resources.hpp"

/**
 * @class PlayerTankController
 * @brief 입력 상태를 전차 이동, 조준 및 발사 동작으로 변환합니다.
 */
class PlayerTankController : public TUK::Component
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
	 * @brief 플레이어 전차에 적용하는 이동 속도를 반환합니다.
	 * @return 플레이어 전차의 이동 속도
	 */
	[[nodiscard]] TUK::F32 GetMoveSpeed() const noexcept;

	/**
	 * @brief 지정한 값으로 플레이어 전차의 이동 속도를 설정합니다.
	 * @param[in] value 플레이어 전차에게 적용할 이동 속도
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
	 * @brief 회전 속도를 반환합니다.
	 * @return 회전 속도
	 */
	[[nodiscard]] TUK::F32 GetRotationSpeed() const noexcept;

	/**
	 * @brief 회전 속도를 지정합니다.
	 * @param[in] value 새로 설정할 회전 속도
	 */
	void SetRotationSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 마우스 감도를 반환합니다.
	 * @return 마우스 감도
	 */
	[[nodiscard]] TUK::F32 GetMouseSensitivity() const noexcept;

	/**
	 * @brief 마우스 감도를 지정합니다.
	 * @param[in] value 새로 설정할 마우스 감도
	 */
	void SetMouseSensitivity(TUK::F32 value) noexcept;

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
	 * @brief 플레이어 전차의 현재 체력을 반환합니다.
	 * @return 플레이어 전차의 현재 체력
	 */
	[[nodiscard]] TUK::I32 GetHealth() const noexcept;

	/**
	 * @brief 지정한 값으로 플레이어 전차의 체력을 설정합니다.
	 * @param[in] value 플레이어 전차에게 설정할 체력
	 */
	void SetHealth(TUK::I32 value) noexcept;

	/**
	 * @brief 플레이어 전차에게 남은 체력이 있는지 확인합니다.
	 * @return 해당 객체의 생존 여부
	 */
	[[nodiscard]] bool IsAlive() const noexcept;

	/**
	 * @brief 지정한 피해량만큼 플레이어 전차의 체력을 줄입니다.
	 * @param[in] amount 현재 체력에서 뺄 피해량
	 * @return 피해 적용 후 남은 체력의 소진 여부
	 */
	bool TakeDamage(TUK::I32 amount = 1) noexcept;

private:
	/**
	 * @brief 지정한 방향으로 플레이어 전차 포탄을 생성해 발사합니다.
	 * @param[in] direction 발사체를 쏠 월드 방향 벡터
	 */
	void Fire(const TUK::Vector3D<TUK::F32>& direction);

	/**
	 * @brief 체력의 기본값.
	 */
	static constexpr TUK::I32 DEFAULT_HEALTH = 10;

	/**
	 * @brief 기본 이동 속도.
	 */
	static constexpr TUK::F32 DEFAULT_MOVE_SPEED = 12.0f;

	/**
	 * @brief 기본 가속 배율.
	 */
	static constexpr TUK::F32 DEFAULT_BOOST_MULTIPLIER = 2.0f;

	/**
	 * @brief 초당 기본 차체 회전 속도.
	 */
	static constexpr TUK::F32 DEFAULT_ROTATION_SPEED = 90.0f;

	/**
	 * @brief 기본 마우스 시선 감도.
	 */
	static constexpr TUK::F32 DEFAULT_MOUSE_SENSITIVITY = 0.1f;

	/**
	 * @brief 지형 법선 정렬 보간 속도 기본값.
	 */
	static constexpr TUK::F32 DEFAULT_TILT_ALIGN_SPEED = 10.0f;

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
	static inline const TUK::Vector3D<TUK::F32> DEFAULT_MUZZLE_OFFSET{ 0.0f, 2.33f, 6.43f };

	/**
	 * @brief 플레이어 전차의 현재 체력.
	 */
	TUK::I32 health = DEFAULT_HEALTH;

	/**
	 * @brief 플레이어 전차가 이동할 때 적용할 기본 속도.
	 */
	TUK::F32 moveSpeed = DEFAULT_MOVE_SPEED;

	/**
	 * @brief 가속 중 기본 이동 속도에 곱할 배율.
	 */
	TUK::F32 boostMultiplier = DEFAULT_BOOST_MULTIPLIER;

	/**
	 * @brief 회전 속도.
	 */
	TUK::F32 rotationSpeed = DEFAULT_ROTATION_SPEED;

	/**
	 * @brief 마우스 감도.
	 */
	TUK::F32 mouseSensitivity = DEFAULT_MOUSE_SENSITIVITY;

	/**
	 * @brief 기울기 정렬 속도.
	 */
	TUK::F32 tiltAlignSpeed = DEFAULT_TILT_ALIGN_SPEED;

	/**
	 * @brief 지면 경사와 별도로 유지하는 수평 요 회전.
	 */
	TUK::Quaternion<TUK::F32> yawRotation = TUK::Quaternion<TUK::F32>::GetIdentity();

	/**
	 * @brief 지형 경사에 맞춰 부드럽게 보간된 상향 법선 벡터.
	 */
	TUK::Vector3D<TUK::F32> smoothedUp = TUK::Vector3D<TUK::F32>::GetUp();

	/**
	 * @brief 발사체 속도.
	 */
	TUK::F32 projectileSpeed = DEFAULT_PROJECTILE_SPEED;

	/**
	 * @brief 플레이어 전차가 발사한 발사체가 유지될 최대 시간.
	 */
	TUK::F32 projectileLifetime = DEFAULT_PROJECTILE_LIFETIME;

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
};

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

inline const TUK::Vector3D<TUK::F32>& PlayerTankController::GetMuzzleOffset() const noexcept
{
	return muzzleOffset;
}

inline void PlayerTankController::SetMuzzleOffset(const TUK::Vector3D<TUK::F32>& value) noexcept
{
	muzzleOffset = value;
}

inline TUK::I32 PlayerTankController::GetHealth() const noexcept
{
	return health;
}

inline void PlayerTankController::SetHealth(TUK::I32 value) noexcept
{
	health = std::max(0, value);
}

inline bool PlayerTankController::IsAlive() const noexcept
{
	return health > 0;
}

inline bool PlayerTankController::TakeDamage(TUK::I32 amount) noexcept
{
	health = std::max(0, health - amount);
	return health <= 0;
}
