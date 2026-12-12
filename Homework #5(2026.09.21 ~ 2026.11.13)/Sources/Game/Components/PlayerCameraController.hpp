#pragma once

#include "Framework/Objects.hpp"
#include "Framework/Resources.hpp"

/**
 * @class PlayerCameraController
 * @brief 플레이어 시점과 조준 사용자 인터페이스를 입력에 따라 갱신합니다.
 */
class PlayerCameraController final : public TUK::Component
{
public:
	using Component::Component;

	/**
	 * @brief 해당 컴포넌트의 첫 갱신 직전에 호출됩니다.
	 */
	void OnStart() override;

	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 */
	void OnLateUpdate() override;

	/**
	 * @brief 해당 렌더링의 후처리 단계에서 호출됩니다.
	 * @param commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
	 */
	void OnPostRender(TUK::GPUCommandBuffer& commandBuffer) override;

	/**
	 * @brief 대상을 반환합니다.
	 * @return 대상 포인터
	 */
	[[nodiscard]] const TUK::Transform* GetTarget() const noexcept;

	/**
	 * @brief 대상을 지정합니다.
	 * @param[in] value 새로 설정할 대상
	 */
	void SetTarget(const TUK::Transform* value) noexcept;

	/**
	 * @brief 추적 거리를 반환합니다.
	 * @return 추적 거리
	 */
	[[nodiscard]] TUK::F32 GetFollowDistance() const noexcept;

	/**
	 * @brief 추적 거리를 지정합니다.
	 * @param value 새로 설정할 추적 거리
	 */
	void SetFollowDistance(TUK::F32 value) noexcept;

	/**
	 * @brief 추적 높이를 반환합니다.
	 * @return 추적 높이
	 */
	[[nodiscard]] TUK::F32 GetFollowHeight() const noexcept;

	/**
	 * @brief 추적 높이를 지정합니다.
	 * @param value 새로 설정할 추적 높이
	 */
	void SetFollowHeight(TUK::F32 value) noexcept;

	/**
	 * @brief 보간 속도를 반환합니다.
	 * @return 보간 속도
	 */
	[[nodiscard]] TUK::F32 GetSmoothSpeed() const noexcept;

	/**
	 * @brief 보간 속도를 지정합니다.
	 * @param value 새로 설정할 보간 속도
	 */
	void SetSmoothSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief `FirstPerson` 상태에 해당하는지 확인합니다.
	 * @return 카메라의 일인칭 모드 사용 여부
	 */
	[[nodiscard]] bool IsFirstPerson() const noexcept;

	/**
	 * @brief `FirstPerson`를 지정합니다.
	 * @param value 새로 설정할 `FirstPerson`
	 */
	void SetFirstPerson(bool value) noexcept;

	/**
	 * @brief 1인칭 오프셋을 반환합니다.
	 * @return 1인칭 오프셋 참조
	 */
	[[nodiscard]] const TUK::Vector3D<TUK::F32>& GetFirstPersonOffset() const noexcept;

	/**
	 * @brief 1인칭 오프셋을 지정합니다.
	 * @param[in] value 새로 설정할 1인칭 오프셋
	 */
	void SetFirstPersonOffset(const TUK::Vector3D<TUK::F32>& value) noexcept;

private:
	/**
	 * @brief `FOLLOW_DISTANCE`의 기본값.
	 */
	static constexpr TUK::F32 DEFAULT_FOLLOW_DISTANCE = 10.0f;

	/**
	 * @brief `FOLLOW_HEIGHT`의 기본값.
	 */
	static constexpr TUK::F32 DEFAULT_FOLLOW_HEIGHT = 3.0f;

	/**
	 * @brief `SMOOTH_SPEED`의 기본값.
	 */
	static constexpr TUK::F32 DEFAULT_SMOOTH_SPEED = 10.0f;

	/**
	 * @brief `FIRST_PERSON_HEIGHT`의 기본값.
	 */
	static constexpr TUK::F32 DEFAULT_FIRST_PERSON_HEIGHT = 1.5f;

	/**
	 * @brief `FIRST_PERSON_FORWARD`의 기본값.
	 */
	static constexpr TUK::F32 DEFAULT_FIRST_PERSON_FORWARD = 0.5f;

	/**
	 * @brief `CROSSHAIR_SIZE`.
	 */
	static constexpr TUK::F32 CROSSHAIR_SIZE = 32.0f;

	/**
	 * @brief 대상.
	 */
	const TUK::Transform* target = nullptr;

	/**
	 * @brief 추적 거리.
	 */
	TUK::F32 followDistance = DEFAULT_FOLLOW_DISTANCE;

	/**
	 * @brief 추적 높이.
	 */
	TUK::F32 followHeight = DEFAULT_FOLLOW_HEIGHT;

	/**
	 * @brief 보간 속도.
	 */
	TUK::F32 smoothSpeed = DEFAULT_SMOOTH_SPEED;

	/**
	 * @brief 1인칭 오프셋.
	 */
	TUK::Vector3D<TUK::F32> firstPersonOffset{ 0.0f, DEFAULT_FIRST_PERSON_HEIGHT, DEFAULT_FIRST_PERSON_FORWARD };

	/**
	 * @brief `FirstPerson` 여부.
	 */
	bool isFirstPerson = false;

	/**
	 * @brief first 프레임 여부.
	 */
	bool isFirstFrame = true;

	/**
	 * @brief 조준점 텍스처.
	 */
	const TUK::TextureAsset* crosshairTexture = nullptr;

	/**
	 * @brief 조준점 머터리얼.
	 */
	const TUK::MaterialAsset* crosshairMaterial = nullptr;
};

inline const TUK::Transform* PlayerCameraController::GetTarget() const noexcept
{
	return target;
}

inline void PlayerCameraController::SetTarget(const TUK::Transform* value) noexcept
{
	target = value;
	isFirstFrame = true;
}

inline TUK::F32 PlayerCameraController::GetFollowDistance() const noexcept
{
	return followDistance;
}

inline void PlayerCameraController::SetFollowDistance(TUK::F32 value) noexcept
{
	ASSERT_FMT(value > 0.0f, "카메라 추적 거리는 0보다 커야 합니다.");
	followDistance = value;
}

inline TUK::F32 PlayerCameraController::GetFollowHeight() const noexcept
{
	return followHeight;
}

inline void PlayerCameraController::SetFollowHeight(TUK::F32 value) noexcept
{
	followHeight = value;
}

inline TUK::F32 PlayerCameraController::GetSmoothSpeed() const noexcept
{
	return smoothSpeed;
}

inline void PlayerCameraController::SetSmoothSpeed(TUK::F32 value) noexcept
{
	smoothSpeed = value;
}

inline bool PlayerCameraController::IsFirstPerson() const noexcept
{
	return isFirstPerson;
}

inline void PlayerCameraController::SetFirstPerson(bool value) noexcept
{
	isFirstPerson = value;
}

inline const TUK::Vector3D<TUK::F32>& PlayerCameraController::GetFirstPersonOffset() const noexcept
{
	return firstPersonOffset;
}

inline void PlayerCameraController::SetFirstPersonOffset(const TUK::Vector3D<TUK::F32>& value) noexcept
{
	firstPersonOffset = value;
}
