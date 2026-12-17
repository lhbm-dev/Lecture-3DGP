/**
 * @file
 * @brief 전차 스테이지의 전차와 지형 배치를 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelRock.hpp"

#include <optional>

#include "../Actors/EnemyTank.hpp"
#include "../Actors/PlayerTank.hpp"

#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerTankController.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

using namespace TUK;

namespace
{
	constexpr I32   ENEMY_TANK_COUNT = 10;
	constexpr USize BUILDING_COUNT = 120;
	constexpr USize FIRE_COOLDOWN_HUD_ROW = 0;
	constexpr USize RELOAD_HUD_ROW = 1;

	/**
	 * @brief 전차의 대기, 궤도 주행과 포신 반동 상태 머신을 구성합니다.
	 * @param[in,out] assets 애니메이션 클립을 불러올 에셋 서브시스템
	 * @param[in] idlePath 대기 클립 에셋 경로
	 * @param[in] drivePath 주행 클립 에셋 경로
	 * @param[in] firePath 발사 반동 클립 에셋 경로
	 * @return 구성된 전차 애니메이터 컨트롤러
	 */
	[[nodiscard]] AnimatorController BuildTankAnimatorController(
		AssetSubsystem*  assets,
		std::string_view idlePath,
		std::string_view drivePath,
		std::string_view firePath)
	{
		const AnimationClip* idleClip = assets->LoadAsset<AnimationClip>(idlePath);
		const AnimationClip* driveClip = assets->LoadAsset<AnimationClip>(drivePath);
		const AnimationClip* fireClip = assets->LoadAsset<AnimationClip>(firePath);
		ASSERT_FMT(idleClip && driveClip && fireClip, "전차 애니메이션 클립을 불러오지 못했습니다.");

		AnimatorController controller;
		controller.AddBoolParameter("IsMoving", false);
		controller.AddFloatParameter("DriveSpeed", 1.0f);
		controller.AddTriggerParameter("Fire");

		controller.AddState("Idle", idleClip, EAnimationLoopMode::LOOP, 1.0f);
		if (AnimatorState* driveState = controller.AddState("Drive", driveClip, EAnimationLoopMode::LOOP, 1.0f))
		{
			driveState->speedParameter = "DriveSpeed";
		}

		controller.AddState("Fire", fireClip, EAnimationLoopMode::ONCE, 1.0f);

		controller.AddTransition(
			"Idle",
			AnimatorTransition{
				.targetState = "Drive",
				.conditions = { AnimatorCondition::BoolTrue("IsMoving") },
				.transitionDuration = 0.08f });
		controller.AddTransition(
			"Drive",
			AnimatorTransition{
				.targetState = "Idle",
				.conditions = { AnimatorCondition::BoolFalse("IsMoving") },
				.transitionDuration = 0.12f });
		controller.AddAnyStateTransition(
			AnimatorTransition{
				.targetState = "Fire",
				.conditions = { AnimatorCondition::Trigger("Fire") },
				.transitionDuration = 0.02f,
				.canTransitionToSelf = true });
		controller.AddTransition(
			"Fire",
			AnimatorTransition{
				.targetState = "Drive",
				.conditions = { AnimatorCondition::BoolTrue("IsMoving") },
				.hasExitTime = true,
				.exitTime = 1.0f,
				.transitionDuration = 0.08f });
		controller.AddTransition(
			"Fire",
			AnimatorTransition{
				.targetState = "Idle",
				.conditions = { AnimatorCondition::BoolFalse("IsMoving") },
				.hasExitTime = true,
				.exitTime = 1.0f,
				.transitionDuration = 0.10f });
		return controller;
	}

	/**
	 * @brief 플레이어 전차를 생성하고 시작 위치와 추적 카메라를 지정합니다.
	 * @param[in,out] world 전차를 배치할 월드
	 * @param[in,out] assets 모델을 불러올 에셋 서브시스템
	 * @param[in] spawnPosition 전차 시작 위치
	 * @param[in,out] cameraController 플레이어를 추적할 카메라 컨트롤러
	 * @param[in] animatorController 플레이어 전차에 연결할 애니메이터 컨트롤러
	 * @return 생성한 플레이어 전차
	 */
	[[nodiscard]] PlayerTank* SpawnPlayerTank(
		WorldBase&                world,
		AssetSubsystem*           assets,
		const Vector3D<F32>&      spawnPosition,
		PlayerCameraController*   cameraController,
		const AnimatorController* animatorController)
	{
		const ModelAsset* playerModel =
			assets->LoadAsset<ModelAsset>("Content/Models/RetroVehicles/RetroPlayerTank.tukmodel");
		PlayerTank*       playerTank = world.Instantiate<PlayerTank>(playerModel);
		ASSERT_FMT(playerTank, "플레이어 전차 모델을 생성하지 못했습니다.");

		playerTank->GetTransform()->SetLocalPosition(spawnPosition);
		playerTank->SetCameraController(cameraController);
		playerTank->SetAnimatorController(animatorController);

		return playerTank;
	}

	/**
	 * @brief 적 전차 편대를 지형 위에 분산 배치합니다.
	 * @param[in,out] world 적 전차를 배치할 월드
	 * @param[in,out] assets 모델을 불러올 에셋 서브시스템
	 * @param[in] spawnPositions 각 적 전차의 시작 위치 목록
	 * @param[in] animatorController 적 전차가 공유할 애니메이터 컨트롤러
	 */
	void SpawnEnemyTanks(
		WorldBase&                     world,
		AssetSubsystem*                assets,
		std::span<const Vector3D<F32>> spawnPositions,
		const AnimatorController*      animatorController)
	{
		const ModelAsset* enemyModel =
			assets->LoadAsset<ModelAsset>("Content/Models/RetroVehicles/RetroEnemyTank.tukmodel");

		for (USize index = 0; index < spawnPositions.size(); ++index)
		{
			EnemyTank* enemyTank = world.Instantiate<EnemyTank>(enemyModel);
			ASSERT_FMT(enemyTank, "적군 모델을 생성하지 못했습니다.");

			enemyTank->SetName(std::format("Enemy Tank {}", index + 1));
			enemyTank->GetTransform()->SetLocalPosition(spawnPositions[index]);
			enemyTank->SetAnimatorController(animatorController);
		}
	}
}

