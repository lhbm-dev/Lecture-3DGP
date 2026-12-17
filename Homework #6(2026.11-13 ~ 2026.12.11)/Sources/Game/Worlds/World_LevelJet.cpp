/**
 * @file
 * @brief 제트 스테이지의 전투기 배치를 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelJet.hpp"

#include <array>
#include <format>
#include <span>

#include "../Actors/EnemyJet.hpp"
#include "../Actors/PlayerJet.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"

using namespace TUK;

namespace
{
	constexpr I32 ENEMY_JET_COUNT = 10;
	constexpr F32 FLIGHT_ALTITUDE = 30.0f;

	/**
	 * @brief 플레이어 제트기를 생성하고 시작 위치와 추적 카메라를 지정합니다.
	 * @param[in,out] world 제트기를 배치할 월드
	 * @param[in,out] assets 모델을 불러올 에셋 서브시스템
	 * @param[in] spawnPosition 제트기 시작 위치
	 * @param[in,out] cameraController 플레이어를 추적할 카메라 컨트롤러
	 */
	void SpawnPlayerJet(
		WorldBase&              world,
		AssetSubsystem*         assets,
		const Vector3D<F32>&    spawnPosition,
		PlayerCameraController* cameraController)
	{
		const ModelAsset* playerModel = assets->LoadAsset<ModelAsset>("Content/Models/StarSparrow1.tukmodel");
		PlayerJet*        playerJet = world.Instantiate<PlayerJet>(playerModel);
		ASSERT_FMT(playerJet, "플레이어 제트 모델을 생성하지 못했습니다.");

		playerJet->GetTransform()->SetLocalPosition(spawnPosition);
		playerJet->SetCameraController(cameraController);
	}

	/**
	 * @brief 적 제트기 편대를 상공에 분산 배치합니다.
	 * @param[in,out] world 적 제트기를 배치할 월드
	 * @param[in,out] assets 모델을 불러올 에셋 서브시스템
	 * @param[in] spawnPositions 각 적 제트기의 시작 위치 목록
	 */
	void SpawnEnemyJets(WorldBase& world, AssetSubsystem* assets, std::span<const Vector3D<F32>> spawnPositions)
	{
		const ModelAsset* enemyModel = assets->LoadAsset<ModelAsset>("Content/Models/StarSparrow40.tukmodel");

		for (USize index = 0; index < spawnPositions.size(); ++index)
		{
			EnemyJet* enemyJet = world.Instantiate<EnemyJet>(enemyModel);
			ASSERT_FMT(enemyJet, "적군 모델을 생성하지 못했습니다.");

			enemyJet->SetName(std::format("Enemy Jet {}", index + 1));
			enemyJet->GetTransform()->SetLocalPosition(spawnPositions[index]);
		}
	}
}

USize World_LevelJet::CreateLevel(SystemContext& context, AssetSubsystem* assets)
{
	const Terrain* terrain =
		CreateTerrain(
			assets,
			"Content/Terrains/RetroTerrain/RetroTerrain_LevelJet.tukterrain",
			"Content/Materials/RetroTerrain/RetroGrasslandTessellated.tukmat");
	const Vector3D<F32>     groundSpawn = GetPlayerGroundSpawn(terrain);
	PlayerCameraController* cameraController = CreatePlayerCamera(context, groundSpawn.GetY() + FLIGHT_ALTITUDE);

	CreateSkybox(assets, "Skybox Night", "Content/Cubemaps/Atmospheric Sky/Atmospheric Night.dds");
	CreateDirectionalLight(
		groundSpawn.GetY() + 200.0f,
		{ 65.0f, 135.0f, 0.0f },
		{ 0.65f, 0.78f, 1.0f, 1.0f },
		0.8f,
		{ 0.08f, 0.10f, 0.16f, 1.0f });

	SpawnPlayerJet(*this, assets, groundSpawn + Vector3D<F32>(0.0f, FLIGHT_ALTITUDE, 0.0f), cameraController);

	std::array<Vector3D<F32>, ENEMY_JET_COUNT> enemyPositions{};
	for (I32 index = 0; index < ENEMY_JET_COUNT; ++index)
	{
		enemyPositions[static_cast<USize>(index)] =
			GetEnemySpawnPosition(terrain, index, ENEMY_JET_COUNT, FLIGHT_ALTITUDE);
	}

	SpawnEnemyJets(*this, assets, enemyPositions);
	return ENEMY_JET_COUNT;
}
