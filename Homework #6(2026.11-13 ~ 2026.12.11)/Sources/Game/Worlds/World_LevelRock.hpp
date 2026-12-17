/**
 * @file
 * @brief 전차와 지형 배치를 구성하는 전차 스테이지 월드 타입을 선언합니다.
 */

#pragma once

#include <array>
#include <optional>
#include <string_view>

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

#include "World_LevelBase.hpp"

/**
 * @class World_LevelRock
 * @brief 암석 스테이지의 전차와 지형 배치를 제공합니다.
 */
class World_LevelRock : public World_LevelBase
{
private:
	/**
	 * @struct TreadPath
	 * @brief 한쪽 궤도의 접지점과 거리 샘플링 상태를 정의합니다.
	 */
	struct TreadPath
	{
		/**
		 * @brief 직전 갱신에서 측정한 접지점.
		 */
		std::optional<TUK::Vector3D<TUK::F32>> previousContact;

		/**
		 * @brief 다음 자국을 남길 때까지 이동할 거리.
		 */
		TUK::F32 distanceToNext = 0.0f;
	};

	/**
	 * @brief 스테이지의 환경과 전투 객체를 배치합니다.
	 * @param[in,out] context 카메라와 입력을 초기화할 시스템 컨텍스트
	 * @param[in,out] assets 에셋을 불러올 서브시스템
	 * @return 배치한 적의 수
	 */
	[[nodiscard]] TUK::USize CreateLevel(TUK::SystemContext& context, TUK::AssetSubsystem* assets) override;

	/**
	 * @brief 적 파괴 시 남은 적 수 알림 문구에 사용할 전차 유닛 복수 명칭을 반환합니다.
	 * @return 적 유닛 복수 영문 명칭("mechs")
	 */
	[[nodiscard]] std::string_view GetEnemyUnitPluralName() const noexcept override;

	/**
	 * @brief 플레이어 이동을 반영한 뒤 좌우 궤도 접지 경로를 갱신할 때 호출됩니다.
	 */
	void OnLevelLateUpdate() override;

	/**
	 * @brief 전차 스테이지를 나갈 때 호출됩니다.
	 */
	void OnLevelExit() noexcept override;

	/**
	 * @brief 스테이지 외곽을 따라 석조 성벽과 보루 망루 경계를 배치합니다.
	 * @param[in,out] assets 성벽 모델을 불러올 에셋 서브시스템
	 * @param[in] terrain 높이를 샘플링할 스테이지 지형
	 */
	void PopulateFortressWall(TUK::AssetSubsystem* assets, const TUK::Terrain* terrain);

	/**
	 * @brief 한쪽 궤도의 이동 구간을 일정 거리로 나누어 자국을 찍습니다.
	 * @param[in,out] path 현재 궤도의 직전 접지점과 남은 거리
	 * @param[in] contact 현재 갱신에서 측정한 접지점
	 * @param[in] width 해당 궤도의 접지 폭
	 * @param[in,out] decals 자국을 추가할 지형 데칼 컴포넌트
	 */
	void UpdateTreadPath(
		TreadPath& path,
		const TUK::Vector3D<TUK::F32>& contact,
		TUK::F32 width,
		TUK::DecalProjector& decals);

	/**
	 * @brief 플레이어의 좌우 궤도별 이동 경로.
	 */
	std::array<TreadPath, 2> treadPaths{};

	/**
	 * @brief 지형 위에 투영할 궤도 자국 텍스처.
	 */
	const TUK::TextureAsset* treadMarkTexture = nullptr;

	/**
	 * @brief 플레이어 전차의 주행·발사 상태 머신 컨트롤러.
	 */
	TUK::AnimatorController playerAnimatorController;

	/**
	 * @brief 적 전차 편대가 공유하는 주행·발사 상태 머신 컨트롤러.
	 */
	TUK::AnimatorController enemyAnimatorController;
};
