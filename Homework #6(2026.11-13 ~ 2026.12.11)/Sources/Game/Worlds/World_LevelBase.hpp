/**
 * @file
 * @brief 전투 스테이지의 환경 구성, HUD, 입력 및 결과 전환을 선언합니다.
 */

#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

#include "Framework/Core.hpp"
#include "Framework/Content.hpp"

#include "Framework/Math.hpp"

#include "Framework/Actors.hpp"

#include "Framework/Graphics.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"

#include "Framework/UI.hpp"

class PlayerCameraController;
class TerrainDecalRenderer;

/**
 * @class World_LevelBase
 * @brief 전투 스테이지의 환경 구성, HUD, 입력 및 결과 전환을 제공합니다.
 */
class World_LevelBase : public TUK::WorldBase
{
public:
	/**
	 * @brief 해당 스테이지에 남아 있는 적의 수를 반환합니다.
	 * @return 남아 있는 적의 수
	 */
	[[nodiscard]] TUK::USize GetEnemyCount() const noexcept;

	/**
	 * @brief 피격된 전투 액터의 표면에 그을음을 배치합니다.
	 * @param[in,out] target 피격된 플레이어 또는 적 액터
	 * @param[in] ray 피격을 일으킨 광선
	 */
	void AddImpactScorch(TUK::Actor* target, const TUK::Ray& ray);

protected:
	/**
	 * @brief 해당 스테이지에 들어갈 때 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnEnter(TUK::SystemContext& context) final;

	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnLateUpdate(TUK::SystemContext& context) final;

	/**
	 * @brief 해당 스테이지를 벗어날 때 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnExit(TUK::SystemContext& context) final;

	/**
	 * @brief 해당 스테이지에서 지형에 자국을 추가할 컴포넌트를 반환합니다.
	 * @return 사용 가능한 지형 데칼 컴포넌트, 없으면 널 값
	 */
	[[nodiscard]] TerrainDecalRenderer* GetTerrainDecalRenderer() noexcept;

	/**
	 * @brief 스테이지별 환경과 플레이어 및 적을 배치합니다.
	 * @param[in,out] context 스테이지 초기화에 사용할 시스템 컨텍스트
	 * @param[in,out] assets 스테이지 에셋을 불러올 서브시스템
	 * @return 시작 시 배치한 적의 수
	 */
	[[nodiscard]] virtual TUK::USize CreateLevel(TUK::SystemContext& context, TUK::AssetSubsystem* assets) = 0;

	/**
	 * @brief 해당 프레임의 일반 갱신 뒤 스테이지 전용 상태를 반영할 때 호출됩니다.
	 */
	virtual void OnLevelLateUpdate();

	/**
	 * @brief 스테이지 퇴장 시 전용 상태와 리소스를 정리할 때 호출됩니다.
	 */
	virtual void OnLevelExit() noexcept;

	/**
	 * @brief 지정한 지형 에셋과 머티리얼을 사용해 지형과 충돌체를 생성합니다.
	 * @param[in,out] assets 에셋을 불러올 서브시스템
	 * @param[in] terrainPath 지형 에셋 경로
	 * @param[in] materialPath 지형 머티리얼 경로
	 * @return 생성한 지형 컴포넌트
	 */
	[[nodiscard]] TUK::Terrain* CreateTerrain(
		TUK::AssetSubsystem*         assets,
		const std::filesystem::path& terrainPath,
		const std::filesystem::path& materialPath);

	/**
	 * @brief 플레이어의 수평 시작점인 원점에서 지표면 위치를 반환합니다.
	 * @param[in] terrain 높이를 조회할 지형, 널 값이면 높이 0
	 * @return X와 Z가 0인 지표면 위치
	 */
	[[nodiscard]] static TUK::Vector3D<TUK::F32> GetPlayerGroundSpawn(const TUK::Terrain* terrain) noexcept;

	/**
	 * @brief 플레이어 추적 카메라를 배치하고 커서 이동 범위를 설정합니다.
	 * @param[in,out] context 입력 및 디스플레이에 접근할 시스템 컨텍스트
	 * @param[in] height 카메라의 시작 높이
	 * @return 생성한 카메라 컨트롤러
	 */
	[[nodiscard]] PlayerCameraController* CreatePlayerCamera(TUK::SystemContext& context, TUK::F32 height);

	/**
	 * @brief 지정한 큐브맵으로 스카이박스를 생성합니다.
	 * @param[in,out] assets 에셋을 불러올 서브시스템
	 * @param[in] name 스카이박스 액터 이름
	 * @param[in] cubemapPath 큐브맵 에셋 경로
	 */
	void CreateSkybox(TUK::AssetSubsystem* assets, std::string_view name, const std::filesystem::path& cubemapPath);

	/**
	 * @brief 스테이지의 방향광을 생성하고 직접광과 주변광을 설정합니다.
	 * @param[in] height 방향광 액터의 높이
	 * @param[in] angles 방향광의 오일러 각도
	 * @param[in] color 직접광 색상
	 * @param[in] intensity 직접광 세기
	 * @param[in] ambientColor 주변광 색상
	 */
	void CreateDirectionalLight(
		TUK::F32                        height,
		const TUK::Vector3D<TUK::F32>&  angles,
		const TUK::ColorRGBA<TUK::F32>& color,
		TUK::F32                        intensity,
		const TUK::ColorRGBA<TUK::F32>& ambientColor);

