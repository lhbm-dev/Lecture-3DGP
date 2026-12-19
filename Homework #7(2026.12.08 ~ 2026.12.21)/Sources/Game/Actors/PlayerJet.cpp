/**
 * @file
 * @brief 플레이어 제트기의 전투 컴포넌트 초기화를 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerJet.hpp"

#include "../Components/AutoRepairComponent.hpp"
#include "../Components/BuildingCollisionResolver.hpp"
#include "../Components/DamageSmokeEmitter.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/PlayerBoostTrail.hpp"
#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerJetController.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

void PlayerJet::SetCameraController(PlayerCameraController* value) noexcept
{
	cameraController = value;
}

void PlayerJet::BuildAnimatorController(AssetSubsystem* assets)
{
	const AnimationClip* rotorClip =
		assets->LoadAsset<AnimationClip>("Content/Animations/RetroPlayerHeli_RotorSpin.tukanim");
	ASSERT_FMT(rotorClip, "플레이어 헬기 로터 애니메이션 클립을 불러오지 못했습니다.");

	animatorController = {};
	animatorController.AddBoolParameter("IsBoosting", false);
	animatorController.AddState("Cruise", rotorClip, EAnimationLoopMode::LOOP, 1.0f);
	animatorController.AddState("Boost", rotorClip, EAnimationLoopMode::LOOP, 1.45f);
	animatorController.AddTransition(
		"Cruise",
		AnimatorTransition{
			.targetState = "Boost",
			.conditions = { AnimatorCondition::BoolTrue("IsBoosting") },
			.transitionDuration = 0.08f });
	animatorController.AddTransition(
		"Boost",
		AnimatorTransition{
			.targetState = "Cruise",
			.conditions = { AnimatorCondition::BoolFalse("IsBoosting") },
			.transitionDuration = 0.08f });
}

void PlayerJet::OnStart(SystemContext& context)
{
	constexpr I32 MAX_HEALTH = 20;
	constexpr F32 MOVE_SPEED = 20.0f;
	constexpr F32 PROJECTILE_SPEED = 280.0f;
	constexpr F32 ROTATION_SPEED = 0.1f;

	SetName("Jet");
	SetTag("Player");

	Transform* transform = GetTransform();
	transform->SetLocalRotation(Quaternion<F32>{});
	transform->SetLocalScale(Vector3D<F32>::GetOne());

	Actor* cameraAnchor = GetWorld()->Instantiate(Vector3D<F32>::GetZero(), Quaternion<F32>{}, transform);
	cameraAnchor->SetName("Camera Anchor");

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	if (cameraController)
	{
		cameraController->SetTarget(cameraAnchor->GetTransform());
		cameraController->SetCrosshairTexture(
			assets->LoadAsset<TextureAsset>("Content/Textures/JetCrosshair.dds"));
	}

	BuildAnimatorController(assets);
	Animator* animator = AddComponent<Animator>();
	animator->SetController(&animatorController);

	AddComponent<HealthComponent>()->InitializeHealth(MAX_HEALTH);
	AddComponent<AutoRepairComponent>();
	AddComponent<BuildingCollisionResolver>();

	PlayerJetController* controller = AddComponent<PlayerJetController>();
	controller->SetCameraAnchor(cameraAnchor->GetTransform());
	controller->SetCameraController(cameraController);
	controller->SetMoveSpeed(MOVE_SPEED);
	controller->SetProjectileSpeed(PROJECTILE_SPEED);
	controller->SetRotationSpeed(ROTATION_SPEED);
	controller->SetMuzzleOffset(Vector3D<F32>(0.0f, -0.72f, 5.19f));
	controller->SetProjectileAssets(
		assets->LoadAsset<MeshAsset>("Content/Meshes/RetroJetBullet.tukmesh"),
		assets->LoadAsset<MaterialAsset>("Content/Materials/RetroJetBullet.tukmat"));

	BoxCollider* collider = AddComponent<BoxCollider>();
	collider->SetSize(Vector3D<F32>(1.5f, 0.75f, 1.5f));

	AddComponent<DamageSmokeEmitter>();
	AddComponent<PlayerBoostTrail>();
	NotifyComponentsReady();
}
