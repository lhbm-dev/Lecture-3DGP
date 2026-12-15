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

#include "../Components/EnemyTankController.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerTankController.hpp"
#include "../Components/TargetTracker.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

namespace
{
	constexpr I32   PLAYER_TANK_HEALTH = 10;
	constexpr I32   ENEMY_TANK_HEALTH = 5;
	constexpr I32   ENEMY_TANK_COUNT = 10;
	constexpr F32   ENEMY_TANK_DETECTION_RANGE = 20.0f;
	constexpr F32   ENEMY_TANK_RELEASE_RANGE = 30.0f;
	constexpr USize RELOAD_HUD_ROW = 2;

	/**
	 * @brief 플레이어 전차와 체력·충돌·카메라 추적을 구성합니다.
	 * @param[in,out] world 전차를 배치할 월드
	 * @param[in,out] assets 모델을 불러올 에셋 서브시스템
	 * @param[in] spawnPosition 전차 시작 위치
	 * @param[in,out] cameraController 플레이어를 추적할 카메라 컨트롤러
	 * @return 생성한 플레이어 전차의 제어 컴포넌트
	 */
	[[nodiscard]] PlayerTankController* SpawnPlayerTank(
		World&                  world,
		AssetSubsystem*         assets,
		const Vector3D<F32>&    spawnPosition,
		PlayerCameraController* cameraController)
	{
		const ModelAsset* playerModel = assets->LoadAsset<ModelAsset>("Content/Models/E_50.tukmodel");
		Entity*           playerObject = world.Instantiate(playerModel);
		ASSERT_FMT(playerObject, "플레이어 전차 모델을 생성하지 못했습니다.");

		playerObject->SetName("Tank");
		playerObject->SetTag("Player");

		Transform* playerTransform = playerObject->GetTransform();
		playerTransform->SetLocalPosition(spawnPosition);
		playerTransform->SetLocalRotation(Quaternion<F32>{});
		playerTransform->SetLocalScale(Vector3D<F32>::GetOne());
		cameraController->SetTarget(playerTransform);

		playerObject->AddComponent<Animator>();
		playerObject->AddComponent<HealthComponent>()->InitializeHealth(PLAYER_TANK_HEALTH);
		PlayerTankController* playerController = playerObject->AddComponent<PlayerTankController>();
		playerController->SetCameraController(cameraController);

		BoxCollider* playerCollider = playerObject->AddComponent<BoxCollider>();
		playerCollider->SetCenter(Vector3D<F32>(0.0f, 1.0f, 0.0f));
		playerCollider->SetSize(Vector3D<F32>(2.4f, 2.0f, 3.6f));
		return playerController;
	}

	/**
	 * @brief 적 전차 편대를 지형 위에 분산 배치합니다.
	 * @param[in,out] world 적 전차를 배치할 월드
	 * @param[in,out] assets 모델을 불러올 에셋 서브시스템
	 * @param[in] spawnPositions 각 적 전차의 시작 위치 목록
	 */
	void SpawnEnemyTanks(World& world, AssetSubsystem* assets, std::span<const Vector3D<F32>> spawnPositions)
	{
		constexpr F32       ENEMY_SCALE = 2.0f;
		const Vector3D<F32> muzzleLocalOffset(0.0f, 1.99f, 3.71f);
		const ModelAsset*   enemyModel = assets->LoadAsset<ModelAsset>("Content/Models/T_34_76(1942).tukmodel");

		for (USize index = 0; index < spawnPositions.size(); ++index)
		{
			Entity* enemyObject = world.Instantiate(enemyModel);
			ASSERT_FMT(enemyObject, "적군 모델을 생성하지 못했습니다.");

			enemyObject->SetName(std::format("Enemy Tank {}", index + 1));
			enemyObject->SetTag("Enemy");

			Transform* enemyTransform = enemyObject->GetTransform();
			enemyTransform->SetLocalPosition(spawnPositions[index]);
			enemyTransform->SetLocalRotation(Quaternion<F32>{});
			enemyTransform->SetLocalScale(Vector3D<F32>(ENEMY_SCALE, ENEMY_SCALE, ENEMY_SCALE));

			enemyObject->AddComponent<Animator>();
			enemyObject->AddComponent<HealthComponent>()->InitializeHealth(ENEMY_TANK_HEALTH);

			TargetTracker* targetTracker = enemyObject->AddComponent<TargetTracker>();
			targetTracker->SetDetectionRange(ENEMY_TANK_DETECTION_RANGE);
			targetTracker->SetReleaseRange(ENEMY_TANK_RELEASE_RANGE);

			enemyObject->AddComponent<EnemyTankController>()->SetMuzzleOffset(muzzleLocalOffset);

			BoxCollider* enemyCollider = enemyObject->AddComponent<BoxCollider>();
			enemyCollider->SetCenter(Vector3D<F32>(0.0f, 1.25f, -0.05f));
			enemyCollider->SetSize(Vector3D<F32>(2.9f, 2.5f, 6.0f));
		}
	}
}

USize World_LevelTank::CreateLevel(SystemContext& context, AssetSubsystem* assets)
{
	const Terrain* terrain = CreateTerrain(
		assets,
		"Content/Terrains/Terrain_LevelTank.tukterrain",
		"Content/Materials/ForrestGroundTessellated.tukmat");
	const Vector3D<F32>     groundSpawn = GetPlayerGroundSpawn(terrain);
	PlayerCameraController* cameraController = CreatePlayerCamera(context, groundSpawn.GetY() + 3.0f);
	cameraController->SetFirstPersonOffset(Vector3D<F32>(0.0f, 3.3f, 0.5f));

	CreateSkybox(assets, "Skybox Day", "Content/Cubemaps/Polyverse Skies - Blue Sky/Polyverse Skies - Blue Sky.dds");
	CreateDirectionalLight(
		groundSpawn.GetY() + 100.0f,
		{ 55.0f, -45.0f, 0.0f },
		{ 1.0f, 0.98f, 0.92f, 1.0f },
		1.2f,
		{ 0.18f, 0.20f, 0.24f, 1.0f });

	PlayerTankController* playerController = SpawnPlayerTank(*this, assets, groundSpawn, cameraController);
	if (TextView* reloadHud = CreateHudTextView(context, assets, RELOAD_HUD_ROW, "Reload Text", "RELOAD: READY"))
	{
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
	}

	std::array<Vector3D<F32>, ENEMY_TANK_COUNT> enemyPositions{};
	for (I32 index = 0; index < ENEMY_TANK_COUNT; ++index)
	{
		enemyPositions[static_cast<USize>(index)] = GetEnemySpawnPosition(terrain, index, ENEMY_TANK_COUNT, 0.0f);
	}

	SpawnEnemyTanks(*this, assets, enemyPositions);
	return ENEMY_TANK_COUNT;
}
