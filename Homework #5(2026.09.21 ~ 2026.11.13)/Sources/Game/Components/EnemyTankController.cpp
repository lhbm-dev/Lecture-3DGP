/**
 * @file
 * @brief 적 전차의 배회 방향 선택, 포탑 조준과 포탄 발사 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "EnemyTankController.hpp"

#include "../Core/Assets.hpp"
#include "../Core/Time.hpp"

#include "Framework/Graphics.hpp"
#include "Framework/Resources.hpp"

#include "ProjectileController.hpp"
#include "TerrainAlignment.hpp"

using namespace TUK;

void EnemyTankController::OnStart()
{
	projectileMesh = Assets::LoadAsset<MeshAsset>("Resources/Meshes/SM_Bullet_01/SM_Bullet_01.tukmesh");
	projectileMaterial = Assets::LoadAsset<MaterialAsset>("Resources/Materials/Bullets_M.tukmat");

	if (GameObject* owner = GetOwner())
	{
		if (Transform* transform = owner->GetComponent<Transform>())
		{
			Vector3D<F32>         position = transform->GetWorldPosition();
			const Quaternion<F32> alignedRotation =
				AlignTankToTerrain(owner->GetScene(), position, smoothedUp, wanderDirection, 1.0f);
			transform->SetWorldPosition(position);
			transform->SetWorldRotation(alignedRotation);
		}
	}
}

void EnemyTankController::OnUpdate()
{
	GameObject* owner = GetOwner();
	ASSERT_FMT(owner, "EnemyTankController 컴포넌트가 부착된 게임 오브젝트를 찾을 수 없습니다.");

	Transform* transform = owner->GetComponent<Transform>();
	if (!transform)
	{
		LOG_ERROR("유효한 Transform 컴포넌트를 찾을 수 없습니다.");
		return;
	}

	UpdateTarget();

	const F32           deltaTime = Time::GetDeltaTime();
	const Vector3D<F32> position = transform->GetWorldPosition();
	Vector3D<F32>       direction = wanderDirection;
	F32                 movementDistance = moveSpeed * deltaTime;
	bool                isChasing = false;

	const GameObject* player = GetTarget();
	const Transform*  playerTransform = player ? player->GetComponent<Transform>() : nullptr;
	if (playerTransform)
	{
		Vector3D<F32> offset = playerTransform->GetWorldPosition() - position;
		offset.SetY(0.0f);
		const F32 distance = offset.GetMagnitude();
		isChasing = true;
		movementDistance = std::min(movementDistance, distance);
		if (!offset.IsZero())
		{
			direction = offset / distance;
		}
	}

	if (!isChasing)
	{
		wanderTimeRemaining -= deltaTime;
		if (wanderTimeRemaining <= 0.0f)
		{
			ChooseWanderDirection();
		}

		direction = wanderDirection;
	}

	Vector3D<F32>         nextPosition = position + direction * movementDistance;
	const F32             blendFactor = ComputeTiltBlendFactor(tiltAlignSpeed, deltaTime);
	const Quaternion<F32> alignedRotation =
		AlignTankToTerrain(owner->GetScene(), nextPosition, smoothedUp, direction, blendFactor);

	transform->SetWorldRotation(alignedRotation);
	transform->SetWorldPosition(nextPosition);
}

void EnemyTankController::OnLateUpdate()
{
	const Transform* transform = GetOwner()->GetComponent<Transform>();
	if (!transform)
	{
		return;
	}

	fireTimeRemaining = std::max(0.0f, fireTimeRemaining - Time::GetDeltaTime());

	const GameObject* attackTarget = GetTarget();
	const Transform*  targetTransform = attackTarget ? attackTarget->GetComponent<Transform>() : nullptr;
	if (!targetTransform)
	{
		return;
	}

	if (fireTimeRemaining > 0.0f)
	{
		return;
	}

	const Vector3D<F32> offset = targetTransform->GetWorldPosition() - transform->GetWorldPosition();
	if (offset.GetSqrMagnitude() > attackRange * attackRange)
	{
		return;
	}

	const Vector3D<F32> muzzlePosition = transform->GetWorldPosition() + transform->GetWorldRotation() * muzzleOffset;
	const Vector3D<F32> aimPosition = targetTransform->GetWorldPosition() + aimOffset;
	const Vector3D<F32> direction = aimPosition - muzzlePosition;
	if (direction.IsZero())
	{
		return;
	}

	Fire(direction.GetNormalized());
	fireTimeRemaining = fireInterval;
}

GameObject* EnemyTankController::GetTarget() const noexcept
{
	const Scene* scene = GetOwner()->GetScene();
	if (!target || !scene)
	{
		return nullptr;
	}

	for (const GameObject* gameObject : scene->GetObjects())
	{
		if (gameObject != target)
		{
			continue;
		}

		const bool isValidPlayer =
			!gameObject->IsDestroyed() && gameObject->IsEnabled() && gameObject->CompareTag("Player");
		return isValidPlayer ? target : nullptr;
	}

	return nullptr;
}

void EnemyTankController::ChooseWanderDirection()
{
	const F32 angle = Random::RandFloat(0.0f, 360.0f);
	wanderDirection = Quaternion<F32>::Euler(0.0f, angle, 0.0f) * Vector3D<F32>::GetForward();
	wanderTimeRemaining = wanderInterval;
}

void EnemyTankController::UpdateTarget()
{
	const Transform* transform = GetOwner()->GetComponent<Transform>();
	Scene*           scene = GetOwner()->GetScene();
	if (!transform || !scene)
	{
		target = nullptr;
		return;
	}

	target = GetTarget();
	if (target)
	{
		const Transform* targetTransform = target->GetComponent<Transform>();
		if (!targetTransform ||
			(targetTransform->GetWorldPosition() - transform->GetWorldPosition()).GetSqrMagnitude() >
				releaseRange * releaseRange)
		{
			target = nullptr;
		}
	}

	if (target)
	{
		return;
	}

	GameObject*      player = scene->FindGameObjectByTag("Player");
	const Transform* playerTransform = player ? player->GetComponent<Transform>() : nullptr;
	if (!playerTransform || !player->IsEnabled())
	{
		return;
	}

	const F32 sqrDistance = (playerTransform->GetWorldPosition() - transform->GetWorldPosition()).GetSqrMagnitude();
	if (sqrDistance <= detectionRange * detectionRange)
	{
		target = player;
	}
}

void EnemyTankController::Fire(const Vector3D<F32>& direction)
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

	for (I32 index = -1; index <= 1; ++index)
	{
		const Quaternion<F32> rotation =
			aimRotation * Quaternion<F32>::Euler(0.0f, static_cast<F32>(index) * barrageAngle, 0.0f);
		const Vector3D<F32>   shotDirection = rotation * Vector3D<F32>::GetForward();
		const Quaternion<F32> projectileRotation = Quaternion<F32>::Euler(90.0f, 0.0f, 0.0f) * rotation;

		GameObject* projectile = scene->Instantiate(position, projectileRotation);
		projectile->SetName("Enemy Projectile");
		projectile->SetTag("EnemyProjectile");
		projectile->GetComponent<Transform>()->SetLocalScale(Vector3D<F32>(5.0f, 5.0f, 5.0f));

		MeshRenderer* renderer = projectile->AddComponent<MeshRenderer>();
		renderer->SetMesh(projectileMesh);
		renderer->SetMaterial(projectileMaterial);
		renderer->SetColor(ColorRGBA<F32>(1.0f, 0.3f, 0.2f, 1.0f));

		ProjectileController* controller = projectile->AddComponent<ProjectileController>();
		controller->SetLaunchPosition(position);
		controller->SetLaunchDirection(shotDirection);
		controller->SetMoveSpeed(projectileSpeed);
		controller->SetLifetime(projectileLifetime);
		controller->SetTargetTag("Player");
	}
}
