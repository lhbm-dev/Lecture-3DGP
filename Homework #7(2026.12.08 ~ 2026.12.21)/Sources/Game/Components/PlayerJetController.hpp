/**
 * @file
 * @brief 입력 상태를 비행체 회전, 이동과 발사 동작으로 변환하는 제어 인터페이스를 선언합니다.
 */

#pragma once

#include <string_view>

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

#include "JetControllerBase.hpp"

class PlayerCameraController;

/**
 * @class PlayerJetController
 * @brief 입력 상태를 비행체 회전, 이동과 발사 동작으로 변환하는 제어 기능을 제공합니다.
 */
class PlayerJetController final : public JetControllerBase
{
public:
	using JetControllerBase::JetControllerBase;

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
	 * @brief 비트리거 콜라이더와의 충돌이 시작될 때 호출됩니다.
	 * @param[in] collision 충돌 대상 정보
	 */
	void OnCollisionEnter(const TUK::Collision& collision) override;

	/**
	 * @brief 가속 중 플레이어 전투기의 이동 속도에 적용하는 배율을 반환합니다.
	 * @return 가속 중 기본 이동 속도에 곱하는 배율
	 */
	[[nodiscard]] TUK::F32 GetBoostMultiplier() const noexcept;

	/**
	 * @brief 지정한 값으로 가속 중 기본 이동 속도에 적용할 배율을 설정합니다.
	 * @param[in] value 가속 중 기본 이동 속도에 곱할 배율
	 */
	void SetBoostMultiplier(TUK::F32 value) noexcept;

	/**
	 * @brief 지정한 플레이어 카메라로 가속 이동을 전달하도록 설정합니다.
	 * @param[in] value 가속 이동을 전달할 카메라 제어 컴포넌트
	 */
	void SetCameraController(PlayerCameraController* value) noexcept;

	/**
	 * @brief 기체 기울기의 영향을 받지 않는 카메라 기준 변환을 설정합니다.
	 * @param[in] value 기준 비행 회전과 동기화할 카메라 앵커 변환
	 */
	void SetCameraAnchor(TUK::Transform* value) noexcept;

	/**
	 * @brief 한 탄창에 장전되는 최대 탄환 수를 반환합니다.
	 * @return 탄창 최대 탄환 수
	 */
	[[nodiscard]] TUK::I32 GetMagazineCapacity() const noexcept;

	/**
	 * @brief 현재 탄창에 남아 있는 탄환 수를 반환합니다.
	 * @return 남은 탄환 수
	 */
	[[nodiscard]] TUK::I32 GetAmmoRemaining() const noexcept;

	/**
	 * @brief 연사 시 다음 발사까지 기다려야 하는 전체 간격(초)을 반환합니다.
	 * @return 연사 발사 간격(초)
	 */
	[[nodiscard]] TUK::F32 GetFireInterval() const noexcept;

	/**
	 * @brief 탄창을 모두 소진했을 때 필요한 전체 재장전 시간(초)을 반환합니다.
	 * @return 전체 재장전 시간(초)
	 */
	[[nodiscard]] TUK::F32 GetReloadDuration() const noexcept;

	/**
	 * @brief 연사 발사 대기 시간이 바뀔 때 호출되는 이벤트를 반환합니다.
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
	 * @return 포커싱 중인 적 기체, 해제되었으면 널 포인터
	 */
	[[nodiscard]] const TUK::Actor* GetFocusTarget() const noexcept;

private:
	/**
	 * @brief 포커싱을 시작하고 유지할 수 있는 최대 월드 거리.
	 */
	static constexpr TUK::F32 FOCUS_RANGE = 100.0f;

	/**
	 * @brief 한 번의 연발에 발사하는 유도탄 수.
	 */
	static constexpr TUK::USize MISSILE_COUNT = 10;

	/**
	 * @brief 유도탄 사이의 최소 발사 간격(초).
	 */
	static constexpr TUK::F32 MIN_MISSILE_INTERVAL = 0.018f;

	/**
	 * @brief 유도탄 사이의 최대 발사 간격(초).
	 */
	static constexpr TUK::F32 MAX_MISSILE_INTERVAL = 0.062f;

	/**
	 * @brief 기본 가속 배율.
	 */
	static constexpr TUK::F32 DEFAULT_BOOST_MULTIPLIER = 2.0f;

	/**
	 * @brief 한 탄창에 장전되는 탄환 수.
	 */
	static constexpr TUK::I32 MAGAZINE_CAPACITY = 40;