USize World_LevelRock::CreateLevel(SystemContext& context, AssetSubsystem* assets)
{
	const Terrain* terrain = CreateTerrain(
		assets,
		"Content/Terrains/RetroTerrain/RetroTerrain_LevelTank.tukterrain",
		"Content/Materials/RetroTerrain/RetroRockyGroundTessellated.tukmat");
	const Vector3D<F32>     groundSpawn = GetPlayerGroundSpawn(terrain);
	PlayerCameraController* cameraController = CreatePlayerCamera(context, groundSpawn.GetY() + 3.0f);
	cameraController->SetFirstPersonOffset(Vector3D<F32>(0.0f, 3.3f, 0.5f));

	CreateSkybox(assets, "Skybox Day", "Content/Cubemaps/RetroSky/RetroDaySky.dds");
	CreateSkybox(assets, "Skybox Cloud", "Content/Cubemaps/RetroSky/RetroCloudLayer.dds");
	CreateDirectionalLight(
		groundSpawn.GetY() + 100.0f,
		{ 55.0f, -45.0f, 0.0f },
		{ 1.0f, 0.98f, 0.92f, 1.0f },
		1.2f,
		{ 0.18f, 0.20f, 0.24f, 1.0f });

	playerAnimatorController = BuildTankAnimatorController(
		assets,
		"Content/Animations/RetroPlayerTank_Idle.tukanim",
		"Content/Animations/RetroPlayerTank_TrackDrive.tukanim",
		"Content/Animations/RetroPlayerTank_FireRecoil.tukanim");
	enemyAnimatorController = BuildTankAnimatorController(
		assets,
		"Content/Animations/RetroEnemyTank_Idle.tukanim",
		"Content/Animations/RetroEnemyTank_TrackDrive.tukanim",
		"Content/Animations/RetroEnemyTank_FireRecoil.tukanim");

	PlayerTank* playerTank = SpawnPlayerTank(*this, assets, groundSpawn, cameraController, &playerAnimatorController);
	const std::optional<HudGauge> fireCooldownGauge = CreateHudGauge(
		context,
		assets,
		FIRE_COOLDOWN_HUD_ROW,
		"Fire Cooldown Gauge",
		ColorRGBA<F32>(0.34f, 0.72f, 0.22f, 0.95f));
	const std::optional<HudGauge> reloadGauge = CreateHudGauge(
		context,
		assets,
		RELOAD_HUD_ROW,
		"Reload Gauge",
		ColorRGBA<F32>(0.16f, 0.42f, 0.84f, 0.95f));
	if (fireCooldownGauge || reloadGauge)
	{
		playerTank->OnComponentsReady().AddListener(
			[fireCooldownGauge, reloadGauge](CombatActor* actor)
			{
				PlayerTankController* playerController = actor->GetComponent<PlayerTankController>();
				ASSERT_FMT(playerController, "플레이어 전차 제어 컴포넌트를 찾을 수 없습니다.");

				if (fireCooldownGauge)
				{
					const F32 fireInterval = playerController->GetFireInterval();
					playerController->OnFireCooldownChanged().AddListener(
						[gauge = *fireCooldownGauge, fireInterval](F32 remainingSeconds)
						{
							gauge.Update(remainingSeconds, fireInterval);
						});
				}

				if (reloadGauge)
				{
					const F32 reloadDuration = playerController->GetReloadDuration();
					playerController->OnReloadTimeChanged().AddListener(
						[gauge = *reloadGauge, reloadDuration](F32 remainingSeconds)
						{
							gauge.Update(remainingSeconds, reloadDuration);
						});
				}
			});
	}

	std::array<Vector3D<F32>, ENEMY_TANK_COUNT> enemyPositions{};
	for (I32 index = 0; index < ENEMY_TANK_COUNT; ++index)
	{
		enemyPositions[static_cast<USize>(index)] = GetEnemySpawnPosition(terrain, index, ENEMY_TANK_COUNT, 0.0f);
	}

	SpawnEnemyTanks(*this, assets, enemyPositions, &enemyAnimatorController);
	PopulateBuildings(assets, terrain, enemyPositions, BUILDING_COUNT);

	treadMarkTexture = assets->LoadAsset<TextureAsset>("Content/Textures/RetroDecals/RetroTankTreadMark.dds");

	return ENEMY_TANK_COUNT;
}

void World_LevelRock::OnLevelLateUpdate()
{
	DecalProjector* decals = GetDecalProjector();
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

void World_LevelRock::OnLevelExit() noexcept
{
	treadPaths = {};
	treadMarkTexture = nullptr;
	playerAnimatorController = {};
	enemyAnimatorController = {};
}

void World_LevelRock::UpdateTreadPath(
	TreadPath& path,
	const Vector3D<F32>& contact,
	F32 width,
	DecalProjector& decals)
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
		decals.Project(treadMarkTexture, start + direction * path.distanceToNext, direction, width, LENGTH);
	}

	path.distanceToNext -= DISTANCE;
	path.previousContact = contact;
}
