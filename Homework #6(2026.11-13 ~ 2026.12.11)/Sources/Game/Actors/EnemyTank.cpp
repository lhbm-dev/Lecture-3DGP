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

void EnemyTank::BuildAnimatorController(AssetSubsystem* assets)
{
	const AnimationClip* idleClip = assets->LoadAsset<AnimationClip>("Content/Animations/RetroEnemyTank_Idle.tukanim");
	const AnimationClip* driveClip = assets->LoadAsset<AnimationClip>("Content/Animations/RetroEnemyTank_TrackDrive.tukanim");
	const AnimationClip* fireClip = assets->LoadAsset<AnimationClip>("Content/Animations/RetroEnemyTank_FireRecoil.tukanim");
	ASSERT_FMT(idleClip && driveClip && fireClip, "적 전차 애니메이션 클립을 불러오지 못했습니다.");

	animatorController = {};
	animatorController.AddBoolParameter("IsMoving", false);
	animatorController.AddFloatParameter("DriveSpeed", 1.0f);
	animatorController.AddTriggerParameter("Fire");

	animatorController.AddState("Idle", idleClip, EAnimationLoopMode::LOOP, 1.0f);
	if (AnimatorState* driveState = animatorController.AddState("Drive", driveClip, EAnimationLoopMode::LOOP, 1.0f))
	{
		driveState->speedParameter = "DriveSpeed";
	}

	animatorController.AddState("Fire", fireClip, EAnimationLoopMode::ONCE, 1.0f);
	animatorController.AddTransition(
		"Idle",
		AnimatorTransition{
			.targetState = "Drive",
			.conditions = { AnimatorCondition::BoolTrue("IsMoving") },
			.transitionDuration = 0.08f });
	animatorController.AddTransition(
		"Drive",
		AnimatorTransition{
			.targetState = "Idle",
			.conditions = { AnimatorCondition::BoolFalse("IsMoving") },
			.transitionDuration = 0.12f });
	animatorController.AddAnyStateTransition(
		AnimatorTransition{
			.targetState = "Fire",
			.conditions = { AnimatorCondition::Trigger("Fire") },
			.transitionDuration = 0.02f,
			.canTransitionToSelf = true });
	animatorController.AddTransition(
		"Fire",
		AnimatorTransition{
			.targetState = "Drive",
			.conditions = { AnimatorCondition::BoolTrue("IsMoving") },
			.hasExitTime = true,
			.exitTime = 1.0f,
			.transitionDuration = 0.08f });
	animatorController.AddTransition(
		"Fire",
		AnimatorTransition{
			.targetState = "Idle",
			.conditions = { AnimatorCondition::BoolFalse("IsMoving") },
			.hasExitTime = true,
			.exitTime = 1.0f,
			.transitionDuration = 0.10f });
}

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

	BuildAnimatorController(assets);
	Animator* animator = AddComponent<Animator>();
	animator->SetController(&animatorController);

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