	/**
	 * @brief 적의 배치 칸을 기준으로 지형 위의 시작 위치를 구합니다.
	 * @param[in] terrain 높이와 배치 범위를 조회할 지형
	 * @param[in] index 적의 배치 순서
	 * @param[in] spawnCount 배치할 적의 총수
	 * @param[in] altitude 지표면에서 띄울 높이
	 * @return 적의 시작 위치
	 * @pre 배치 순서는 0 이상이며 총수보다 작아야 합니다.
	 */
	[[nodiscard]] static TUK::Vector3D<TUK::F32> GetEnemySpawnPosition(
		const TUK::Terrain* terrain,
		TUK::I32            index,
		TUK::I32            spawnCount,
		TUK::F32            altitude);

	/**
	 * @brief 지정한 HUD 행에 텍스트를 표시합니다.
	 * @param[in] context 디스플레이에 접근할 시스템 컨텍스트
	 * @param[in,out] assets HUD 에셋을 불러올 서브시스템
	 * @param[in] row 위에서부터 0으로 시작하는 행 번호
	 * @param[in] name 텍스트 액터 이름
	 * @param[in] text 처음 표시할 문자열
	 * @return 생성한 텍스트 뷰
	 * @retval nullptr 디스플레이가 없어 생성할 수 없는 경우
	 */
	[[nodiscard]] TUK::TextView* CreateHudTextView(
		const TUK::SystemContext& context,
		TUK::AssetSubsystem*      assets,
		TUK::USize                row,
		std::string_view          name,
		std::string               text);

private:
	/**
	 * @brief 플레이어 체력과 남은 적의 수를 표시할 HUD를 생성합니다.
	 * @param[in] context 디스플레이에 접근할 시스템 컨텍스트
	 * @param[in,out] assets HUD 에셋을 불러올 서브시스템
	 */
	void CreateHud(const TUK::SystemContext& context, TUK::AssetSubsystem* assets);

	/**
	 * @brief 전투 액터의 컴포넌트 구성 완료 이벤트를 구독합니다.
	 */
	void ObserveCombatActors();

	/**
	 * @brief 해당 전투 액터의 체력과 사망 이벤트를 HUD 및 스테이지 상태와 연결합니다.
	 * @param[in,out] actor 체력 컴포넌트의 구성이 완료된 액터
	 */
	void BindHealthEvents(TUK::Actor* actor);

	/**
	 * @brief 플레이어 사망을 기록하고 카메라 추적을 해제합니다.
	 */
	void OnPlayerDead();

	/**
	 * @brief 파괴 위치 바로 아래의 지형에 그을음 자국을 남깁니다.
	 * @param[in] position 객체가 파괴된 월드 위치
	 */
	void LeaveDestructionScorch(const TUK::Vector3D<TUK::F32>& position);

	/**
	 * @brief 지정한 위치에 단발성 파편 파티클을 배치합니다.
	 * @param[in] position 파편을 방출할 월드 위치
	 */
	void SpawnEnemyDebris(const TUK::Vector3D<TUK::F32>& position);

	/**
	 * @brief 파괴된 적의 위치에서 폭발을 재생하고 남은 적 수를 갱신합니다.
	 * @param[in,out] actor 파괴할 적 액터
	 */
	void OnEnemyDead(TUK::Actor* actor);

	/**
	 * @brief 해당 스테이지에 남아 있는 적의 수.
	 */
	TUK::USize enemyCount = 0;

	/**
	 * @brief 해당 스테이지 시작 시 배치한 적의 총수.
	 */
	TUK::USize totalEnemyCount = 0;

	/**
	 * @brief 결과 화면으로 전환하기 전에 재생 종료를 기다릴 폭발 수.
	 */
	TUK::USize activeEnemyExplosions = 0;

	/**
	 * @brief 해당 스테이지에서 플레이어가 사망했는지 여부.
	 */
	bool hasPlayerDied = false;

	/**
	 * @brief 해당 스테이지의 결과 화면 전환이 예약되었는지 여부.
	 */
	bool isGameOver = false;

	/**
	 * @brief 폭발 재생이 끝난 뒤 표시할 결과 월드.
	 */
	TUK::WorldBase* resultWorld = nullptr;

	/**
	 * @brief 해당 스테이지의 피격 자국을 그리는 공용 파이프라인.
	 */
	std::optional<TUK::GPUGraphicsPipeline> impactScorchPipeline;

	/**
	 * @brief 피격 자국에 사용하는 그을음 텍스처.
	 */
	const TUK::TextureAsset* impactScorchTexture = nullptr;

	/**
	 * @brief 플레이어 체력을 표시하는 텍스트 뷰.
	 */
	TUK::TextView* hpTextView = nullptr;

	/**
	 * @brief 남은 적의 수를 표시하는 텍스트 뷰.
	 */
	TUK::TextView* leftTextView = nullptr;

	/**
	 * @brief 메뉴 복귀 입력 콜백을 해제할 때 사용하는 식별자.
	 */
	TUK::InputAction::ActionCallback::ListenerId cancelListenerId = -1;
};

inline TUK::USize World_LevelBase::GetEnemyCount() const noexcept
{
	return enemyCount;
}
