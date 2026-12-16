/**
 * @file
 * @brief 입력 상태를 전차 이동, 조준 및 발사 동작으로 변환하는 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerTankController.hpp"

#include <algorithm>

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"

#include "PlayerCameraController.hpp"
#include "ProjectileController.hpp"

using namespace TUK;

void PlayerTankController::OnStart(SystemContext& context)
{
	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	projectileMesh = assets->LoadAsset<MeshAsset>("Content/Meshes/SM_Bullet_01/SM_Bullet_01.tukmesh");
	projectileMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/Bullets_M.tukmat");

	Transform* transform = GetTransform();
	BindTankModel(*transform);
	const Transform* barrel = GetBarrel();
	if (cameraController && barrel)
	{
		const Vector3D<F32> cameraOffset =
			ToBarrelLocal(muzzleOffset) + Vector3D<F32>::GetForward() * FIRST_PERSON_MUZZLE_CLEARANCE;
		cameraController->SetFirstPersonTarget(barrel, cameraOffset);
	}

	yawRotation = ExtractHorizontalYawRotation(transform->GetWorldRotation());
	Vector3D<F32>         position = transform->GetWorldPosition();
	const Quaternion<F32> alignedRotation = AlignToTerrain(position, yawRotation * Vector3D<F32>::GetForward(), 1.0f);
	transform->SetWorldPosition(position);
	transform->SetWorldRotation(alignedRotation);
}

void PlayerTankController::OnUpdate(SystemContext& context)
{
	Transform*            transform = GetTransform();
	const InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const InputAction*  moveAction = input->GetAction("Move");
	const Vector2D<F32> axis = moveAction ? moveAction->GetValue() : Vector2D<F32>{};
	const Vector2D<I32> mouseDelta = input->GetMousePositionDelta();
	const F32           deltaTime = timeSubsystem->GetDeltaTime();

	yawRotation *= Quaternion<F32>::Euler(Vector3D<F32>::GetDown() * (axis.GetX() * rotationSpeed * deltaTime));
	if (GetBarrel())
	{
		RotateAimBy(
			static_cast<F32>(mouseDelta.GetX()) * mouseSensitivity,
			static_cast<F32>(mouseDelta.GetY()) * mouseSensitivity);
	}
	else
	{
		yawRotation *= Quaternion<F32>::Euler(0.0f, static_cast<F32>(mouseDelta.GetX()) * mouseSensitivity, 0.0f);
	}

	yawRotation.Normalize();

	const F32             speedMultiplier = input->IsKeyHeld(KeyCode::LEFT_SHIFT) ? boostMultiplier : 1.0f;
	const Vector3D<F32>   previousPosition = transform->GetWorldPosition();
	const Quaternion<F32> previousRotation = transform->GetWorldRotation();

	Vector3D<F32> movement = previousPosition;
	movement +=
		(previousRotation * Vector3D<F32>::GetForward()) * (axis.GetY() * moveSpeed * speedMultiplier * deltaTime);

	const F32             blendFactor = ComputeTiltBlendFactor(tiltAlignSpeed, deltaTime);
	const Quaternion<F32> alignedRotation =
		AlignToTerrain(movement, yawRotation * Vector3D<F32>::GetForward(), blendFactor);

	transform->SetWorldPosition(movement);
	transform->SetWorldRotation(alignedRotation);
	AdvanceTreads(movement - previousPosition, previousRotation, alignedRotation);
}

void PlayerTankController::OnLateUpdate(SystemContext& context)
{
	const InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 previousReloadTime = reloadTimeRemaining;
	reloadTimeRemaining = std::max(0.0f, reloadTimeRemaining - timeSubsystem->GetDeltaTime());

	if (input->IsMouseButtonPressed(ButtonCode::LEFT))
	{
		Fire();
	}

	if (reloadTimeRemaining != previousReloadTime)
	{
		onReloadTimeChanged.Broadcast(reloadTimeRemaining);
	}
}

void PlayerTankController::Fire()
{
	if (reloadTimeRemaining > 0.0f)
	{
		return;
	}

	if (!projectileMesh || !projectileMaterial)
	{
		return;
	}

	WorldBase* world = GetWorld();

	const Transform*    transform = GetTransform();
	const Transform*    barrel = GetBarrel();
	const Transform*    aimTransform = barrel ? barrel : transform;
	const Vector3D<F32> direction = aimTransform->GetForward();
	const Vector3D<F32> position = barrel
									   ? barrel->TransformPoint(ToBarrelLocal(muzzleOffset))
									   : transform->GetWorldPosition() + aimTransform->TransformDirection(muzzleOffset);

	const Quaternion<F32> aimRotation = ProjectileController::ComputeAimRotation(direction);
	const Vector3D<F32>   shotDirection = aimRotation * Vector3D<F32>::GetForward();
	const Quaternion<F32> projectileRotation = Quaternion<F32>::Euler(90.0f, 0.0f, 0.0f) * aimRotation;

	Actor* projectile = world->Instantiate(position, projectileRotation);
	projectile->SetName("Player Projectile");
	projectile->SetTag("PlayerProjectile");
	projectile->GetTransform()->SetLocalScale(ProjectileController::SampleVisualScale());

	MeshRenderer* renderer = projectile->AddComponent<MeshRenderer>();
	renderer->SetMesh(projectileMesh);
	renderer->SetMaterial(projectileMaterial);
	renderer->SetColor(ColorRGBA<F32>(0.2f, 0.8f, 1.0f, 1.0f));

	ProjectileController* controller = projectile->AddComponent<ProjectileController>();
	controller->SetLaunchPosition(position);
	controller->SetLaunchDirection(shotDirection);
	controller->SetMoveSpeed(projectileSpeed);
	controller->SetLifetime(projectileLifetime);
	controller->SetTargetTag("Enemy");

	reloadTimeRemaining = RELOAD_DURATION;
}
