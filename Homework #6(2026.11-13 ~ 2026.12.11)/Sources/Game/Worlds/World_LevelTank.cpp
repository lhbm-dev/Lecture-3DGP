/**
 * @file
 * @brief 전차 스테이지의 전차와 지형 배치를 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelTank.hpp"

#include <array>
#include <cmath>
#include <format>
#include <span>

#include "../Actors/EnemyTank.hpp"
#include "../Actors/PlayerTank.hpp"

#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerTankController.hpp"
#include "../Components/TerrainDecalRenderer.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

using namespace TUK;

namespace
{
	constexpr I32   ENEMY_TANK_COUNT = 10;
	constexpr USize RELOAD_HUD_ROW = 2;

	/**
	 * @brief 플레이어 전차를 생성하고 시작 위치와 추적 카메라를 지정합니다.
	 * @param[in,out] world 전차를 배치할 월드
	 * @param[in,out] assets 모델을 불러올 에셋 서브시스템
	 * @param[in] spawnPosition 전차 시작 위치
	 * @param[in,out] cameraController 플레이어를 추적할 카메라 컨트롤러
	 * @return 생성한 플레이어 전차
	 */
	[[nodiscard]] PlayerTank* SpawnPlayerTank(
		WorldBase&              world,
		AssetSubsystem*         assets,
		const Vector3D<F32>&    spawnPosition,
		PlayerCameraController* cameraController)
	{
		const ModelAsset* playerModel = assets->LoadAsset<ModelAsset>("Content/Models/E_50.tukmodel");
		PlayerTank*       playerTank = world.Instantiate<PlayerTank>(playerModel);
		ASSERT_FMT(playerTank, "플레이어 전차 모델을 생성하지 못했습니다.");

		playerTank->GetTransform()->SetLocalPosition(spawnPosition);
		playerTank->SetCameraController(cameraController);

		return playerTank;
	}

	/**
	 * @brief 적 전차 편대를 지형 위에 분산 배치합니다.
	 * @param[in,out] world 적 전차를 배치할 월드
	 * @param[in,out] assets 모델을 불러올 에셋 서브시스템
	 * @param[in] spawnPositions 각 적 전차의 시작 위치 목록
	 */
	void SpawnEnemyTanks(WorldBase& world, AssetSubsystem* assets, std::span<const Vector3D<F32>> spawnPositions)
	{
		const ModelAsset* enemyModel = assets->LoadAsset<ModelAsset>("Content/Models/T_34_76(1942).tukmodel");

		for (USize index = 0; index < spawnPositions.size(); ++index)
		{
			EnemyTank* enemyTank = world.Instantiate<EnemyTank>(enemyModel);
			ASSERT_FMT(enemyTank, "적군 모델을 생성하지 못했습니다.");

			enemyTank->SetName(std::format("Enemy Tank {}", index + 1));
			enemyTank->GetTransform()->SetLocalPosition(spawnPositions[index]);
		}
	}
}

