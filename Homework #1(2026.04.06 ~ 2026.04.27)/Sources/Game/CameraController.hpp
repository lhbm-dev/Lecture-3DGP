/**
 * @file
 * @brief 대상 변환을 부드럽게 추적하는 카메라 제어 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class CameraController
 * @brief 대상 변환을 기준으로 카메라의 추적 위치를 계산합니다.
 */
class CameraController final : public TUK::Component
{
public:
	~CameraController() override = default;

	/**
	 * @brief 대상을 반환합니다.
	 * @return 대상 포인터
	 */
	[[nodiscard]] TUK::Transform* GetTarget() const;

	/**
	 * @brief 대상을 지정합니다.
	 * @param[in] newTarget 추적할 대상 변환
	 */
	void SetTarget(TUK::Transform* newTarget);

	/**
	 * @brief 오프셋을 반환합니다.
	 * @return 오프셋 참조
	 */
	[[nodiscard]] const TUK::Vector3D& GetOffset() const;

	/**
	 * @brief 오프셋을 지정합니다.
	 * @param[in] newOffset 오프셋
	 */
	void SetOffset(const TUK::Vector3D& newOffset);

protected:
	/**
	 * @brief 해당 컴포넌트의 일반 갱신 직후 호출됩니다.
	 */
	void OnLateUpdate() override;

private:
	/**
	 * @brief 대상.
	 */
	TUK::Transform* target{ nullptr };

	/**
	 * @brief 오프셋.
	 */
	TUK::Vector3D offset{ 0.0f, 3.0f, -7.0f };

	/**
	 * @brief 추적 속도 벡터.
	 */
	TUK::Vector3D followVelocity{ 0.0f, 0.0f, 0.0f };
};
