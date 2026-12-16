/**
 * @file
 * @brief 발사체 이동, 명중 판정과 피격 대상 처리 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ProjectileController.hpp"

#include <algorithm>
#include <cmath>

#include "Framework/Core.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Utilities.hpp"

#include "../Worlds/World_LevelBase.hpp"

#include "ExplosionEffect.hpp"
#include "HealthComponent.hpp"
#include "TerrainDecalRenderer.hpp"

using namespace TUK;

Quaternion<F32> ProjectileController::ComputeAimRotation(const Vector3D<F32>& direction) noexcept
{
	const Vector3D<F32> up = Vector3D<F32>::GetUp();
	const Vector3D<F32> shotUp = std::abs(direction.Dot(up)) > 0.99f ? Vector3D<F32>::GetForward() : up;
	return Quaternion<F32>::LookRotation(direction, shotUp);
}

Vector3D<F32> ProjectileController::SampleVisualScale()
{
	constexpr F32 MIN_SCALE = 6.0f;
	constexpr F32 MAX_SCALE = 8.0f;
	const F32     scale = Random::RandFloat(MIN_SCALE, MAX_SCALE);
	return Vector3D<F32>(scale, scale, scale);
}

void ProjectileController::OnStart([[maybe_unused]] SystemContext& context)
{
	elapsedTime = 0.0f;
}

void ProjectileController::OnUpdate(SystemContext& context)
{
	Actor*               owner = GetOwner();
	const F32            previousTime = elapsedTime;
	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 deltaTime = timeSubsystem->GetDeltaTime();
	elapsedTime = std::min(lifetime, elapsedTime + deltaTime);

	const Vector3D<F32> previousPosition = launchPosition + launchDirection * (moveSpeed * previousTime);
	const Vector3D<F32> position = launchPosition + launchDirection * (moveSpeed * elapsedTime);
	const F32           stepDistance = moveSpeed * (elapsedTime - previousTime);

	const PhysicsSubsystem* physics = context.GetAppSubsystem<PhysicsSubsystem>();
	ASSERT_FMT(physics, "PhysicsSubsystem을 찾을 수 없습니다.");

	RaycastHit nearestHit{};
	if (!targetTag.empty() && stepDistance > 0.0f)
	{
		const auto isProjectileTarget = [this](const Collider* collider)
		{
			const Actor* hitActor = collider->GetOwner();
			return hitActor->CompareTag(targetTag) || hitActor->CompareTag("Terrain");
		};

		static_cast<void>(physics->Raycast(
			Ray{ .origin = previousPosition, .direction = launchDirection },
			nearestHit,
			stepDistance,
			LayerMask(LayerMask::ALL),
			isProjectileTarget));
	}

	if (!nearestHit.actor)
	{
		GetTransform()->SetWorldPosition(position);

		if (elapsedTime >= lifetime)
		{
			owner->Destroy();
		}

		return;
	}

	if (nearestHit.actor->CompareTag("Terrain"))
	{
		if (TerrainDecalRenderer* decals = nearestHit.actor->GetComponent<TerrainDecalRenderer>())
		{
			constexpr F32 IMPACT_SCORCH_SIZE = 2.1f;
			decals->AddScorchMark(nearestHit.point, IMPACT_SCORCH_SIZE);
		}

		static_cast<void>(SpawnExplosionBillboard(context, GetWorld(), nearestHit.point, 5.0f));
		owner->Destroy();
		return;
	}

	bool hasEnemyDied = false;
	if (HealthComponent* health = nearestHit.actor->GetComponent<HealthComponent>())
	{
		health->TakeDamage(1);
		hasEnemyDied = nearestHit.actor->CompareTag("Enemy") && nearestHit.actor->IsDestroyed();
		if (nearestHit.actor->CompareTag("Player") || nearestHit.actor->CompareTag("Enemy"))
		{
			if (World_LevelBase* level = dynamic_cast<World_LevelBase*>(GetWorld()))
			{
				level->AddImpactScorch(nearestHit.actor, Ray{ .origin = previousPosition, .direction = launchDirection });
			}
		}

		LOG_INFO("대상 피격: 이름={}, 현재 체력={}", nearestHit.actor->GetName(), health->GetHealth());
	}
	else
	{
		nearestHit.actor->Destroy();
	}

	if (!hasEnemyDied)
	{
		static_cast<void>(SpawnExplosionBillboard(context, GetWorld(), nearestHit.point, 8.0f));
	}

	LOG_INFO(
		"발사체 명중: 발사체 이름={}, 태그={}; 대상 이름={}, 태그={}",
		owner->GetName(),
		owner->GetTag(),
		nearestHit.actor->GetName(),
		nearestHit.actor->GetTag());

	owner->Destroy();
}
