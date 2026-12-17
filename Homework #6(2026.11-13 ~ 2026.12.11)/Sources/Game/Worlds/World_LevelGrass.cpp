/**
 * @file
 * @brief 제트 스테이지의 전투기 배치를 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelGrass.hpp"

#include <optional>

#include "../Actors/EnemyJet.hpp"
#include "../Actors/PlayerJet.hpp"

#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerJetController.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

using namespace TUK;

namespace
{
	constexpr I32   ENEMY_JET_COUNT = 10;
	constexpr USize BUILDING_COUNT = 120;
	constexpr F32   FLIGHT_ALTITUDE = 30.0f;
	constexpr USize FIRE_COOLDOWN_HUD_ROW = 0;
	constexpr USize RELOAD_HUD_ROW = 1;

	/**
	 * @brief 제트기의 배기구 주변을 비추는 점광원을 연결합니다.
	 * @param[in,out] world 광원 액터를 생성할 월드
	 * @param[in,out] jet 광원이 따라갈 제트기
	 * @param[in] localPosition 제트기 기준으로 배기구 뒤쪽 위의 위치
	 */
	void AttachJetExhaustLight(WorldBase& world, Actor* jet, const Vector3D<F32>& localPosition)
	{
		constexpr F32 EXHAUST_LIGHT_RANGE = 5.5f;
		constexpr F32 EXHAUST_LIGHT_INTENSITY = 4.0f;

		Actor* lightActor = world.Instantiate(localPosition, Quaternion<F32>{}, jet->GetTransform());
		lightActor->SetName("Jet Exhaust Light");

		PointLight* light = lightActor->AddComponent<PointLight>();
		light->SetColor(ColorRGBA<F32>{ 1.0f, 0.45f, 0.18f, 1.0f });
		light->SetRange(EXHAUST_LIGHT_RANGE);
		light->SetIntensity(EXHAUST_LIGHT_INTENSITY);
	}

	/**
	 * @brief 플레이어 헬기의 로터 회전 상태 머신을 구성합니다.
	 * @param[in,out] assets 애니메이션 클립을 불러올 에셋 서브시스템
	 * @return 구성된 플레이어 헬기 애니메이터 컨트롤러
	 */
	[[nodiscard]] AnimatorController BuildPlayerHeliAnimatorController(AssetSubsystem* assets)
	{
		const AnimationClip* rotorClip =
			assets->LoadAsset<AnimationClip>("Content/Animations/RetroPlayerHeli_RotorSpin.tukanim");
		ASSERT_FMT(rotorClip, "플레이어 헬기 로터 애니메이션 클립을 불러오지 못했습니다.");

		AnimatorController controller;
		controller.AddBoolParameter("IsBoosting", false);
		controller.AddState("Cruise", rotorClip, EAnimationLoopMode::LOOP, 1.0f);
		controller.AddState("Boost", rotorClip, EAnimationLoopMode::LOOP, 1.45f);
		controller.AddTransition(
			"Cruise",
			AnimatorTransition{
				.targetState = "Boost",
				.conditions = { AnimatorCondition::BoolTrue("IsBoosting") },
				.transitionDuration = 0.08f });
		controller.AddTransition(
			"Boost",
			AnimatorTransition{
				.targetState = "Cruise",
				.conditions = { AnimatorCondition::BoolFalse("IsBoosting") },
				.transitionDuration = 0.08f });
		return controller;
	}

	/**
	 * @brief 적 헬기 편대가 공유할 로터 회전 상태 머신을 구성합니다.
	 * @param[in,out] assets 애니메이션 클립을 불러올 에셋 서브시스템
	 * @return 구성된 적 헬기 애니메이터 컨트롤러
	 */
	[[nodiscard]] AnimatorController BuildEnemyHeliAnimatorController(AssetSubsystem* assets)
	{
		const AnimationClip* rotorClip =
			assets->LoadAsset<AnimationClip>("Content/Animations/RetroEnemyHeli_RotorSpin.tukanim");
		ASSERT_FMT(rotorClip, "적 헬기 로터 애니메이션 클립을 불러오지 못했습니다.");

		AnimatorController controller;
		controller.AddBoolParameter("HasTarget", false);
		controller.AddState("Patrol", rotorClip, EAnimationLoopMode::LOOP, 1.0f);
		controller.AddState("Chase", rotorClip, EAnimationLoopMode::LOOP, 1.25f);
		controller.AddTransition(
			"Patrol",
			AnimatorTransition{
				.targetState = "Chase",
				.conditions = { AnimatorCondition::BoolTrue("HasTarget") },
				.transitionDuration = 0.08f });
		controller.AddTransition(
			"Chase",
			AnimatorTransition{
				.targetState = "Patrol",
				.conditions = { AnimatorCondition::BoolFalse("HasTarget") },
				.transitionDuration = 0.08f });
		return controller;
	}

	/**
	 * @brief 플레이어 제트기를 생성하고 시작 위치와 추적 카메라를 지정합니다.
	 * @param[in,out] world 제트기를 배치할 월드
	 * @param[in,out] assets 모델을 불러올 에셋 서브시스템
	 * @param[in] spawnPosition 제트기 시작 위치
	 * @param[in,out] cameraController 플레이어를 추적할 카메라 컨트롤러
	 * @param[in] animatorController 플레이어 헬기에 연결할 애니메이터 컨트롤러
	 * @return 생성한 플레이어 헬기
	 */
	[[nodiscard]] PlayerJet* SpawnPlayerJet(
		WorldBase&                world,
		AssetSubsystem*           assets,
		const Vector3D<F32>&      spawnPosition,
		PlayerCameraController*   cameraController,
		const AnimatorController* animatorController)
	{
		const ModelAsset* playerModel =
			assets->LoadAsset<ModelAsset>("Content/Models/RetroHelicopters/RetroPlayerHeli.tukmodel");
		PlayerJet* playerJet = world.Instantiate<PlayerJet>(playerModel);
		ASSERT_FMT(playerJet, "플레이어 헬기 모델을 생성하지 못했습니다.");

		playerJet->GetTransform()->SetLocalPosition(spawnPosition);
		playerJet->SetCameraController(cameraController);
		playerJet->SetAnimatorController(animatorController);
		AttachJetExhaustLight(world, playerJet, { 0.0f, 0.55f, -1.8f });
		return playerJet;
	}

