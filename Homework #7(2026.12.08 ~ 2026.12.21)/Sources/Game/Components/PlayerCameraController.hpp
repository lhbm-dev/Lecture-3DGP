/**
 * @file
 * @brief 플레이어 시점 추적과 조준 사용자 인터페이스 표시 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

namespace TUK
{
	class Camera;
	class GPUCommandBuffer;
}

/**
 * @class PlayerCameraController
 * @brief 플레이어 시점 추적과 조준 사용자 인터페이스 표시 기능을 제공합니다.
 */
class PlayerCameraController final : public TUK::ComponentBase
{
public:
	using ComponentBase::ComponentBase;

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
	 * @brief 해당 렌더링의 후처리 단계에서 호출됩니다.
	 */
	void OnPostRender(TUK::SystemContext&) override;

	/**
	 * @brief 추적 대상이 이번 프레임에 가속으로 이동했음을 기록합니다.
	 */
	void NotifyBoostMovement() noexcept;

	/**
	 * @brief 플레이어 카메라가 추적하는 대상의 변환을 반환합니다.
	 * @return 카메라가 추적할 대상의 변환
	 * @retval nullptr 추적 대상이 설정되지 않은 경우
	 */
	[[nodiscard]] const TUK::Transform* GetTarget() const noexcept;

	/**
	 * @brief 지정한 변환을 플레이어 카메라의 추적 기준으로 설정합니다.
	 * @param[in] value 플레이어 카메라의 위치와 방향을 결정할 추적 대상의 변환
	 */
	void SetTarget(const TUK::Transform* value) noexcept;

	/**
	 * @brief 1인칭 시점에서 표시할 조준선 텍스처를 지정합니다.
	 * @param[in] value 조준선에 사용할 텍스처, 널 값이면 조준선 숨김
	 */
	void SetCrosshairTexture(const TUK::TextureAsset* value) noexcept;

	/**
	 * @brief 1인칭에서 사용할 별도의 추적 기준과 로컬 카메라 위치를 지정합니다.
	 * @param[in] value 1인칭 추적 대상의 변환, 널 값이면 기본 추적 대상 사용
	 * @param[in] localOffset 1인칭 추적 대상의 로컬 카메라 위치
	 */
	void SetFirstPersonTarget(const TUK::Transform* value, const TUK::Vector3D<TUK::F32>& localOffset) noexcept;

	/**
	 * @brief 3인칭 카메라가 추적 대상 뒤로 유지하는 거리를 반환합니다.
	 * @return 3인칭 카메라를 추적 대상 뒤에 둘 거리
	 */
	[[nodiscard]] TUK::F32 GetFollowDistance() const noexcept;

	/**
	 * @brief 지정한 값으로 추적 대상 뒤에 둘 3인칭 카메라 거리를 설정합니다.
	 * @param[in] value 3인칭 카메라를 추적 대상 뒤에 둘 거리
	 */
	void SetFollowDistance(TUK::F32 value) noexcept;

	/**
	 * @brief 3인칭 카메라가 추적 대상 위로 유지하는 높이를 반환합니다.
	 * @return 3인칭 카메라를 추적 대상 위에 둘 높이
	 */
	[[nodiscard]] TUK::F32 GetFollowHeight() const noexcept;

	/**
	 * @brief 지정한 값으로 추적 대상 위에 둘 3인칭 카메라 높이를 설정합니다.
	 * @param[in] value 3인칭 카메라를 추적 대상 위에 둘 높이
	 */
	void SetFollowHeight(TUK::F32 value) noexcept;

	/**
	 * @brief 3인칭 카메라가 목표 위치와 방향을 따라가는 보간 속도를 반환합니다.
	 * @return 3인칭 카메라가 목표 위치와 방향을 따라가는 속도
	 */
	[[nodiscard]] TUK::F32 GetSmoothSpeed() const noexcept;

	/**
	 * @brief 지정한 값으로 3인칭 카메라가 목표 위치와 방향을 따라가는 속도를 설정합니다.
	 * @param[in] value 3인칭 카메라가 목표 위치와 방향을 따라갈 속도
	 */
	void SetSmoothSpeed(TUK::F32 value) noexcept;

	/**
	 * @brief 현재 1인칭 시점인지 확인합니다.
	 * @return 현재 1인칭 시점 사용 여부
	 */
	[[nodiscard]] bool IsFirstPerson() const noexcept;

	/**
	 * @brief 1인칭 또는 3인칭 시점을 설정합니다.
	 * @param[in] value 1인칭 시점은 참, 3인칭 시점은 거짓
	 */
	void SetFirstPerson(bool value) noexcept;

	/**
	 * @brief 추적 대상 기준의 1인칭 카메라 로컬 오프셋을 반환합니다.
	 * @return 추적 대상의 로컬 좌표계에서 본 1인칭 카메라 위치
	 */
	[[nodiscard]] const TUK::Vector3D<TUK::F32>& GetFirstPersonOffset() const noexcept;

	/**
	 * @brief 지정한 벡터로 대상 기준의 1인칭 카메라 상대 위치를 설정합니다.
	 * @param[in] value 추적 대상의 로컬 좌표계에서 쓸 1인칭 카메라 위치
	 */
	void SetFirstPersonOffset(const TUK::Vector3D<TUK::F32>& value) noexcept;

