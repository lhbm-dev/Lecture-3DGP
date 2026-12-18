/**
 * @file
 * @brief 제트 스테이지의 전투기 배치를 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelGrass.hpp"

#include <array>
#include <format>

#include "../Actors/EnemyJet.hpp"
#include "../Actors/PlayerJet.hpp"
#include "../Actors/SkyboxActor.hpp"

#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerJetController.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

using namespace TUK;

USize World_LevelGrass::CreateLevel(const SystemContext& context)
{
	constexpr USize BUILDING_COUNT = 120;

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	const Terrain* terrain = CreateTerrain(
		assets,
		"Content/Terrains/RetroTerrain_LevelJet.tukterrain",
		"Content/Materials/RetroGrasslandTessellated.tukmat");
	const Vector3D<F32>     groundSpawn = GetPlayerGroundSpawn(terrain);
	PlayerCameraController* cameraController = CreatePlayerCamera(groundSpawn.GetY() + FLIGHT_ALTITUDE);
	cameraController->SetFirstPersonOffset(Vector3D<F32>(0.0f, 0.38f, 4.05f));

	CreateEnvironment(groundSpawn);
	PlayerJet* playerJet = SpawnPlayer(assets, groundSpawn + Vector3D<F32>(0.0f, FLIGHT_ALTITUDE, 0.0f), cameraController);
	CreateWeaponGauges<PlayerJetController>(context, assets, playerJet, "CHAMBERING...");

	const auto enemyPositions = SpawnEnemies(assets, terrain);
	PopulateBuildings(assets, terrain, enemyPositions, BUILDING_COUNT);
	return ENEMY_JET_COUNT;
}

void World_LevelGrass::CreateEnvironment(const Vector3D<F32>& orbitCenter)
{
	CreateSkybox("Skybox Day", "Content/Cubemaps/RetroDaySky.dds");
	SkyboxActor* transitionSky = CreateSkybox("Skybox Night", "Content/Cubemaps/RetroNightSky.dds");
	SkyboxActor* celestial = CreateSkybox("Skybox Moon", "Content/Cubemaps/RetroMoon.dds");
	CreateSkybox("Skybox Cloud", "Content/Cubemaps/RetroCloudLayer.dds");

	CreateCelestialEnvironment(
		celestial,
		transitionSky->GetSkyboxRenderer(),
		SkyboxActor::MOON_DIRECTION,
		orbitCenter,
		200.0f,
		{ 0.65f, 0.78f, 1.0f, 1.0f },
		0.8f,
		{ 0.08f, 0.10f, 0.16f, 1.0f });
}

PlayerJet* World_LevelGrass::SpawnPlayer(
	AssetSubsystem* assets,
	const Vector3D<F32>& position,
	PlayerCameraController* cameraController)
{
	const ModelAsset* playerModel =
		assets->LoadAsset<ModelAsset>("Content/Models/RetroPlayerHeli.tukmodel");
	ASSERT_FMT(playerModel, "플레이어 헬기 모델을 불러오지 못했습니다: Content/Models/RetroPlayerHeli.tukmodel");

	PlayerJet* playerJet = Instantiate<PlayerJet>(playerModel);
	ASSERT_FMT(playerJet, "플레이어 헬기 모델을 생성하지 못했습니다.");

	playerJet->GetTransform()->SetLocalPosition(position);
	playerJet->SetCameraController(cameraController);
	return playerJet;
}

std::array<Vector3D<F32>, World_LevelGrass::ENEMY_JET_COUNT> World_LevelGrass::SpawnEnemies(
	AssetSubsystem* assets,
	const Terrain* terrain)
{
	const ModelAsset* enemyModel =
		assets->LoadAsset<ModelAsset>("Content/Models/RetroEnemyHeli.tukmodel");
	ASSERT_FMT(enemyModel, "적 헬기 모델을 불러오지 못했습니다: Content/Models/RetroEnemyHeli.tukmodel");

	std::array<Vector3D<F32>, ENEMY_JET_COUNT> enemyPositions{};
	for (I32 index = 0; index < ENEMY_JET_COUNT; ++index)
	{
		const Vector3D<F32> spawnPosition = GetEnemySpawnPosition(terrain, index, ENEMY_JET_COUNT, FLIGHT_ALTITUDE);
		enemyPositions[static_cast<USize>(index)] = spawnPosition;

		EnemyJet* enemyJet = Instantiate<EnemyJet>(enemyModel);
		ASSERT_FMT(enemyJet, "적군 모델을 생성하지 못했습니다.");

		enemyJet->SetName(std::format("Enemy Jet {}", index + 1));
		enemyJet->GetTransform()->SetLocalPosition(spawnPosition);
	}

	return enemyPositions;
}

std::string_view World_LevelGrass::GetEnemyUnitPluralName() const noexcept
{
	return "aircraft";
}
