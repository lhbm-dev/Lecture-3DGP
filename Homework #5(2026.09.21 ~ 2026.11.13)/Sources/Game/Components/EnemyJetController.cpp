/**
 * @file
 * @brief 적 전투기의 순찰 방향 선택, 추적 기동과 발사체 생성 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "EnemyJetController.hpp"

#include "../Core/Assets.hpp"
#include "../Core/Time.hpp"

#include "Framework/Graphics.hpp"
#include "Framework/Resources.hpp"

#include "ProjectileController.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 소유 게임 오브젝트가 속한 씬에서 유효한 지형 컴포넌트를 찾습니다.
	 * @param[in] owner 지형을 조회할 컴포넌트의 소유 오브젝트
	 * @return 유효한 지형 컴포넌트, 없으면 nullptr
	 */
	[[nodiscard]] const Terrain* FindValidTerrain(const GameObject* owner) noexcept
	{
		if (!owner)
		{
			return nullptr;
		}

		const Scene* scene = owner->GetScene();
		if (!scene)
		{
			return nullptr;
		}

		const GameObject* terrainObject = scene->FindGameObjectByTag("Terrain");
		if (!terrainObject)
		{
			return nullptr;
		}

		const Terrain* terrain = terrainObject->GetComponent<Terrain>();
		return terrain && terrain->IsValid() ? terrain : nullptr;
	}
}

void EnemyJetController::OnStart()
{
	SelectRandomDirection();
	projectileMesh = Assets::LoadAsset<MeshAsset>("Resources/Meshes/SM_Bullet_01/SM_Bullet_01.tukmesh");
	projectileMaterial = Assets::LoadAsset<MaterialAsset>("Resources/Materials/Bullets_M.tukmat");
}

void EnemyJetController::OnUpdate()
{
	GameObject* owner = GetOwner();
	ASSERT_FMT(owner, "EnemyJetController 컴포넌트가 부착된 게임 오브젝트를 찾을 수 없습니다.");

	Transform* transform = owner->GetComponent<Transform>();
	if (!transform)
	{
		LOG_ERROR("유효한 Transform 컴포넌트를 찾을 수 없습니다.");
		return;
	}

	UpdateTarget();

	const F32           deltaTime = Time::GetDeltaTime();
	const Vector3D<F32> position = transform->GetWorldPosition();
	bool                isChasing = false;

	const GameObject* player = GetTarget();
	const Transform*  playerTransform = player ? player->GetComponent<Transform>() : nullptr;
	if (playerTransform)
	{
		const Vector3D<F32> direction = playerTransform->GetWorldPosition() - position;
		isChasing = true;
		if (!direction.IsZero())
		{
			const Vector3D<F32> forward = direction.GetNormalized();
			const Vector3D<F32> up = std::abs(forward.Dot(Vector3D<F32>::GetUp())) > 0.99f ? Vector3D<F32>::GetForward()
																						   : Vector3D<F32>::GetUp();
			targetRotation = Quaternion<F32>::LookRotation(forward, up);
		}
	}

	if (isChasing)
	{
		directionChangeTimeRemaining = 0.0f;
	}
	else
	{
		directionChangeTimeRemaining -= deltaTime;
		if (directionChangeTimeRemaining <= 0.0f)
		{
			SelectRandomDirection();
		}
	}

	const Quaternion<F32> rotation =
		Quaternion<F32>::RotateTowards(transform->GetWorldRotation(), targetRotation, rotationSpeed * deltaTime);
	const Vector3D<F32> forward = rotation * Vector3D<F32>::GetForward();
	Vector3D<F32>       nextPosition = position + forward * (moveSpeed * deltaTime);

	if (const Terrain* terrain = FindValidTerrain(owner))
	{
		const F32 terrainHeight = terrain->SampleHeightAtWorldPosition(nextPosition);
		const F32 minAllowedY = terrainHeight + minAltitude;
		if (nextPosition.GetY() < minAllowedY)
		{
			nextPosition.SetY(minAllowedY);

			Vector3D<F32> climbDirection = forward;
			climbDirection.SetY(std::max(0.3f, std::abs(climbDirection.GetY()) + 0.2f));
			climbDirection.Normalize();
			targetRotation = Quaternion<F32>::LookRotation(climbDirection, Vector3D<F32>::GetUp());
		}
	}

	transform->SetWorldRotation(rotation);
	transform->SetWorldPosition(nextPosition);
}

void EnemyJetController::OnLateUpdate()
{
	const Transform* transform = GetOwner()->GetComponent<Transform>();
	if (!transform)
	{
		return;
	}

	fireTimeRemaining = std::max(0.0f, fireTimeRemaining - Time::GetDeltaTime());
	if (fireTimeRemaining > 0.0f)
	{
		return;
	}

	const GameObject* attackTarget = GetTarget();
	const Transform*  targetTransform = attackTarget ? attackTarget->GetComponent<Transform>() : nullptr;
	if (!targetTransform)
	{
		return;
	}

	const Vector3D<F32> offset = targetTransform->GetWorldPosition() - transform->GetWorldPosition();
	if (offset.GetSqrMagnitude() > attackRange * attackRange)
	{
		return;
	}

	const Vector3D<F32> muzzlePosition = transform->GetWorldPosition() + transform->GetWorldRotation() * muzzleOffset;
	const Vector3D<F32> aimPosition = targetTransform->GetWorldPosition();
	const Vector3D<F32> direction = aimPosition - muzzlePosition;
	if (direction.IsZero())
	{
		return;
	}

	Fire(direction.GetNormalized());
	fireTimeRemaining = fireInterval;
}

GameObject* EnemyJetController::GetTarget() const noexcept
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

void EnemyJetController::SelectRandomDirection()
{
	const F32 yaw = Random::RandFloat(-std::numbers::pi_v<F32>, std::numbers::pi_v<F32>);
	F32       minHeightRatio = -0.5f;

	const GameObject* owner = GetOwner();
	const Terrain*    terrain = FindValidTerrain(owner);
	const Transform*  transform = owner ? owner->GetComponent<Transform>() : nullptr;
	if (terrain && transform)
	{
		const F32 currentY = transform->GetWorldPosition().GetY();
		const F32 terrainY = terrain->SampleHeightAtWorldPosition(transform->GetWorldPosition());
		if (currentY <= terrainY + minAltitude * 1.5f)
		{
			minHeightRatio = 0.1f;
		}
	}

	const F32           height = Random::RandFloat(minHeightRatio, 1.0f);
	const F32           horizontal = std::sqrt(std::max(0.0f, 1.0f - height * height));
	const Vector3D<F32> direction(horizontal * std::sin(yaw), height, horizontal * std::cos(yaw));

	targetRotation = Quaternion<F32>::LookRotation(direction, Vector3D<F32>::GetUp());
	directionChangeTimeRemaining = directionChangeInterval;
}

void EnemyJetController::UpdateTarget()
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

void EnemyJetController::Fire(const Vector3D<F32>& direction)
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
		GameObject*           projectile = scene->Instantiate(position, projectileRotation);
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
