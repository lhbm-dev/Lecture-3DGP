/**
 * @file
 * @brief 스테이지 레벨이 공통으로 상속하는 기반 장면 클래스를 선언합니다.
 */

#pragma once

#include <random>
#include <string_view>
#include <vector>

#include "Framework/Framework.hpp"

/**
 * @class Scene_Stage
 * @brief 플레이 레벨이 공유하는 장면 구성을 제공합니다.
 */
class Scene_Stage : public TUK::Scene
{
public:
	Scene_Stage() noexcept = default;
	~Scene_Stage() noexcept override = default;

protected:
	/**
	 * @brief 해당 장면을 불러오는 단계에서 호출됩니다.
	 */
	void OnLoad() override;

	/**
	 * @brief 해당 장면을 내리는 단계에서 호출됩니다.
	 */
	void OnUnload() override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate() override;

	/**
	 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
	 */
	void OnFixedUpdate() override;

	/**
	 * @brief 플레이어 모델 경로를 반환합니다.
	 * @return 플레이어 모델 경로
	 */
	virtual std::wstring_view GetPlayerModelPath() const noexcept;

	/**
	 * @brief 적 모델 경로를 반환합니다.
	 * @return 적 모델 경로
	 */
	virtual std::wstring_view GetEnemyModelPath() const noexcept;

	/**
	 * @brief 플레이어 애니메이션 경로를 반환합니다.
	 * @return 플레이어 애니메이션 경로
	 */
	virtual std::wstring_view GetPlayerAnimationPath() const noexcept;

	/**
	 * @brief 지형 경로를 반환합니다.
	 * @return 지형 경로
	 */
	virtual std::wstring_view GetTerrainPath() const noexcept = 0;

	/**
	 * @brief 지형 머티리얼 경로를 반환합니다.
	 * @return 지형 머티리얼 경로
	 */
	virtual std::wstring_view GetTerrainMaterialPath() const noexcept = 0;

	/**
	 * @brief 지형 객체 이름을 반환합니다.
	 * @return 지형 객체 이름
	 */
	virtual std::wstring_view GetTerrainObjectName() const noexcept = 0;

	/**
	 * @brief 플레이어 생성 위치를 반환합니다.
	 * @return 플레이어 생성 위치
	 */
	virtual TUK::Vector3D GetPlayerSpawnPosition() const noexcept = 0;

	/**
	 * @brief 플레이어 충돌체 크기를 반환합니다.
	 * @return 플레이어 충돌체 크기
	 */
	virtual TUK::Vector3D GetPlayerColliderSize() const noexcept = 0;

	/**
	 * @brief 플레이어 충돌체 중심을 반환합니다.
	 * @return 플레이어 충돌체 중심
	 */
	virtual TUK::Vector3D GetPlayerColliderCenter() const noexcept;

	/**
	 * @brief 적 충돌체 크기를 반환합니다.
	 * @return 적 충돌체 크기
	 */
	virtual TUK::Vector3D GetEnemyColliderSize() const noexcept;

	/**
	 * @brief 적 충돌체 중심을 반환합니다.
	 * @return 적 충돌체 중심
	 */
	virtual TUK::Vector3D GetEnemyColliderCenter() const noexcept;

	/**
	 * @brief 적 생성기 위치를 반환합니다.
	 * @return 적 생성기 위치
	 */
	virtual TUK::Vector3D GetEnemySpawnerPosition() const noexcept;

	/**
	 * @brief 적 생성 영역의 반폭을 반환합니다.
	 * @return 적 생성 영역의 반폭
	 */
	virtual TUK::Vector3D GetEnemySpawnHalfExtents() const noexcept = 0;

	/**
	 * @brief 플레이어로부터 유지할 적 생성 최소 거리를 반환합니다.
	 * @return 플레이어로부터 유지할 적 생성 최소 거리
	 */
	virtual float GetEnemyMinDistanceFromPlayer() const noexcept;

	/**
	 * @brief 적 생성 개수를 반환합니다.
	 * @return 적 생성 개수
	 */
	virtual int GetEnemySpawnCount() const noexcept = 0;

	/**
	 * @brief 조명 방향을 반환합니다.
	 * @return 조명 방향
	 */
	virtual TUK::Vector3D GetLightDirection() const noexcept = 0;

