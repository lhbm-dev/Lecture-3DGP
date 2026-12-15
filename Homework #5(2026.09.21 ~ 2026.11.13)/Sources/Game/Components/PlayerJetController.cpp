/**
 * @file
 * @brief 플레이어 전투기의 입력 바인딩, 비행 기동과 발사체 생성 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerJetController.hpp"

#include "../Core/Assets.hpp"
#include "../Core/Input.hpp"
#include "../Core/Time.hpp"

#include "Framework/Graphics.hpp"
#include "Framework/Resources.hpp"

#include "ProjectileController.hpp"

using namespace TUK;

void PlayerJetController::OnStart()
{
	if (InputAction* moveAction = Input::GetAction("Move"))
	{
		moveListenerId =
			moveAction->OnPerformed().AddListener(std::bind_front(&PlayerJetController::OnMovePerformed, this));
	}

	projectileMesh = Assets::LoadAsset<MeshAsset>("Resources/Meshes/SM_Bullet_01/SM_Bullet_01.tukmesh");
	projectileMaterial = Assets::LoadAsset<MaterialAsset>("Resources/Materials/Bullets_M.tukmat");
}

void PlayerJetController::OnUpdate()
{
	const Vector2D<I32> mouseDelta = Input::GetMousePositionDelta();
	if (mouseDelta.GetX() == 0 && mouseDelta.GetY() == 0)
	{
		return;
	}

	GameObject* owner = GetOwner();
	ASSERT_FMT(owner, "PlayerJetController 컴포넌트가 부착된 게임 오브젝트를 찾을 수 없습니다.");

	Transform* transform = owner->GetComponent<Transform>();
	if (!transform)
	{
		LOG_ERROR("유효한 Transform 컴포넌트를 찾을 수 없습니다.");
		return;
	}

	const F32             pitch = static_cast<F32>(mouseDelta.GetY()) * rotationSpeed;
	const F32             yaw = static_cast<F32>(mouseDelta.GetX()) * rotationSpeed;
	const Quaternion<F32> rotation = Quaternion<F32>::Euler(pitch, yaw, 0.0f) * transform->GetWorldRotation();
	transform->SetWorldRotation(rotation);
}

void PlayerJetController::OnLateUpdate()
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

void PlayerJetController::OnDestroy()
{
	if (moveListenerId != -1)
	{
		if (InputAction* moveAction = Input::GetAction("Move"))
		{
			moveAction->OnPerformed().RemoveListener(moveListenerId);
		}

		moveListenerId = -1;
	}
}

void PlayerJetController::OnMovePerformed(const InputActionContext& context)
{
	GameObject* owner = GetOwner();
	ASSERT_FMT(owner, "PlayerJetController 컴포넌트가 부착된 게임 오브젝트를 찾을 수 없습니다.");

	Transform* transform = owner->GetComponent<Transform>();
	if (!transform)
	{
		LOG_ERROR("유효한 Transform 컴포넌트를 찾을 수 없습니다.");
		return;
	}

	const Vector2D<F32>& axis = context.value;
	const F32            deltaTime = Time::GetDeltaTime();

	Vector3D<F32> direction(axis.GetX(), 0.0f, axis.GetY());
	if (direction.GetSqrMagnitude() > 1.0f)
	{
		direction.Normalize();
	}

	const F32             speedMultiplier = Input::IsKeyHeld(KeyCode::LEFT_SHIFT) ? boostMultiplier : 1.0f;
	const Quaternion<F32> rotation = transform->GetWorldRotation();
	const Vector3D<F32>   movement = rotation * direction * (moveSpeed * speedMultiplier * deltaTime);
	transform->SetWorldPosition(transform->GetWorldPosition() + movement);
}

void PlayerJetController::Fire(const Vector3D<F32>& direction)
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
