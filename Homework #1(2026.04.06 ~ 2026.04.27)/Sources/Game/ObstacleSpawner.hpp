#pragma once

#include <random>

#include "Framework/Framework.hpp"

/**
 * @class ObstacleSpawner
 * @brief 플레이 영역에 장애물을 생성합니다.
 */
class ObstacleSpawner final : public TUK::Component
{
public:
	~ObstacleSpawner() override = default;

	/**
	 * @brief 최댓값 장애물 개수를 반환합니다.
	 * @return 최댓값 장애물 개수
	 */
	[[nodiscard]] int GetMaxObstacleCount() const;

	/**
	 * @brief 최댓값 장애물 개수를 지정합니다.
	 * @param newMaxObstacleCount 최댓값 장애물 개수
	 */
	void SetMaxObstacleCount(int newMaxObstacleCount);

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
	 * @brief `SpawnObstacles`를 처리합니다.
	 * @param newCount 개수
	 */
	void SpawnObstacles(int newCount);

	/**
	 * @brief 현재 장애물 개수를 반환합니다.
	 * @return 현재 장애물 개수
	 */
	[[nodiscard]] int GetCurrentObstacleCount() const;

	/**
	 * @brief 목표 장애물 개수를 반환합니다.
	 * @return 목표 장애물 개수
	 */
	[[nodiscard]] int GetDesiredObstacleCount() const;

	/**
	 * @brief 장애물 메시를 조회하고, 없으면 생성합니다.
	 * @return 조회하거나 생성한 장애물 메시의 포인터
	 */
	TUK::Mesh* GetOrCreateObstacleMesh();

	/**
	 * @brief 최댓값 장애물 개수.
	 */
	int maxObstacleCount{ 50 };

	/**
	 * @brief 최솟값 생성 반경.
	 */
	float minSpawnRadius{ 30.0f };

	/**
	 * @brief 최댓값 생성 반경.
	 */
	float maxSpawnRadius{ 120.0f };

	/**
	 * @brief 최솟값 장애물 스케일.
	 */
	float minObstacleScale{ 1.0f };

	/**
	 * @brief 최댓값 장애물 스케일.
	 */
	float maxObstacleScale{ 5.0f };

	/**
	 * @brief 최솟값 회전 속도.
	 */
	float minRotationSpeed{ 30.0f };

	/**
	 * @brief 최댓값 회전 속도.
	 */
	float maxRotationSpeed{ 180.0f };

	/**
	 * @brief `spawnSerial`.
	 */
	int spawnSerial{ 0 };

	/**
	 * @brief 장애물 메쉬.
	 */
	TUK::Mesh* obstacleMesh{ nullptr };

	/**
	 * @brief 난수 엔진.
	 */
	std::mt19937 randomEngine{ std::random_device{}() };
};
