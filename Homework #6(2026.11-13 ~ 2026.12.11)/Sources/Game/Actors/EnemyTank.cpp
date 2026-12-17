/**
 * @file
 * @brief 적 전차의 전투 컴포넌트 초기화를 정의합니다.
 */

#include "Precompiled.hpp"
#include "EnemyTank.hpp"

#include "../Components/BuildingCollisionResolver.hpp"
#include "../Components/DamageSmokeEmitter.hpp"
#include "../Components/EnemyTankController.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/TargetTracker.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

void EnemyTank::OnStart(SystemContext& context)
{
	constexpr I32 MAX_HEALTH = 30;
	constexpr F32 DETECTION_RANGE = 140.0f;
	constexpr F32 RELEASE_RANGE = 190.0f;
	constexpr F32 SCALE = 2.0f;

	SetTag("Enemy");

	Transform* transform = GetTransform();
	transform->SetLocalRotation(Quaternion<F32>{});
	transform->SetLocalScale(Vector3D<F32>(SCALE, SCALE, SCALE));

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	InitializeTankAnimator(assets, "RetroEnemyTank");

	AddComponent<HealthComponent>()->InitializeHealth(MAX_HEALTH);
	AddComponent<BuildingCollisionResolver>();

	TargetTracker* targetTracker = AddComponent<TargetTracker>();
	targetTracker->SetDetectionRange(DETECTION_RANGE);
	targetTracker->SetReleaseRange(RELEASE_RANGE);

	EnemyTankController* controller = AddComponent<EnemyTankController>();
	controller->SetMuzzleOffset(Vector3D<F32>(0.0f, 1.99f, 3.71f));
	controller->SetProjectileAssets(
		assets->LoadAsset<MeshAsset>("Content/Meshes/RetroTankShell.tukmesh"),
		assets->LoadAsset<MaterialAsset>("Content/Materials/RetroTankShell.tukmat"));
	controller->AttachPartLODs(assets, "Content/Meshes/RetroEnemyTank");

	BoxCollider* collider = AddComponent<BoxCollider>();
	collider->SetCenter(Vector3D<F32>(0.0f, 1.25f, -0.05f));
	collider->SetSize(Vector3D<F32>(2.9f, 2.5f, 6.0f));

	AddComponent<DamageSmokeEmitter>();
	NotifyComponentsReady();
}