	/**
	 * @brief 연사 시 발사 사이에 필요한 대기 시간(초).
	 */
	static constexpr TUK::F32 FIRE_INTERVAL = 0.1f;

	/**
	 * @brief 탄창을 모두 소진했을 때 필요한 재장전 대기 시간(초).
	 */
	static constexpr TUK::F32 RELOAD_DURATION = 0.75f;

	/**
	 * @brief 마우스 조종으로 허용하는 최대 상하 조준 각도(도).
	 */
	static constexpr TUK::F32 MAX_PITCH_DEGREES = 80.0f;

	/**
	 * @brief 전후 이동 시 기수가 기울어지는 기본 각도(도).
	 */
	static constexpr TUK::F32 MOVE_TILT_PITCH_DEGREES = 15.0f;

	/**
	 * @brief 좌우 이동 시 기체가 옆으로 기울어지는 기본 각도(도).
	 */
	static constexpr TUK::F32 MOVE_TILT_ROLL_DEGREES = 18.0f;

	/**
	 * @brief 가속 이동 시 기울기 각도에 곱하는 배율.
	 */
	static constexpr TUK::F32 BOOST_TILT_MULTIPLIER = 1.35f;

	/**
	 * @brief 이동 기울기가 목표 각도로 수렴하는 보간 속도.
	 */
	static constexpr TUK::F32 TILT_SMOOTH_SPEED = 8.0f;

	/**
	 * @brief 입력 방향에 따라 비행체를 이동시키고 지형 충돌 여부를 검사합니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 * @param[in] axis 좌우·전후 이동 입력 축 값
	 * @param[in] isBoosting 가속 입력 활성화 여부
	 * @param[in] deltaTime 이전 프레임으로부터 경과한 시간(초)
	 * @return 지형 충돌로 추락하지 않고 후속 갱신을 계속 진행할 수 있는지 여부
	 */
	[[nodiscard]] bool UpdateMovement(
		TUK::SystemContext&            context,
		const TUK::Vector2D<TUK::F32>& axis,
		bool                           isBoosting,
		TUK::F32                       deltaTime);

	/**
	 * @brief 이동 입력에 맞춰 기체의 전후·좌우 기울기 각도를 부드럽게 갱신합니다.
	 * @param[in] axis 좌우·전후 이동 입력 축 값
	 * @param[in] isBoosting 가속 입력 활성화 여부
	 * @param[in] deltaTime 이전 프레임으로부터 경과한 시간(초)
	 */
	void UpdateTilt(const TUK::Vector2D<TUK::F32>& axis, bool isBoosting, TUK::F32 deltaTime) noexcept;

	/**
	 * @brief 기준 비행 회전과 이동 기울기를 기체와 카메라 앵커에 반영합니다.
	 */
	void ApplyOrientation() noexcept;

	/**
	 * @brief 선택한 적 기체의 현재 위치를 향해 기준 비행 회전을 보간합니다.
	 * @param[in] deltaTime 회전에 적용할 경과 시간(초)
	 */
	void UpdateFocusRotation(TUK::F32 deltaTime) noexcept;

	/**
	 * @brief 가장 가까운 적 기체를 선택하고 체력 변경 이벤트를 구독합니다.
	 */
	void SelectFocusTarget();

	/**
	 * @brief 표적을 해제하고 남아 있는 체력 이벤트 구독을 정리합니다.
	 */
	void ClearFocusTarget() noexcept;

	/**
	 * @brief 기체 전방으로 일반탄을 발사하고 탄창 상태를 갱신합니다.
	 */
	void Fire();

	/**
	 * @brief 현재 위치에 가장 가까운 활성 적 기체를 찾습니다.
	 * @return 조준할 적 기체, 대상이 없으면 널 포인터
	 */
	[[nodiscard]] TUK::Actor* FindClosestEnemyJet() noexcept;

	/**
	 * @brief 발사 입력과 경과 시간에 따라 유도탄 연발을 진행합니다.
	 * @param[in] pressed 이번 프레임의 유도탄 발사 입력
	 * @param[in] deltaTime 이전 프레임부터 경과한 시간(초)
	 */
	void UpdateMissileBurst(bool pressed, TUK::F32 deltaTime);

	/**
	 * @brief 지정한 포커싱 표적에 리본 유도탄을 발사합니다.
	 * @param[in] target 조준할 적 기체
	 * @param[in] patternIndex 베지어 궤적 인덱스
	 * @return 발사에 성공하면 참
	 */
	[[nodiscard]] bool FireHomingMissile(const TUK::Actor* target, TUK::USize patternIndex);