USize World_LevelTank::CreateLevel(SystemContext& context, AssetSubsystem* assets)
{
	const Terrain* terrain = CreateTerrain(
		assets,
		"Content/Terrains/RetroTerrain/RetroTerrain_LevelTank.tukterrain",
		"Content/Materials/RetroTerrain/RetroRockyGroundTessellated.tukmat");
	const Vector3D<F32>     groundSpawn = GetPlayerGroundSpawn(terrain);
	PlayerCameraController* cameraController = CreatePlayerCamera(context, groundSpawn.GetY() + 3.0f);
	cameraController->SetFirstPersonOffset(Vector3D<F32>(0.0f, 3.3f, 0.5f));

	CreateSkybox(assets, "Skybox Day", "Content/Cubemaps/Atmospheric Sky/Atmospheric Day.dds");
	CreateDirectionalLight(
		groundSpawn.GetY() + 100.0f,
		{ 55.0f, -45.0f, 0.0f },
		{ 1.0f, 0.98f, 0.92f, 1.0f },
		1.2f,
		{ 0.18f, 0.20f, 0.24f, 1.0f });

	PlayerTank* playerTank = SpawnPlayerTank(*this, assets, groundSpawn, cameraController);
	if (TextView* reloadHud = CreateHudTextView(context, assets, RELOAD_HUD_ROW, "Reload Text", "RELOAD: READY"))
	{
		playerTank->OnComponentsReady().AddListener(
			[reloadHud](CombatActor* actor)
			{
				PlayerTankController* playerController = actor->GetComponent<PlayerTankController>();
				ASSERT_FMT(playerController, "플레이어 전차 제어 컴포넌트를 찾을 수 없습니다.");

				playerController->OnReloadTimeChanged().AddListener(
					[reloadHud, previousTenths = 0](F32 remainingSeconds) mutable
					{
						constexpr F32 TENTHS_PER_SECOND = 10.0f;
						const I32     remainingTenths = static_cast<I32>(std::ceil(remainingSeconds * TENTHS_PER_SECOND));
						if (remainingTenths == previousTenths)
						{
							return;
						}

						previousTenths = remainingTenths;
						reloadHud->SetText(
							remainingTenths == 0
								? "RELOAD: READY"
								: std::format("RELOAD: {:.1f}s", static_cast<F32>(remainingTenths) / TENTHS_PER_SECOND));
					});
			});
	}

	std::array<Vector3D<F32>, ENEMY_TANK_COUNT> enemyPositions{};
	for (I32 index = 0; index < ENEMY_TANK_COUNT; ++index)
	{
		enemyPositions[static_cast<USize>(index)] = GetEnemySpawnPosition(terrain, index, ENEMY_TANK_COUNT, 0.0f);
	}

	SpawnEnemyTanks(*this, assets, enemyPositions);

	Vector3D<F32> emitterPosition(2.5f, groundSpawn.GetY(), 6.0f);
	if (terrain && terrain->IsValid())
	{
		emitterPosition.SetY(terrain->SampleHeightAtWorldPosition(emitterPosition));
	}

	Actor* emitter = Instantiate(emitterPosition + Vector3D<F32>(0.0f, 0.25f, 0.0f));
	emitter->SetName("Particle Fountain");
	emitter->AddComponent<ParticleRenderer>();

	return ENEMY_TANK_COUNT;
}

void World_LevelTank::OnLevelLateUpdate()
{
	TerrainDecalRenderer* decals = GetTerrainDecalRenderer();
	if (!decals)
	{
		return;
	}

	const Actor*                player = FindActorByTag("Player");
	const PlayerTankController* controller = player ? player->GetComponent<PlayerTankController>() : nullptr;
	if (!controller || !player->IsEnabled() || !controller->IsEnabled())
	{
		treadPaths = {};
		return;
	}

	const Transform*    transform = player->GetTransform();
	const Vector3D<F32> position = transform->GetWorldPosition();
	Vector3D<F32>       forward = transform->GetWorldRotation() * Vector3D<F32>::GetForward();
	forward.SetY(0.0f);
	const Vector3D<F32> right = Vector3D<F32>::Cross(Vector3D<F32>::GetUp(), forward).GetNormalized();

	for (USize side = 0; side < treadPaths.size(); ++side)
	{
		const TankControllerBase::TreadFootprint footprint = controller->GetTreadFootprint(side);
		if (footprint.width <= 0.01f)
		{
			continue;
		}

		const Vector3D<F32> contact = position + right * footprint.lateralOffset;
		UpdateTreadPath(treadPaths[side], contact, footprint.width, *decals);
	}
}

void World_LevelTank::OnLevelExit() noexcept
{
	treadPaths = {};
}

void World_LevelTank::UpdateTreadPath(
	TreadPath&            path,
	const Vector3D<F32>&  contact,
	F32                   width,
	TerrainDecalRenderer& decals)
{
	constexpr F32 LENGTH_TO_WIDTH = 2.0f;
	constexpr F32 SPACING_FACTOR = 0.9f;
	const F32     LENGTH = width * LENGTH_TO_WIDTH;
	const F32     SPACING = LENGTH * SPACING_FACTOR;
	if (!path.previousContact)
	{
		path.previousContact = contact;
		path.distanceToNext = SPACING * 0.5f;
		return;
	}

	const Vector3D<F32> start = *path.previousContact;
	Vector3D<F32>       delta = contact - start;
	delta.SetY(0.0f);
	const F32 DISTANCE = delta.GetLength();
	if (DISTANCE < 0.0001f)
	{
		return;
	}

	const Vector3D<F32> direction = delta / DISTANCE;
	for (; path.distanceToNext <= DISTANCE; path.distanceToNext += SPACING)
	{
		decals.AddTreadMark(start + direction * path.distanceToNext, direction, width, LENGTH);
	}

	path.distanceToNext -= DISTANCE;
	path.previousContact = contact;
}
