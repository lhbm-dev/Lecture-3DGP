/**
 * @file
 * @brief 플레이어 제트기의 전투 컴포넌트 초기화를 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerJet.hpp"

#include "../Components/HealthComponent.hpp"
#include "../Components/PlayerAfterimage.hpp"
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

void PlayerJet::SetAnimatorController(const AnimatorController* value) noexcept
{
	animatorController = value;
}

void PlayerJet::OnStart(SystemContext& context)
{
	constexpr I32 MAX_HEALTH = 10;
	constexpr F32 MOVE_SPEED = 20.0f;
	constexpr F32 ROTATION_SPEED = 0.1f;

	SetName("Jet");
	SetTag("Player");

	Transform* transform = GetTransform();
	transform->SetLocalRotation(Quaternion<F32>{});
	transform->SetLocalScale(Vector3D<F32>::GetOne());

	Actor* cameraAnchor = GetWorld()->Instantiate(Vector3D<F32>::GetZero(), Quaternion<F32>{}, transform);
	cameraAnchor->SetName("Camera Anchor");
	if (cameraController)
	{
		cameraController->SetTarget(cameraAnchor->GetTransform());
	}

	Animator* animator = AddComponent<Animator>();
	if (animatorController)
	{
		animator->SetController(animatorController);
	}

	AddComponent<HealthComponent>()->InitializeHealth(MAX_HEALTH);
	PlayerJetController* controller = AddComponent<PlayerJetController>();
	controller->SetCameraAnchor(cameraAnchor->GetTransform());
	controller->SetCameraController(cameraController);
	controller->SetMoveSpeed(MOVE_SPEED);
	controller->SetRotationSpeed(ROTATION_SPEED);
	controller->SetMuzzleOffset(Vector3D<F32>(0.0f, -0.72f, 5.19f));

	const auto [mesh, material] = LoadJetProjectileAssets(context);
	controller->SetProjectileAssets(mesh, material);

	BoxCollider* collider = AddComponent<BoxCollider>();
	collider->SetSize(Vector3D<F32>(2.0f, 1.0f, 2.0f));

	AddComponent<PlayerAfterimage>();
	NotifyComponentsReady();
}
