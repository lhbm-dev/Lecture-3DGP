/**
 * @file
 * @brief 전차와 지형 배치를 구성하는 전차 스테이지 월드 타입을 선언합니다.
 */

#pragma once

#include <array>
#include <string_view>

#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

#include "World_LevelBase.hpp"

class PlayerTank;

/**
 * @class World_LevelRock
 * @brief 암석 스테이지의 전차와 지형 배치를 제공합니다.
 */
class World_LevelRock : public World_LevelBase
{
public:
	using World_LevelBase::World_LevelBase;

private:
	/**
	 * @brief 스테이지 시작 시 배치할 적의 수.
	 */
	static constexpr TUK::I32 ENEMY_TANK_COUNT = 10;

	/**
	 * @struct WallSide
	 * @brief 정사각 외곽 성벽의 한 변 배치 기준 정보를 정의합니다.
	 */
	struct WallSide final
	{
		/**
		 * @brief 해당 변의 중심 XZ 좌표.
		 */
		TUK::Vector3D<TUK::F32> center{};

		/**
		 * @brief 해당 변을 따라 진행하는 단위 접선 벡터.
		 */
		TUK::Vector3D<TUK::F32> tangent{};

		/**
		 * @brief 성벽 세그먼트에 적용할 Y축 회전 각도(도).
		 */
		TUK::F32 yawDegrees = 0.0f;
	};

	/**
	 * @brief 스테이지의 환경과 전투 객체를 배치합니다.
	 * @param[in] context 스테이지 에셋과 디스플레이를 조회할 시스템 컨텍스트
	 * @return 배치한 적의 수
	 */
	[[nodiscard]] TUK::USize CreateLevel(const TUK::SystemContext& context) override;

	/**
	 * @brief 적 파괴 시 남은 적 수 알림 문구에 사용할 전차 유닛 복수 명칭을 반환합니다.
	 * @return 적 유닛 복수 영문 명칭("mechs")
	 */
	[[nodiscard]] std::string_view GetEnemyUnitPluralName() const noexcept override;

	/**
	 * @brief 스테이지의 하늘과 방향광을 배치합니다.
	 * @param[in] orbitCenter 방향광이 바라볼 플레이어 시작 지점의 지면 위치
	 */
	void CreateEnvironment(const TUK::Vector3D<TUK::F32>& orbitCenter);

	/**
	 * @brief 지정한 위치에 플레이어 기체를 배치하고 추적 카메라를 연결합니다.
	 * @param[in,out] assets 기체 모델을 불러올 서브시스템
	 * @param[in] position 플레이어 시작 위치
	 * @param[in,out] cameraController 플레이어를 추적할 카메라 컨트롤러
	 * @return 배치한 플레이어 기체
	 */
	[[nodiscard]] PlayerTank* SpawnPlayer(
		TUK::AssetSubsystem* assets,
		const TUK::Vector3D<TUK::F32>& position,
		PlayerCameraController* cameraController);

	/**
	 * @brief 지형을 기준으로 적 기체를 배치합니다.
	 * @param[in,out] assets 적 기체 모델을 불러올 서브시스템
	 * @param[in] terrain 시작 위치를 계산할 지형
	 * @return 건물 배치에서 제외할 적의 시작 위치 목록
	 */
	[[nodiscard]] std::array<TUK::Vector3D<TUK::F32>, ENEMY_TANK_COUNT> SpawnEnemies(
		TUK::AssetSubsystem* assets,
		const TUK::Terrain* terrain);

	/**
	 * @brief 스테이지 외곽을 따라 석조 성벽과 보루 망루 경계를 배치합니다.
	 * @param[in,out] assets 성벽 모델을 불러올 에셋 서브시스템
	 * @param[in] terrain 높이를 샘플링할 스테이지 지형
	 */
	void PopulateFortressWall(TUK::AssetSubsystem* assets, const TUK::Terrain* terrain);

	/**
	 * @brief 망루 바닥 반경 내 최대 지형 높이를 샘플링합니다.
	 * @param[in] terrain 높이를 조회할 지형
	 * @param[in] x 망루 중심 X 좌표
	 * @param[in] z 망루 중심 Z 좌표
	 * @param[in] sampleRadius 샘플링 반경
	 * @return 망루 바닥을 배치할 월드 Y 높이
	 */
	[[nodiscard]] TUK::F32 SampleTowerHeight(
		const TUK::Terrain* terrain,
		TUK::F32            x,
		TUK::F32            z,
		TUK::F32            sampleRadius) const noexcept;

	/**
	 * @brief 지정한 위치에 성벽 망루 액터를 생성하고 LOD와 충돌체를 부착합니다.
	 * @param[in] terrain 높이를 조회할 지형
	 * @param[in] towerModel 망루 모델 에셋
	 * @param[in] lod1 1단계 LOD 메시
	 * @param[in] lod2 2단계 LOD 메시
	 * @param[in] x 망루 월드 X 좌표
	 * @param[in] z 망루 월드 Z 좌표
	 * @param[in] towerIndex 망루 이름 번호
	 */
	void SpawnFortressTower(
		const TUK::Terrain*    terrain,
		const TUK::ModelAsset* towerModel,
		const TUK::MeshAsset*  lod1,
		const TUK::MeshAsset*  lod2,
		TUK::F32               x,
		TUK::F32               z,
		TUK::USize             towerIndex);
};
