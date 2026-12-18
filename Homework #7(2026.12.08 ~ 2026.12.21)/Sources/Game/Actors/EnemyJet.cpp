/**
 * @file
 * @brief 적 제트기의 전투 컴포넌트 초기화를 정의합니다.
 */

#include "Precompiled.hpp"
#include "EnemyJet.hpp"

#include "../Components/BuildingCollisionResolver.hpp"
#include "../Components/DamageSmokeEmitter.hpp"
#include "../Components/EnemyJetController.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/TargetTracker.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

void EnemyJet::BuildAnimatorController(AssetSubsystem* assets)
{
	const AnimationClip* rotorClip =
		assets->LoadAsset<AnimationClip>("Content/Animations/RetroEnemyHeli_RotorSpin.tukanim");
	ASSERT_FMT(rotorClip, "적 헬기 로터 애니메이션 클립을 불러오지 못했습니다.");

	animatorController = {};
	animatorController.AddBoolParameter("HasTarget", false);
	animatorController.AddState("Patrol", rotorClip, EAnimationLoopMode::LOOP, 1.0f);
	animatorController.AddState("Chase", rotorClip, EAnimationLoopMode::LOOP, 1.25f);
	animatorController.AddTransition(
		"Patrol",
		AnimatorTransition{
			.targetState = "Chase",
			.conditions = { AnimatorCondition::BoolTrue("HasTarget") },
			.transitionDuration = 0.08f });
	animatorController.AddTransition(
		"Chase",
		AnimatorTransition{
			.targetState = "Patrol",
			.conditions = { AnimatorCondition::BoolFalse("HasTarget") },
			.transitionDuration = 0.08f });
}

void EnemyJet::OnStart(SystemContext& context)
{
	constexpr I32 MAX_HEALTH = 30;
	constexpr F32 DETECTION_RANGE = 175.0f;
	constexpr F32 RELEASE_RANGE = 230.0f;
	const I32     CRASH_HEALTH = EnemyJetController::GetCrashHealthThreshold(MAX_HEALTH);

	SetTag("Enemy");

	Transform* transform = GetTransform();
	transform->SetLocalRotation(Quaternion<F32>{});
	transform->SetLocalScale(Vector3D<F32>::GetOne());

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	BuildAnimatorController(assets);
	Animator* animator = AddComponent<Animator>();
	animator->SetController(&animatorController);

	HealthComponent* health = AddComponent<HealthComponent>();
	health->InitializeHealth(MAX_HEALTH);
	health->SetFatalHitHealthThreshold(CRASH_HEALTH);
	AddComponent<BuildingCollisionResolver>();

	TargetTracker* targetTracker = AddComponent<TargetTracker>();
	targetTracker->SetDetectionRange(DETECTION_RANGE);
	targetTracker->SetReleaseRange(RELEASE_RANGE);

	EnemyJetController* controller = AddComponent<EnemyJetController>();
	controller->SetMuzzleOffset(Vector3D<F32>(0.0f, -0.40f, 5.67f));
	controller->SetProjectileAssets(
		assets->LoadAsset<MeshAsset>("Content/Meshes/RetroJetBullet.tukmesh"),
		assets->LoadAsset<MaterialAsset>("Content/Materials/RetroJetBullet.tukmat"));

	BoxCollider* collider = AddComponent<BoxCollider>();
	collider->SetSize(Vector3D<F32>(11.0f, 5.0f, 12.0f));

	DamageSmokeEmitter* smoke = AddComponent<DamageSmokeEmitter>();
	smoke->SetLightSmokeHealthThreshold(CRASH_HEALTH);
	NotifyComponentsReady();
}
