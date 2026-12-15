/**
 * @file
 * @brief 제트 스테이지의 전투기 배치를 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelJet.hpp"

#include <array>
#include <format>
#include <span>

#include "../Components/EnemyJetController.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerJetController.hpp"
#include "../Components/TargetTracker.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

namespace
{
	constexpr I32 PLAYER_JET_HEALTH = 10;
	constexpr I32 ENEMY_JET_HEALTH = 5;
	constexpr I32 ENEMY_JET_COUNT = 10;
	constexpr F32 ENEMY_JET_DETECTION_RANGE = 50.0f;
	constexpr F32 ENEMY_JET_RELEASE_RANGE = 70.0f;
	constexpr F32 FLIGHT_ALTITUDE = 30.0f;

	/**
	 * @brief 플레이어 제트기와 체력·충돌·카메라 추적을 구성합니다.
	 * @param[in,out] world 제트기를 배치할 월드
	 * @param[in,out] assets 모델을 불러올 에셋 서브시스템
	 * @param[in] spawnPosition 제트기 시작 위치
	 * @param[in,out] cameraController 플레이어를 추적할 카메라 컨트롤러
	 */
	void SpawnPlayerJet(
		World&                  world,
		AssetSubsystem*         assets,
		const Vector3D<F32>&    spawnPosition,
		PlayerCameraController* cameraController)
	{
		const ModelAsset* playerModel = assets->LoadAsset<ModelAsset>("Content/Models/StarSparrow1.tukmodel");
		Entity*           playerObject = world.Instantiate(playerModel);
		ASSERT_FMT(playerObject, "플레이어 제트 모델을 생성하지 못했습니다.");

		playerObject->SetName("Jet");
		playerObject->SetTag("Player");

		Transform* playerTransform = playerObject->GetTransform();
		playerTransform->SetLocalPosition(spawnPosition);
		playerTransform->SetLocalRotation(Quaternion<F32>{});
		playerTransform->SetLocalScale(Vector3D<F32>::GetOne());
		cameraController->SetTarget(playerTransform);

		playerObject->AddComponent<HealthComponent>()->InitializeHealth(PLAYER_JET_HEALTH);
		playerObject->AddComponent<PlayerJetController>();

		BoxCollider* playerCollider = playerObject->AddComponent<BoxCollider>();
		playerCollider->SetSize(Vector3D<F32>(2.0f, 1.0f, 2.0f));
	}

	/**
	 * @brief 적 제트기 편대를 상공에 분산 배치합니다.
	 * @param[in,out] world 적 제트기를 배치할 월드
	 * @param[in,out] assets 모델을 불러올 에셋 서브시스템
	 * @param[in] spawnPositions 각 적 제트기의 시작 위치 목록
	 */
	void SpawnEnemyJets(World& world, AssetSubsystem* assets, std::span<const Vector3D<F32>> spawnPositions)
	{
		const ModelAsset* enemyModel = assets->LoadAsset<ModelAsset>("Content/Models/StarSparrow40.tukmodel");

		for (USize index = 0; index < spawnPositions.size(); ++index)
		{
			Entity* enemyObject = world.Instantiate(enemyModel);
			ASSERT_FMT(enemyObject, "적군 모델을 생성하지 못했습니다.");

			enemyObject->SetName(std::format("Enemy Jet {}", index + 1));
			enemyObject->SetTag("Enemy");

			Transform* enemyTransform = enemyObject->GetTransform();
			enemyTransform->SetLocalPosition(spawnPositions[index]);
			enemyTransform->SetLocalRotation(Quaternion<F32>{});
			enemyTransform->SetLocalScale(Vector3D<F32>::GetOne());

			enemyObject->AddComponent<HealthComponent>()->InitializeHealth(ENEMY_JET_HEALTH);

			TargetTracker* targetTracker = enemyObject->AddComponent<TargetTracker>();
			targetTracker->SetDetectionRange(ENEMY_JET_DETECTION_RANGE);
			targetTracker->SetReleaseRange(ENEMY_JET_RELEASE_RANGE);

			enemyObject->AddComponent<EnemyJetController>();

			BoxCollider* enemyCollider = enemyObject->AddComponent<BoxCollider>();
			enemyCollider->SetSize(Vector3D<F32>(11.0f, 5.0f, 12.0f));
		}
	}
}

USize World_LevelJet::CreateLevel(SystemContext& context, AssetSubsystem* assets)
{
	const Terrain* terrain =
		CreateTerrain(
			assets,
			"Content/Terrains/Terrain_LevelJet.tukterrain",
			"Content/Materials/RockyTerrainTessellated.tukmat");
	const Vector3D<F32>     groundSpawn = GetPlayerGroundSpawn(terrain);
	PlayerCameraController* cameraController = CreatePlayerCamera(context, groundSpawn.GetY() + FLIGHT_ALTITUDE);

	CreateSkybox(
		assets,
		"Skybox Night",
		"Content/Cubemaps/Polyverse Skies - Night Sky/Polyverse Skies - Night Sky.dds");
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
