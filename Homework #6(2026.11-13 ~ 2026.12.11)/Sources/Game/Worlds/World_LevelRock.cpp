/**
 * @file
 * @brief 전차 스테이지의 전차와 지형 배치를 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelRock.hpp"

#include <algorithm>
#include <array>
#include <format>

#include "../Actors/EnemyTank.hpp"
#include "../Actors/PlayerTank.hpp"

#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerTankController.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

USize World_LevelRock::CreateLevel(SystemContext& context, AssetSubsystem* assets)
{
	constexpr I32   ENEMY_TANK_COUNT = 10;
	constexpr USize BUILDING_COUNT = 120;
	constexpr USize FIRE_COOLDOWN_HUD_ROW = 0;
	constexpr USize RELOAD_HUD_ROW = 1;

	const Terrain* terrain = CreateTerrain(
		assets,
		"Content/Terrains/RetroTerrain_LevelTank.tukterrain",
		"Content/Materials/RetroRockyGroundTessellated.tukmat");
	const Vector3D<F32>     groundSpawn = GetPlayerGroundSpawn(terrain);
	PlayerCameraController* cameraController = CreatePlayerCamera(context, groundSpawn.GetY() + 3.0f);
	cameraController->SetFirstPersonOffset(Vector3D<F32>(0.0f, 3.3f, 0.5f));

	CreateSkybox(assets, "Skybox Day", "Content/Cubemaps/RetroDaySky.dds");
	CreateSkybox(assets, "Skybox Cloud", "Content/Cubemaps/RetroCloudLayer.dds");
	CreateDirectionalLight(
		groundSpawn.GetY() + 100.0f,
		{ 55.0f, -45.0f, 0.0f },
		{ 1.0f, 0.98f, 0.92f, 1.0f },
		1.2f,
		{ 0.18f, 0.20f, 0.24f, 1.0f });

	const ModelAsset* playerModel =
		assets->LoadAsset<ModelAsset>("Content/Models/RetroPlayerTank.tukmodel");
	PlayerTank* playerTank = Instantiate<PlayerTank>(playerModel);
	ASSERT_FMT(playerTank, "플레이어 전차 모델을 생성하지 못했습니다.");

	playerTank->GetTransform()->SetLocalPosition(groundSpawn);
	playerTank->SetCameraController(cameraController);

	HudGauge* fireCooldownGauge = CreateHudGauge(
		context,
		assets,
		FIRE_COOLDOWN_HUD_ROW,
		"Fire Cooldown Gauge",
		ColorRGBA<F32>(0.88f, 0.42f, 0.08f, 0.95f),
		"COOLDOWN...");
	HudGauge* reloadGauge = CreateHudGauge(
		context,
		assets,
		RELOAD_HUD_ROW,
		"Reload Gauge",
		ColorRGBA<F32>(0.16f, 0.42f, 0.84f, 0.95f),
		"RELOADING...");
	if (fireCooldownGauge || reloadGauge)
	{
		playerTank->OnComponentsReady().AddListener(
			[fireCooldownGauge, reloadGauge](Character* actor)
			{
				PlayerTankController* playerController = actor->GetComponent<PlayerTankController>();
				ASSERT_FMT(playerController, "플레이어 전차 제어 컴포넌트를 찾을 수 없습니다.");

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
		assets->LoadAsset<ModelAsset>("Content/Models/RetroEnemyTank.tukmodel");
	std::array<Vector3D<F32>, ENEMY_TANK_COUNT> enemyPositions{};
	for (I32 index = 0; index < ENEMY_TANK_COUNT; ++index)
	{
		const Vector3D<F32> spawnPosition = GetEnemySpawnPosition(terrain, index, ENEMY_TANK_COUNT, 0.0f);
		enemyPositions[static_cast<USize>(index)] = spawnPosition;

		EnemyTank* enemyTank = Instantiate<EnemyTank>(enemyModel);
		ASSERT_FMT(enemyTank, "적군 모델을 생성하지 못했습니다.");

		enemyTank->SetName(std::format("Enemy Tank {}", index + 1));
		enemyTank->GetTransform()->SetLocalPosition(spawnPosition);
	}

	PopulateBuildings(assets, terrain, enemyPositions, BUILDING_COUNT);
	PopulateFortressWall(assets, terrain);
	return ENEMY_TANK_COUNT;
}

std::string_view World_LevelRock::GetEnemyUnitPluralName() const noexcept
{
	return "mechs";
}

F32 World_LevelRock::SampleTowerHeight(const Terrain* terrain, F32 x, F32 z, F32 sampleRadius) const noexcept
{
	F32 height = terrain->SampleHeightAtWorldPosition(Vector3D<F32>(x, 0.0f, z));
	height = std::max(height, terrain->SampleHeightAtWorldPosition(Vector3D<F32>(x + sampleRadius, 0.0f, z)));
	height = std::max(height, terrain->SampleHeightAtWorldPosition(Vector3D<F32>(x - sampleRadius, 0.0f, z)));
	height = std::max(height, terrain->SampleHeightAtWorldPosition(Vector3D<F32>(x, 0.0f, z + sampleRadius)));
	height = std::max(height, terrain->SampleHeightAtWorldPosition(Vector3D<F32>(x, 0.0f, z - sampleRadius)));
	return height;
}

void World_LevelRock::AttachHierarchyLODs(
	Transform*       node,
	const MeshAsset* lod1,
	const MeshAsset* lod2,
	F32              lod1Ratio,
	F32              lod2Ratio) const
{
	if (!node)
	{
		return;
	}

	if (MeshRenderer* renderer = node->GetOwner()->GetComponent<MeshRenderer>())
	{
		renderer->AddLODLevel(lod1, lod1Ratio);
		renderer->AddLODLevel(lod2, lod2Ratio);
	}

	for (Transform* child : node->GetChildren())
	{
		AttachHierarchyLODs(child, lod1, lod2, lod1Ratio, lod2Ratio);
	}
}

void World_LevelRock::SpawnFortressTower(
	const Terrain*    terrain,
	const ModelAsset* towerModel,
	const MeshAsset*  lod1,
	const MeshAsset*  lod2,
	F32               x,
	F32               z,
	USize             towerIndex)
{
	constexpr F32       TOWER_SAMPLE_RADIUS = 10.0f;
	constexpr F32       TOWER_LOD1_MAX_SCREEN_HEIGHT = 0.26f;
	constexpr F32       TOWER_LOD2_MAX_SCREEN_HEIGHT = 0.13f;
	const Vector3D<F32> towerColliderCenter(0.0f, 9.6f, 0.0f);
	const Vector3D<F32> towerColliderSize(22.0f, 91.2f, 22.0f);

	const F32 baseY = SampleTowerHeight(terrain, x, z, TOWER_SAMPLE_RADIUS);
	Actor*    tower = Instantiate(towerModel, Vector3D<F32>(x, baseY, z), Quaternion<F32>{});
	if (!tower)
	{
		return;
	}

	tower->SetName(std::format("Fortress Wall Tower {}", towerIndex));
	tower->SetTag("Building");
	tower->SetLayer(BUILDING_LAYER);
	AttachHierarchyLODs(tower->GetTransform(), lod1, lod2, TOWER_LOD1_MAX_SCREEN_HEIGHT, TOWER_LOD2_MAX_SCREEN_HEIGHT);

	BoxCollider* collider = tower->AddComponent<BoxCollider>();
	collider->SetCenter(towerColliderCenter);
	collider->SetSize(towerColliderSize);
}

void World_LevelRock::PopulateFortressWall(AssetSubsystem* assets, const Terrain* terrain)
{
	if (!assets || !terrain || !terrain->IsValid())
	{
		return;
	}

	const ModelAsset* wallModel = assets->LoadAsset<ModelAsset>("Content/Models/FortressWallSegment.tukmodel");
	const ModelAsset* towerModel = assets->LoadAsset<ModelAsset>("Content/Models/FortressWallTower.tukmodel");
	if (!wallModel || !towerModel)
	{
		return;
	}

	const MeshAsset* wallLod1Mesh = assets->LoadAsset<MeshAsset>("Content/Meshes/FortressWallSegment_LOD1.tukmesh");
	const MeshAsset* wallLod2Mesh = assets->LoadAsset<MeshAsset>("Content/Meshes/FortressWallSegment_LOD2.tukmesh");
	const MeshAsset* towerLod1Mesh = assets->LoadAsset<MeshAsset>("Content/Meshes/FortressWallTower_LOD1.tukmesh");
	const MeshAsset* towerLod2Mesh = assets->LoadAsset<MeshAsset>("Content/Meshes/FortressWallTower_LOD2.tukmesh");

	constexpr F32       SEGMENT_LENGTH = 48.0f;
	constexpr I32       SEGMENTS_PER_SIDE = 24;
	constexpr I32       TOWER_INTERVAL_SEGMENTS = 4;
	constexpr F32       HALF_EXTENT = static_cast<F32>(SEGMENTS_PER_SIDE) * SEGMENT_LENGTH * 0.5f;
	constexpr F32       WALL_LOD1_MAX_SCREEN_HEIGHT = 0.24f;
	constexpr F32       WALL_LOD2_MAX_SCREEN_HEIGHT = 0.12f;
	const Vector3D<F32> wallColliderCenter(0.0f, 3.6f, 0.0f);
	const Vector3D<F32> wallColliderSize(48.2f, 79.2f, 15.0f);

	const F32 maxAllowedExtent = std::min(terrain->GetLocalWidth(), terrain->GetLocalDepth()) * 0.49f;
	if (HALF_EXTENT >= maxAllowedExtent)
	{
		return;
	}

	const std::array<WallSide, 4> sides{
		WallSide{ .center = Vector3D<F32>(0.0f, 0.0f, HALF_EXTENT), .tangent = Vector3D<F32>(1.0f, 0.0f, 0.0f), .yawDegrees = 0.0f },
		WallSide{ .center = Vector3D<F32>(0.0f, 0.0f, -HALF_EXTENT), .tangent = Vector3D<F32>(-1.0f, 0.0f, 0.0f), .yawDegrees = 180.0f },
		WallSide{ .center = Vector3D<F32>(HALF_EXTENT, 0.0f, 0.0f), .tangent = Vector3D<F32>(0.0f, 0.0f, -1.0f), .yawDegrees = 90.0f },
		WallSide{ .center = Vector3D<F32>(-HALF_EXTENT, 0.0f, 0.0f), .tangent = Vector3D<F32>(0.0f, 0.0f, 1.0f), .yawDegrees = -90.0f }
	};

	USize wallIndex = 1;
	USize towerIndex = 1;
	for (const WallSide& side : sides)
	{
		const Quaternion<F32> wallRotation = Quaternion<F32>::Euler(0.0f, side.yawDegrees, 0.0f);
		for (I32 segment = 0; segment < SEGMENTS_PER_SIDE; ++segment)
		{
			const F32           offset = -HALF_EXTENT + (static_cast<F32>(segment) + 0.5f) * SEGMENT_LENGTH;
			const Vector3D<F32> positionXZ = side.center + side.tangent * offset;
			const Vector3D<F32> halfSpan = side.tangent * (SEGMENT_LENGTH * 0.5f);

			F32 baseY = terrain->SampleHeightAtWorldPosition(positionXZ);
			baseY = std::max(baseY, terrain->SampleHeightAtWorldPosition(positionXZ - halfSpan));
			baseY = std::max(baseY, terrain->SampleHeightAtWorldPosition(positionXZ + halfSpan));

			const Vector3D<F32> worldPosition(positionXZ.GetX(), baseY, positionXZ.GetZ());
			if (Actor* wall = Instantiate(wallModel, worldPosition, wallRotation))
			{
				wall->SetName(std::format("Fortress Wall {}", wallIndex++));
				wall->SetTag("Building");
				wall->SetLayer(BUILDING_LAYER);
				AttachHierarchyLODs(
					wall->GetTransform(),
					wallLod1Mesh,
					wallLod2Mesh,
					WALL_LOD1_MAX_SCREEN_HEIGHT,
					WALL_LOD2_MAX_SCREEN_HEIGHT);

				BoxCollider* collider = wall->AddComponent<BoxCollider>();
				collider->SetCenter(wallColliderCenter);
				collider->SetSize(wallColliderSize);
			}
		}

		for (I32 segment = TOWER_INTERVAL_SEGMENTS; segment < SEGMENTS_PER_SIDE; segment += TOWER_INTERVAL_SEGMENTS)
		{
			const F32           offset = -HALF_EXTENT + static_cast<F32>(segment) * SEGMENT_LENGTH;
			const Vector3D<F32> towerXZ = side.center + side.tangent * offset;
			SpawnFortressTower(terrain, towerModel, towerLod1Mesh, towerLod2Mesh, towerXZ.GetX(), towerXZ.GetZ(), towerIndex++);
		}
	}

	const std::array<Vector2D<F32>, 4> corners{
		Vector2D<F32>{ -HALF_EXTENT, -HALF_EXTENT },
		Vector2D<F32>{ HALF_EXTENT, -HALF_EXTENT },
		Vector2D<F32>{ HALF_EXTENT, HALF_EXTENT },
		Vector2D<F32>{ -HALF_EXTENT, HALF_EXTENT }
	};
	for (const Vector2D<F32>& corner : corners)
	{
		SpawnFortressTower(terrain, towerModel, towerLod1Mesh, towerLod2Mesh, corner.GetX(), corner.GetY(), towerIndex++);
	}
}