	/**
	 * @brief 현재 카메라의 화면 안에 있는 표적 위치에 포커싱 표식을 그립니다.
	 * @param[in,out] context 렌더링 명령에 접근할 실행 컨텍스트
	 * @param[in] camera 현재 장면을 그리는 카메라
	 * @param[in] worldPosition 표식을 놓을 월드 위치, 포커싱이 해제되었으면 널 포인터
	 */
	void DrawFocusMarker(
		TUK::SystemContext& context,
		const TUK::Camera* camera,
		const TUK::Vector3D<TUK::F32>* worldPosition);

private:
	/**
	 * @brief 뷰포트 중심을 기준으로 지정한 픽셀 위치에 조준 UI 텍스처를 그립니다.
	 * @param[in,out] commands UI를 그릴 그래픽 명령 버퍼
	 * @param[in] texture 표시할 텍스처
	 * @param[in] pixelOffset 뷰포트 중심에서의 픽셀 위치
	 * @param[in] size 정사각형 UI의 한 변 크기(픽셀)
	 * @param[in] opacity UI의 불투명도
	 */
	void DrawAimTexture(
		TUK::GPUCommandBuffer& commands,
		const TUK::TextureAsset* texture,
		const TUK::Vector2D<TUK::F32>& pixelOffset,
		TUK::F32 size,
		TUK::F32 opacity) const;
	/**
	 * @brief 3인칭 카메라의 기본 추적 거리.
	 */
	static constexpr TUK::F32 DEFAULT_FOLLOW_DISTANCE = 10.0f;

	/**
	 * @brief 3인칭 카메라의 기본 추적 높이.
	 */
	static constexpr TUK::F32 DEFAULT_FOLLOW_HEIGHT = 3.0f;

	/**
	 * @brief 카메라 보간 추적의 기본 속도.
	 */
	static constexpr TUK::F32 DEFAULT_SMOOTH_SPEED = 10.0f;

	/**
	 * @brief 1인칭 카메라의 기본 높이 오프셋.
	 */
	static constexpr TUK::F32 DEFAULT_FIRST_PERSON_HEIGHT = 1.5f;

	/**
	 * @brief 1인칭 카메라의 기본 전방 오프셋.
	 */
	static constexpr TUK::F32 DEFAULT_FIRST_PERSON_FORWARD = 0.5f;

	/**
	 * @brief 화면 중앙에 표시할 조준선 크기.
	 */
	static constexpr TUK::F32 CROSSHAIR_SIZE = 32.0f;

	/**
	 * @brief 카메라 위치와 방향을 계산할 때 기준으로 삼는 추적 대상의 변환.
	 */
	const TUK::Transform* target = nullptr;

	/**
	 * @brief 1인칭에서만 사용할 추적 대상의 변환.
	 */
	const TUK::Transform* firstPersonTarget = nullptr;

	/**
	 * @brief 별도 1인칭 추적 대상의 로컬 카메라 위치.
	 */
	TUK::Vector3D<TUK::F32> firstPersonTargetOffset{};

	/**
	 * @brief 3인칭 카메라를 추적 대상 뒤에 둘 거리.
	 */
	TUK::F32 followDistance = DEFAULT_FOLLOW_DISTANCE;

	/**
	 * @brief 3인칭 카메라를 추적 대상 위에 둘 높이.
	 */
	TUK::F32 followHeight = DEFAULT_FOLLOW_HEIGHT;

	/**
	 * @brief 3인칭 카메라가 목표 위치와 방향을 따라가는 속도.
	 */
	TUK::F32 smoothSpeed = DEFAULT_SMOOTH_SPEED;

	/**
	 * @brief 추적 대상의 로컬 좌표계에서 본 1인칭 카메라 위치.
	 */
	TUK::Vector3D<TUK::F32> firstPersonOffset{ 0.0f, DEFAULT_FIRST_PERSON_HEIGHT, DEFAULT_FIRST_PERSON_FORWARD };

	/**
	 * @brief 현재 1인칭 카메라를 사용할지 여부.
	 */
	bool isFirstPerson = false;

	/**
	 * @brief 다음 3인칭 갱신에서 위치와 방향을 즉시 적용할지 여부.
	 */
	bool shouldSnapToThirdPerson = true;

	/**
	 * @brief 이번 일반 갱신 단계에서 가속 이동이 발생했는지 여부.
	 */
	bool movedWithBoost = false;

	/**
	 * @brief 조준점 텍스처.
	 */
	const TUK::TextureAsset* crosshairTexture = nullptr;

	/**
	 * @brief 1인칭 조준점의 현재 불투명도.
	 */
	TUK::F32 crosshairOpacity = 0.0f;

	/**
	 * @brief 선택한 적기 위에 그리는 포커싱 표식 텍스처.
	 */
	const TUK::TextureAsset* focusTexture = nullptr;

	/**
	 * @brief 포커싱 표식이 마지막으로 표시된 정규화 화면 위치.
	 */
	TUK::Vector2D<TUK::F32> focusMarkerOffset{};

	/**
	 * @brief 포커싱 표식의 현재 불투명도.
	 */
	TUK::F32 focusMarkerOpacity = 0.0f;

	/**
	 * @brief 조준점 렌더링에 사용할 머티리얼.
	 */
	const TUK::MaterialAsset* crosshairMaterial = nullptr;
};

inline const TUK::Transform* PlayerCameraController::GetTarget() const noexcept
{
	return target;
}

inline void PlayerCameraController::SetTarget(const TUK::Transform* value) noexcept
{
	if (target != value)
	{
		firstPersonTarget = nullptr;
	}

	target = value;
	shouldSnapToThirdPerson = true;
}

inline void PlayerCameraController::SetFirstPersonTarget(
	const TUK::Transform*          value,
	const TUK::Vector3D<TUK::F32>& localOffset) noexcept
{
	firstPersonTarget = value;
	firstPersonTargetOffset = localOffset;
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
	if (isFirstPerson && !value)
	{
		shouldSnapToThirdPerson = true;
	}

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