	/**
	 * @brief 조명 색상을 반환합니다.
	 * @return 조명 색상
	 */
	virtual TUK::ColorRGBA GetLightColor() const noexcept;

	/**
	 * @brief 카메라 생성 위치를 반환합니다.
	 * @return 카메라 생성 위치
	 */
	virtual TUK::Vector3D GetCameraSpawnPosition() const noexcept;

	/**
	 * @brief 카메라 오프셋을 반환합니다.
	 * @return 카메라 오프셋
	 */
	virtual TUK::Vector3D GetCameraOffset() const noexcept;

	/**
	 * @brief 1인칭 오프셋을 반환합니다.
	 * @return 1인칭 오프셋
	 */
	virtual TUK::Vector3D GetFirstPersonOffset() const noexcept;

	/**
	 * @brief 하늘 배경 색상을 반환합니다.
	 * @return 하늘 배경 색상
	 */
	virtual TUK::ColorRGBA GetSkyColor() const noexcept;

	/**
	 * @brief 지정한 위치에 적 게임 객체를 생성합니다.
	 * @param[in] position 적을 생성할 월드 위치
	 */
	void SpawnEnemy(const TUK::Vector3D& position);

private:
	/**
	 * @brief 플레이어를 생성합니다.
	 * @return 생성된 플레이어 게임 객체 포인터
	 * @retval nullptr 플레이어 생성에 실패한 경우
	 */
	[[nodiscard]] TUK::GameObject* CreatePlayer();

	/**
	 * @brief 스테이지 설정에 맞게 적 게임 객체들을 생성합니다.
	 */
	void CreateEnemies();

	/**
	 * @brief 조명을 생성합니다.
	 */
	void CreateLight();

	/**
	 * @brief 지형을 생성합니다.
	 */
	void CreateTerrain();

	/**
	 * @brief 카메라를 생성합니다.
	 * @param[in] newPlayerTransform 카메라가 추적할 플레이어 변환
	 */
	void CreateCamera(TUK::Transform* newPlayerTransform);

	/**
	 * @brief 플레이어 객체의 기본 대기 애니메이션을 재생합니다.
	 * @param[in] newPlayerObject 애니메이션을 재생할 플레이어 객체
	 */
	void PlayPlayerIdleAnimation(TUK::GameObject* newPlayerObject);

	/**
	 * @brief 해당 스테이지의 클리어 조건을 확인합니다.
	 */
	void CheckStageClear();

	/**
	 * @brief 디버깅 목적으로 적 한 개체를 제거합니다.
	 */
	void DestroyOneEnemyForDebug();

	/**
	 * @brief 플레이어 생성 위치를 결정합니다.
	 * @return 지형 높이를 반영한 플레이어의 생성 위치
	 */
	[[nodiscard]] TUK::Vector3D ResolvePlayerSpawnPosition() const;

	/**
	 * @brief 적 생성 위치를 결정합니다.
	 * @param newSpawnPosition 생성 위치
	 * @return 지형 높이를 반영한 적의 생성 위치
	 */
	[[nodiscard]] TUK::Vector3D ResolveEnemySpawnPosition(TUK::Vector3D newSpawnPosition) const;

	/**
	 * @brief 적 생성 영역 내에서 서로 겹치지 않는 초기 생성 위치 목록을 생성합니다.
	 * @param[in] center 생성 영역 중심 위치
	 * @param[in] playerPosition 플레이어 시작 위치
	 * @param newSpawnCount 생성할 적 개수
	 * @return 생성된 적 초기 위치 목록
	 */
	[[nodiscard]] std::vector<TUK::Vector3D> GenerateEnemySpawnPositions(
		const TUK::Vector3D& center,
		const TUK::Vector3D& playerPosition,
		int                  newSpawnCount);

	/**
	 * @brief 난수 엔진.
	 */
	std::mt19937 randomEngine{ std::random_device{}() };

	/**
	 * @brief 스테이지 클리어 발생 여부.
	 */
	bool stageClearTriggered{ false };

	/**
	 * @brief 초기 적 생성 개수.
	 */
	int initialEnemySpawnCount{ 0 };
};
