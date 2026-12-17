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

#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerJetController.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

using namespace TUK;

USize World_LevelGrass::CreateLevel(SystemContext& context, AssetSubsystem* assets)
{
	constexpr I32   ENEMY_JET_COUNT = 10;
	constexpr USize BUILDING_COUNT = 120;
	constexpr F32   FLIGHT_ALTITUDE = 30.0f;
	constexpr USize FIRE_COOLDOWN_HUD_ROW = 0;
	constexpr USize RELOAD_HUD_ROW = 1;

	const Terrain* terrain = CreateTerrain(
		assets,
		"Content/Terrains/RetroTerrain_LevelJet.tukterrain",
		"Content/Materials/RetroGrasslandTessellated.tukmat");
	const Vector3D<F32>     groundSpawn = GetPlayerGroundSpawn(terrain);
	PlayerCameraController* cameraController = CreatePlayerCamera(context, groundSpawn.GetY() + FLIGHT_ALTITUDE);
	cameraController->SetFirstPersonOffset(Vector3D<F32>(0.0f, 0.38f, 4.05f));

	CreateSkybox(assets, "Skybox Night", "Content/Cubemaps/RetroNightSky.dds");
	CreateSkybox(assets, "Skybox Cloud", "Content/Cubemaps/RetroCloudLayer.dds");
	CreateDirectionalLight(
		groundSpawn.GetY() + 200.0f,
		{ 65.0f, 135.0f, 0.0f },
		{ 0.65f, 0.78f, 1.0f, 1.0f },
		0.8f,
		{ 0.08f, 0.10f, 0.16f, 1.0f });

	const ModelAsset* playerModel =
		assets->LoadAsset<ModelAsset>("Content/Models/RetroPlayerHeli.tukmodel");
	PlayerJet* playerJet = Instantiate<PlayerJet>(playerModel);
	ASSERT_FMT(playerJet, "플레이어 헬기 모델을 생성하지 못했습니다.");

	playerJet->GetTransform()->SetLocalPosition(groundSpawn + Vector3D<F32>(0.0f, FLIGHT_ALTITUDE, 0.0f));
	playerJet->SetCameraController(cameraController);

	HudGauge* fireCooldownGauge = CreateHudGauge(
		context,
		assets,
		FIRE_COOLDOWN_HUD_ROW,
		"Fire Cooldown Gauge",
		ColorRGBA<F32>(0.88f, 0.42f, 0.08f, 0.95f),
		"CHAMBERING...");
	HudGauge* reloadGauge = CreateHudGauge(
		context,
		assets,
		RELOAD_HUD_ROW,
		"Reload Gauge",
		ColorRGBA<F32>(0.16f, 0.42f, 0.84f, 0.95f),
		"RELOADING...");
	if (fireCooldownGauge || reloadGauge)
	{
		playerJet->OnComponentsReady().AddListener(
			[fireCooldownGauge, reloadGauge](Character* actor)
			{
				PlayerJetController* playerController = actor->GetComponent<PlayerJetController>();
				ASSERT_FMT(playerController, "플레이어 헬기 제어 컴포넌트를 찾을 수 없습니다.");

				if (fireCooldownGauge)
				{
					const F32 fireInterval = playerController->GetFireInterval();
					playerController->OnFireCooldownChanged().AddListener(
						[fireCooldownGauge, fireInterval](F32 remainingSeconds)
						{
							fireCooldownGauge->Update(remainingSeconds, fireInterval);
						});
				}

				if (reloadGauge)
				{
					const F32 reloadDuration = playerController->GetReloadDuration();
					playerController->OnReloadTimeChanged().AddListener(
						[reloadGauge, reloadDuration](F32 remainingSeconds)
						{
							reloadGauge->Update(remainingSeconds, reloadDuration);
						});
				}
			});
	}

	const ModelAsset* enemyModel =
		assets->LoadAsset<ModelAsset>("Content/Models/RetroEnemyHeli.tukmodel");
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

	PopulateBuildings(assets, terrain, enemyPositions, BUILDING_COUNT);
	return ENEMY_JET_COUNT;
}

std::string_view World_LevelGrass::GetEnemyUnitPluralName() const noexcept
{
	return "aircraft";
}
