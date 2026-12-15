/**
 * @file
 * @brief 플레이어 전차의 주행, 지형 정렬과 포탄 발사 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerTankController.hpp"

#include "../Core/Assets.hpp"
#include "../Core/Input.hpp"
#include "../Core/Time.hpp"

#include "Framework/Graphics.hpp"
#include "Framework/Resources.hpp"

#include "ProjectileController.hpp"
#include "TerrainAlignment.hpp"

using namespace TUK;

void PlayerTankController::OnStart()
{
	projectileMesh = Assets::LoadAsset<MeshAsset>("Resources/Meshes/SM_Bullet_01/SM_Bullet_01.tukmesh");
	projectileMaterial = Assets::LoadAsset<MaterialAsset>("Resources/Materials/Bullets_M.tukmat");

	GameObject* owner = GetOwner();
	if (!owner)
	{
		return;
	}

	Transform* transform = owner->GetComponent<Transform>();
	if (!transform)
	{
		return;
	}

	yawRotation = ExtractHorizontalYawRotation(transform->GetWorldRotation());
	Vector3D<F32>         position = transform->GetWorldPosition();
	const Quaternion<F32> alignedRotation =
		AlignTankToTerrain(owner->GetScene(), position, smoothedUp, yawRotation * Vector3D<F32>::GetForward(), 1.0f);
	transform->SetWorldPosition(position);
	transform->SetWorldRotation(alignedRotation);
}

void PlayerTankController::OnUpdate()
{
	GameObject* owner = GetOwner();
	ASSERT_FMT(owner, "PlayerTankController 컴포넌트가 부착된 게임 오브젝트를 찾을 수 없습니다.");

	Transform* transform = owner->GetComponent<Transform>();
	if (!transform)
	{
		LOG_ERROR("유효한 Transform 컴포넌트를 찾을 수 없습니다.");
		return;
	}

	const InputAction*  moveAction = Input::GetAction("Move");
	const Vector2D<F32> axis = moveAction ? moveAction->GetValue() : Vector2D<F32>{};
	const Vector2D<I32> mouseDelta = Input::GetMousePositionDelta();
	const F32           deltaTime = Time::GetDeltaTime();

	yawRotation *= Quaternion<F32>::Euler(Vector3D<F32>::GetDown() * (axis.GetX() * rotationSpeed * deltaTime));
	yawRotation *=
		Quaternion<F32>::Euler(Vector3D<F32>::GetUp() * (static_cast<F32>(mouseDelta.GetX()) * mouseSensitivity));
	yawRotation.Normalize();

	const F32     speedMultiplier = Input::IsKeyHeld(KeyCode::LEFT_SHIFT) ? boostMultiplier : 1.0f;
	Vector3D<F32> movement = transform->GetWorldPosition();
	movement += (transform->GetWorldRotation() * Vector3D<F32>::GetForward()) *
				(axis.GetY() * moveSpeed * speedMultiplier * deltaTime);

	const F32             blendFactor = ComputeTiltBlendFactor(tiltAlignSpeed, deltaTime);
	const Quaternion<F32> alignedRotation = AlignTankToTerrain(
		owner->GetScene(),
		movement,
		smoothedUp,
		yawRotation * Vector3D<F32>::GetForward(),
		blendFactor);

	transform->SetWorldPosition(movement);
	transform->SetWorldRotation(alignedRotation);
}

void PlayerTankController::OnLateUpdate()
{
	const Transform* transform = GetOwner()->GetComponent<Transform>();
	if (!transform)
	{
		return;
	}

	if (Input::IsMouseButtonPressed(ButtonCode::LEFT))
	{
		Fire(transform->GetWorldRotation() * Vector3D<F32>::GetForward());
	}
}

void PlayerTankController::Fire(const Vector3D<F32>& direction)
{
	Scene*           scene = GetOwner()->GetScene();
	const Transform* transform = GetOwner()->GetComponent<Transform>();
	if (!scene || !transform)
	{
		return;
	}

	if (!projectileMesh || !projectileMaterial)
	{
		return;
	}

	const Vector3D<F32>   position = transform->GetWorldPosition() + transform->GetWorldRotation() * muzzleOffset;
	const Vector3D<F32>   up = Vector3D<F32>::GetUp();
	const Vector3D<F32>   shotUp = std::abs(direction.Dot(up)) > 0.99f ? Vector3D<F32>::GetForward() : up;
	const Quaternion<F32> aimRotation = Quaternion<F32>::LookRotation(direction, shotUp);
	const Vector3D<F32>   shotDirection = aimRotation * Vector3D<F32>::GetForward();
	const Quaternion<F32> projectileRotation = Quaternion<F32>::Euler(90.0f, 0.0f, 0.0f) * aimRotation;

	GameObject* projectile = scene->Instantiate(position, projectileRotation);
	projectile->SetName("Player Projectile");
	projectile->SetTag("PlayerProjectile");
	projectile->GetComponent<Transform>()->SetLocalScale(Vector3D<F32>(5.0f, 5.0f, 5.0f));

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
}
