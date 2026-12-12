#pragma once

#include <string>

#include "Framework/Framework.hpp"

/**
 * @class CameraController
 * @brief 대상 변환을 기준으로 카메라의 추적 위치를 계산합니다.
 */
class CameraController : public TUK::Component
{
public:
	CameraController() = default;
	~CameraController() override = default;

	/**
	 * @brief 대상을 반환합니다.
	 * @return 대상 포인터
	 */
	[[nodiscard]] TUK::Transform* GetTarget() noexcept;

	/**
	 * @brief 대상을 지정합니다.
	 * @param newTarget 대상
	 */
	void SetTarget(TUK::Transform* newTarget) noexcept;

	/**
	 * @brief 오프셋을 반환합니다.
	 * @return 오프셋 참조
	 */
	[[nodiscard]] const TUK::Vector3D& GetOffset() const noexcept;

	/**
	 * @brief 오프셋을 지정합니다.
	 * @param[in] newOffset 오프셋
	 */
	void SetOffset(const TUK::Vector3D& newOffset) noexcept;

	/**
	 * @brief 추적 속도 벡터를 반환합니다.
	 * @return 추적 속도 벡터 참조
	 */
	[[nodiscard]] const TUK::Vector3D& GetFollowVelocity() const noexcept;

	/**
	 * @brief 추적 속도 벡터를 지정합니다.
	 * @param[in] velocity 속도 벡터
	 */
	void SetFollowVelocity(const TUK::Vector3D& velocity) noexcept;

	/**
	 * @brief 보간 시간을 반환합니다.
	 * @return 보간 시간
	 */
	[[nodiscard]] float GetSmoothTime() const noexcept;

	/**
	 * @brief 보간 시간을 지정합니다.
	 * @param smoothTime 보간 시간
	 */
	void SetSmoothTime(float smoothTime) noexcept;

	/**
	 * @brief 1인칭 오프셋을 지정합니다.
	 * @param[in] newOffset 오프셋
	 */
	void SetFirstPersonOffset(const TUK::Vector3D& newOffset) noexcept;

	/**
	 * @brief 3인칭 오프셋을 지정합니다.
	 * @param[in] newOffset 오프셋
	 */
	void SetThirdPersonOffset(const TUK::Vector3D& newOffset) noexcept;

	/**
	 * @brief 조준점 객체를 지정합니다.
	 * @param crosshair `crosshair`
	 */
	void SetCrosshairObject(TUK::GameObject* crosshair) noexcept;

protected:
	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 * @param deltaTime 이전 갱신 이후 경과 시간
	 */
	void OnLateUpdate(float deltaTime) override;

private:
	/**
	 * @brief 대상을 결정합니다.
	 * @return 처리 결과가 가리키는 대상의 포인터
	 * @retval 널 포인터 요청 조건에 맞는 유효한 결과가 없는 경우
	 */
	[[nodiscard]] TUK::Transform* ResolveTarget();

	/**
	 * @brief 조준점 객체.
	 */
	TUK::GameObject* crosshairObject{ nullptr };

	/**
	 * @brief 대상 태그.
	 */
	std::wstring targetTag;

	/**
	 * @brief 대상 이름.
	 */
	std::wstring targetName;

	/**
	 * @brief 대상 태그 여부.
	 */
	bool useTargetTag{ false };

	/**
	 * @brief 오프셋.
	 */
	TUK::Vector3D offset{ 0.0f, 5.0f, -10.0f };

	/**
	 * @brief 1인칭 오프셋.
	 */
	TUK::Vector3D firstPersonOffset{ 0.0f, 1.6f, 0.0f };

	/**
	 * @brief 3인칭 오프셋.
	 */
	TUK::Vector3D thirdPersonOffset{ 0.0f, 2.0f, -3.0f };

	/**
	 * @brief 추적 속도 벡터.
	 */
	TUK::Vector3D followVelocity{ 0.0f, 0.0f, 0.0f };

	/**
	 * @brief `FirstPerson` 여부.
	 */
	bool isFirstPerson{ false };

	/**
	 * @brief 추적 보간 시간.
	 */
	float followSmoothTime{ 0.1f };
};
