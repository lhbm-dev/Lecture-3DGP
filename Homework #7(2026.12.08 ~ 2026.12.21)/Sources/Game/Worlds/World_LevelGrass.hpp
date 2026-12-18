/**
 * @file
 * @brief 전투기 배치를 구성하는 제트 스테이지 월드 타입을 선언합니다.
 */

#pragma once

#include <array>
#include <string_view>

#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

#include "World_LevelBase.hpp"

class PlayerJet;

/**
 * @class World_LevelGrass
 * @brief 초원 스테이지의 전투기 배치를 제공합니다.
 */
class World_LevelGrass : public World_LevelBase
{
public:
	using World_LevelBase::World_LevelBase;

private:
	/**
	 * @brief 스테이지 시작 시 배치할 적의 수.
	 */
	static constexpr TUK::I32 ENEMY_JET_COUNT = 10;

	/**
	 * @brief 지면 위 플레이어와 적의 시작 고도.
	 */
	static constexpr TUK::F32 FLIGHT_ALTITUDE = 30.0f;

	/**
	 * @brief 스테이지의 환경과 전투 객체를 배치합니다.
	 * @param[in] context 스테이지 에셋과 디스플레이를 조회할 시스템 컨텍스트
	 * @return 배치한 적의 수
	 */
	[[nodiscard]] TUK::USize CreateLevel(const TUK::SystemContext& context) override;

	/**
	 * @brief 적 파괴 시 남은 적 수 알림 문구에 사용할 비행체 유닛 복수 명칭을 반환합니다.
	 * @return 적 유닛 복수 영문 명칭("aircraft")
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
	[[nodiscard]] PlayerJet* SpawnPlayer(
		TUK::AssetSubsystem* assets,
		const TUK::Vector3D<TUK::F32>& position,
		PlayerCameraController* cameraController);

	/**
	 * @brief 지형을 기준으로 적 기체를 배치합니다.
	 * @param[in,out] assets 적 기체 모델을 불러올 서브시스템
	 * @param[in] terrain 시작 위치를 계산할 지형
	 * @return 건물 배치에서 제외할 적의 시작 위치 목록
	 */
	[[nodiscard]] std::array<TUK::Vector3D<TUK::F32>, ENEMY_JET_COUNT> SpawnEnemies(
		TUK::AssetSubsystem* assets,
		const TUK::Terrain* terrain);
};
