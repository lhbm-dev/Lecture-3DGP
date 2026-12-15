/**
 * @file
 * @brief 무작위 방향으로 이동하며 회전하는 장애물 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Framework.hpp"

/**
 * @class RotatingObstacle
 * @brief 장애물의 회전을 시간에 따라 갱신합니다.
 */
class RotatingObstacle final : public TUK::Component
{
public:
	~RotatingObstacle() override = default;

	/**
	 * @brief 회전 속도를 반환합니다.
	 * @return 회전 속도
	 */
	[[nodiscard]] float GetRotationSpeed() const;

	/**
	 * @brief 회전 속도를 지정합니다.
	 * @param newRotationSpeed 회전 속도
	 */
	void SetRotationSpeed(float newRotationSpeed);

	/**
	 * @brief 충돌 반경을 반환합니다.
	 * @return 충돌 반경
	 */
	[[nodiscard]] float GetCollisionRadius() const;

	/**
	 * @brief 충돌 반경을 지정합니다.
	 * @param newCollisionRadius 충돌 반경
	 */
	void SetCollisionRadius(float newCollisionRadius);

	/**
	 * @brief 이동 속도를 반환합니다.
	 * @return 이동 속도
	 */
	[[nodiscard]] float GetMovementSpeed() const;

	/**
	 * @brief 이동 속도를 지정합니다.
	 * @param newMovementSpeed 이동 속도
	 */
	void SetMovementSpeed(float newMovementSpeed);

	/**
	 * @brief 방향 전환 간격 범위를 지정합니다.
	 * @param minInterval 최소 간격
	 * @param maxInterval 최대 간격
	 */
	void SetDirectionChangeIntervalRange(float minInterval, float maxInterval);

	/**
	 * @brief 장애물 크기를 반환합니다.
	 * @return 장애물 크기
	 */
	[[nodiscard]] int GetObstacleSize() const;

	/**
	 * @brief 장애물 크기를 지정합니다.
	 * @param newObstacleSize 장애물 크기
	 */
	void SetObstacleSize(int newObstacleSize);

protected:
	/**
	 * @brief 소유 객체에 해당 컴포넌트가 연결된 직후 호출됩니다.
	 */
	void OnAttach() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

private:
	/**
	 * @brief 다음 이동 방향과 방향 유지 시간을 무작위로 선택합니다.
	 */
	void ChooseNextMovementDirection();

	/**
	 * @brief 회전 속도.
	 */
	float rotationSpeed{ 90.0f };

	/**
	 * @brief 충돌 반경.
	 */
	float collisionRadius{ 1.0f };

	/**
	 * @brief 이동 속도.
	 */
	float movementSpeed{ 3.0f };

	/**
	 * @brief 최솟값 방향 전환 간격.
	 */
	float minDirectionChangeInterval{ 1.5f };

	/**
	 * @brief 최댓값 방향 전환 간격.
	 */
	float maxDirectionChangeInterval{ 3.5f };

	/**
	 * @brief 다음 방향 전환까지 남은 시간.
	 */
	float remainingDirectionChangeTime{ 0.0f };

	/**
	 * @brief 이동 방향.
	 */
	TUK::Vector3D movementDirection{ TUK::Vector3D::GetForward() };

	/**
	 * @brief 장애물 크기.
	 */
	int obstacleSize{ 1 };

	/**
	 * @brief 난수 엔진.
	 */
	std::mt19937 randomEngine{ std::random_device{}() };
};