	/**
	 * @brief 지형이나 건물에 충돌한 소유 액터의 제거를 예약합니다.
	 * @param[in] obstacleType 충돌한 장애물 종류
	 */
	void CrashIntoObstacle(std::string_view obstacleType);

	/**
	 * @brief 가속 중 기본 이동 속도에 곱할 배율.
	 */
	TUK::F32 boostMultiplier = DEFAULT_BOOST_MULTIPLIER;

	/**
	 * @brief 가속 이동을 전달할 플레이어 카메라 제어 컴포넌트.
	 */
	PlayerCameraController* cameraController = nullptr;

	/**
	 * @brief 기체 기울기를 상쇄해 카메라가 참조할 기준 변환.
	 */
	TUK::Transform* cameraAnchor = nullptr;

	/**
	 * @brief 이동 기울기를 제외한 기체의 기준 비행 회전.
	 */
	TUK::Quaternion<TUK::F32> baseRotation{};

	/**
	 * @brief 현재 기수 방향이 추적하는 적 기체.
	 */
	const TUK::Actor* focusTarget = nullptr;

	/**
	 * @brief 현재 연발의 다음 유도탄 패턴 인덱스.
	 */
	TUK::USize nextMissile = MISSILE_COUNT;

	/**
	 * @brief 다음 유도탄까지 남은 대기 시간(초).
	 */
	TUK::F32 missileCountdown = 0.0f;

	/**
	 * @brief 현재 표적의 체력 변경 이벤트 구독 식별자.
	 */
	TUK::I32 focusHealthListenerId = 0;

	/**
	 * @brief 표적의 체력 변경 이벤트에서 조준 해제를 요청했는지 여부.
	 */
	bool focusReleaseRequested = false;

	/**
	 * @brief 마우스 조종으로 누적된 상하 조준 각도(도).
	 */
	TUK::F32 pitchDegrees = 0.0f;

	/**
	 * @brief 마우스 조종으로 누적된 좌우 회전 각도(도).
	 */
	TUK::F32 yawDegrees = 0.0f;

	/**
	 * @brief 전후 이동에 따른 현재 기수 기울기 각도(도).
	 */
	TUK::F32 tiltPitchDegrees = 0.0f;

	/**
	 * @brief 좌우 이동에 따른 현재 동체 뱅크 각도(도).
	 */
	TUK::F32 tiltRollDegrees = 0.0f;

	/**
	 * @brief 현재 탄창에 남아 있는 탄환 수.
	 */
	TUK::I32 ammoRemaining = MAGAZINE_CAPACITY;

	/**
	 * @brief 연사 시 다음 발사까지 남은 대기 시간(초).
	 */
	TUK::F32 fireCooldownRemaining = 0.0f;

	/**
	 * @brief 탄창 소진 후 재장전 완료까지 남은 대기 시간(초).
	 */
	TUK::F32 reloadTimeRemaining = 0.0f;

	/**
	 * @brief 연사 발사 대기 시간 변경을 알리는 이벤트.
	 */
	TUK::Delegate<TUK::F32> onFireCooldownChanged;

	/**
	 * @brief 탄창 재장전 대기 시간 변경을 알리는 이벤트.
	 */
	TUK::Delegate<TUK::F32> onReloadTimeChanged;
};

inline TUK::F32 PlayerJetController::GetBoostMultiplier() const noexcept
{
	return boostMultiplier;
}

inline void PlayerJetController::SetBoostMultiplier(TUK::F32 value) noexcept
{
	boostMultiplier = value;
}

inline void PlayerJetController::SetCameraAnchor(TUK::Transform* value) noexcept
{
	cameraAnchor = value;
}

inline TUK::I32 PlayerJetController::GetMagazineCapacity() const noexcept
{
	return MAGAZINE_CAPACITY;
}

inline TUK::I32 PlayerJetController::GetAmmoRemaining() const noexcept
{
	return ammoRemaining;
}

inline TUK::F32 PlayerJetController::GetFireInterval() const noexcept
{
	return FIRE_INTERVAL;
}

inline TUK::F32 PlayerJetController::GetReloadDuration() const noexcept
{
	return RELOAD_DURATION;
}

inline TUK::Delegate<TUK::F32>& PlayerJetController::OnFireCooldownChanged() noexcept
{
	return onFireCooldownChanged;
}

inline TUK::Delegate<TUK::F32>& PlayerJetController::OnReloadTimeChanged() noexcept
{
	return onReloadTimeChanged;
}