	/**
	 * @brief 적 제트기 편대를 상공에 분산 배치합니다.
	 * @param[in,out] world 적 제트기를 배치할 월드
	 * @param[in,out] assets 모델을 불러올 에셋 서브시스템
	 * @param[in] spawnPositions 각 적 제트기의 시작 위치 목록
	 * @param[in] animatorController 적 헬기가 공유할 애니메이터 컨트롤러
	 */
	void SpawnEnemyJets(
		WorldBase&                     world,
		AssetSubsystem*                assets,
		std::span<const Vector3D<F32>> spawnPositions,
		const AnimatorController*      animatorController)
	{
		const ModelAsset* enemyModel =
			assets->LoadAsset<ModelAsset>("Content/Models/RetroHelicopters/RetroEnemyHeli.tukmodel");

		for (USize index = 0; index < spawnPositions.size(); ++index)
		{
			EnemyJet* enemyJet = world.Instantiate<EnemyJet>(enemyModel);
			ASSERT_FMT(enemyJet, "적군 모델을 생성하지 못했습니다.");

			enemyJet->SetName(std::format("Enemy Jet {}", index + 1));
			enemyJet->GetTransform()->SetLocalPosition(spawnPositions[index]);
			enemyJet->SetAnimatorController(animatorController);
			AttachJetExhaustLight(world, enemyJet, { 0.0f, 0.90f, -2.0f });
		}
	}
}

USize World_LevelGrass::CreateLevel(SystemContext& context, AssetSubsystem* assets)
{
	const Terrain* terrain =
		CreateTerrain(
			assets,
			"Content/Terrains/RetroTerrain/RetroTerrain_LevelJet.tukterrain",
			"Content/Materials/RetroTerrain/RetroGrasslandTessellated.tukmat");
	const Vector3D<F32>     groundSpawn = GetPlayerGroundSpawn(terrain);
	PlayerCameraController* cameraController = CreatePlayerCamera(context, groundSpawn.GetY() + FLIGHT_ALTITUDE);
	cameraController->SetFirstPersonOffset(Vector3D<F32>(0.0f, 0.38f, 4.05f));

	CreateSkybox(assets, "Skybox Night", "Content/Cubemaps/RetroSky/RetroNightSky.dds");
	CreateSkybox(assets, "Skybox Cloud", "Content/Cubemaps/RetroSky/RetroCloudLayer.dds");
	CreateDirectionalLight(
		groundSpawn.GetY() + 200.0f,
		{ 65.0f, 135.0f, 0.0f },
		{ 0.65f, 0.78f, 1.0f, 1.0f },
		0.8f,
		{ 0.08f, 0.10f, 0.16f, 1.0f });

	playerAnimatorController = BuildPlayerHeliAnimatorController(assets);
	enemyAnimatorController = BuildEnemyHeliAnimatorController(assets);

	PlayerJet* playerJet = SpawnPlayerJet(
		*this,
		assets,
		groundSpawn + Vector3D<F32>(0.0f, FLIGHT_ALTITUDE, 0.0f),
		cameraController,
		&playerAnimatorController);

	const std::optional<HudGauge> fireCooldownGauge = CreateHudGauge(
		context,
		assets,
		FIRE_COOLDOWN_HUD_ROW,
		"Fire Cooldown Gauge",
		ColorRGBA<F32>(0.88f, 0.42f, 0.08f, 0.95f),
		"Chambering...");
	const std::optional<HudGauge> reloadGauge = CreateHudGauge(
		context,
		assets,
		RELOAD_HUD_ROW,
		"Reload Gauge",
		ColorRGBA<F32>(0.16f, 0.42f, 0.84f, 0.95f),
		"RELOADING...");
	if (fireCooldownGauge || reloadGauge)
	{
		playerJet->OnComponentsReady().AddListener(
			[fireCooldownGauge, reloadGauge](CombatActor* actor)
			{
				PlayerJetController* playerController = actor->GetComponent<PlayerJetController>();
				ASSERT_FMT(playerController, "플레이어 헬기 제어 컴포넌트를 찾을 수 없습니다.");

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

	std::array<Vector3D<F32>, ENEMY_JET_COUNT> enemyPositions{};
	for (I32 index = 0; index < ENEMY_JET_COUNT; ++index)
	{
		enemyPositions[static_cast<USize>(index)] =
			GetEnemySpawnPosition(terrain, index, ENEMY_JET_COUNT, FLIGHT_ALTITUDE);
	}

	SpawnEnemyJets(*this, assets, enemyPositions, &enemyAnimatorController);
	PopulateBuildings(assets, terrain, enemyPositions, BUILDING_COUNT);
	return ENEMY_JET_COUNT;
}

std::string_view World_LevelGrass::GetEnemyUnitPluralName() const noexcept
{
	return "aircraft";
}

void World_LevelGrass::OnLevelExit() noexcept
{
	playerAnimatorController = {};
	enemyAnimatorController = {};
}
