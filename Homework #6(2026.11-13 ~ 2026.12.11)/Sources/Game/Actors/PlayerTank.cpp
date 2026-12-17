/**
 * @file
 * @brief 플레이어 전차의 전투 컴포넌트 초기화를 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerTank.hpp"

#include "../Components/BuildingCollisionResolver.hpp"
#include "../Components/DamageSmokeEmitter.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/PlayerAfterimage.hpp"
#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerTankController.hpp"
#include "../Components/TerrainDecalTrail.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

void PlayerTank::SetCameraController(PlayerCameraController* value) noexcept
{
	cameraController = value;
}

void PlayerTank::BuildAnimatorController(AssetSubsystem* assets)
{
	const AnimationClip* idleClip = assets->LoadAsset<AnimationClip>("Content/Animations/RetroPlayerTank_Idle.tukanim");
	const AnimationClip* driveClip = assets->LoadAsset<AnimationClip>("Content/Animations/RetroPlayerTank_TrackDrive.tukanim");
	const AnimationClip* fireClip = assets->LoadAsset<AnimationClip>("Content/Animations/RetroPlayerTank_FireRecoil.tukanim");
	ASSERT_FMT(idleClip && driveClip && fireClip, "전차 애니메이션 클립을 불러오지 못했습니다.");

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

void PlayerTank::OnStart(SystemContext& context)
{
	constexpr I32 MAX_HEALTH = 10;

	SetName("Tank");
	SetTag("Player");

	Transform* transform = GetTransform();
	transform->SetLocalRotation(Quaternion<F32>{});
	transform->SetLocalScale(Vector3D<F32>::GetOne());
	if (cameraController)
	{
		cameraController->SetTarget(transform);
	}

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	BuildAnimatorController(assets);
	Animator* animator = AddComponent<Animator>();
	animator->SetController(&animatorController);

	AddComponent<HealthComponent>()->InitializeHealth(MAX_HEALTH);
	AddComponent<BuildingCollisionResolver>();

	PlayerTankController* controller = AddComponent<PlayerTankController>();
	controller->SetCameraController(cameraController);
	controller->SetProjectileAssets(
		assets->LoadAsset<MeshAsset>("Content/Meshes/RetroTankShell.tukmesh"),
		assets->LoadAsset<MaterialAsset>("Content/Materials/RetroTankShell.tukmat"));
	controller->AttachPartLODs(assets, "Content/Meshes/RetroPlayerTank");

	BoxCollider* collider = AddComponent<BoxCollider>();
	collider->SetCenter(Vector3D<F32>(0.0f, 1.0f, 0.0f));
	collider->SetSize(Vector3D<F32>(2.4f, 2.0f, 3.6f));

	AddComponent<DamageSmokeEmitter>();
	AddComponent<PlayerAfterimage>();
	AddComponent<TerrainDecalTrail>();
	NotifyComponentsReady();
}
