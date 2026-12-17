/**
 * @file
 * @brief 발사체 이동, 명중 판정과 피격 대상 처리 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ProjectileController.hpp"

#ifdef _DEBUG
	#include <algorithm>
	#include <array>
#endif

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Utilities.hpp"

#include "../Worlds/World_LevelBase.hpp"

#include "ExplosionEffect.hpp"
#include "HealthComponent.hpp"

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

void ProjectileController::SpawnMuzzleSmoke(
	WorldBase* world,
	const Vector3D<F32>& position,
	const Vector3D<F32>& direction)
{
	if (World_LevelBase* level = dynamic_cast<World_LevelBase*>(world))
	{
		level->SpawnMuzzleSmoke(position, direction);
	}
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

	const Vector3D<F32> previousPosition = ComputePositionAt(previousTime);
	const Vector3D<F32> position = ComputePositionAt(elapsedTime);
	const Vector3D<F32> stepDelta = position - previousPosition;
	const F32           stepDistance = stepDelta.GetMagnitude();
	const Vector3D<F32> stepDirection = stepDistance > Mathf::EPSILON ? stepDelta / stepDistance : launchDirection;

	const PhysicsSubsystem* physics = context.GetAppSubsystem<PhysicsSubsystem>();
	ASSERT_FMT(physics, "PhysicsSubsystem을 찾을 수 없습니다.");

	RaycastHit nearestHit{};
	if (!targetTag.empty() && stepDistance > Mathf::EPSILON)
	{
		const auto isProjectileTarget = [this](const Collider* collider)
		{
			const Actor* hitActor = collider->GetOwner();
			return hitActor->CompareTag(targetTag) || hitActor->CompareTag("Terrain") || hitActor->CompareTag("Building");
		};

		static_cast<void>(physics->Raycast(
			Ray{ .origin = previousPosition, .direction = stepDirection },
			nearestHit,
			stepDistance,
			LayerMask(LayerMask::ALL),
			isProjectileTarget));
	}

	if (!nearestHit.actor)
	{
		Transform* transform = GetTransform();
		transform->SetWorldPosition(position);

		const Vector3D<F32> currentVelocity = ComputeVelocityAt(elapsedTime);
		if (currentVelocity.GetSqrMagnitude() > Mathf::EPSILON)
		{
			const Quaternion<F32> aimRotation = ComputeAimRotation(currentVelocity.GetNormalized());
			transform->SetWorldRotation(Quaternion<F32>::Euler(90.0f, 0.0f, 0.0f) * aimRotation);
		}

		if (elapsedTime >= lifetime)
		{
			owner->Destroy();
		}

		return;
	}

	if (nearestHit.actor->CompareTag("Terrain"))
	{
		if (DecalProjector* decals = nearestHit.actor->GetComponent<DecalProjector>())
		{
			if (AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>())
			{
				const TextureAsset* scorchTexture = assets->LoadAsset<TextureAsset>("Content/Textures/RetroDecals/RetroImpactScorch.dds");
				decals->Project(scorchTexture, nearestHit.point, terrainScorchSize);
			}
		}

		static_cast<void>(SpawnExplosionBillboard(context, GetWorld(), nearestHit.point, terrainExplosionSize));
		owner->Destroy();
		return;
	}

	if (nearestHit.actor->CompareTag("Building"))
	{
		bool hasBuildingDied = false;
		if (HealthComponent* health = nearestHit.actor->GetComponent<HealthComponent>())
		{
			health->TakeDamage(damage);
			hasBuildingDied = nearestHit.actor->IsDestroyed();
		}

		if (!hasBuildingDied)
		{
			if (World_LevelBase* level = dynamic_cast<World_LevelBase*>(GetWorld()))
			{
				level->AddImpactScorch(nearestHit.actor, Ray{ .origin = previousPosition, .direction = stepDirection }, impactScorchSize);
			}

			static_cast<void>(SpawnExplosionBillboard(context, GetWorld(), nearestHit.point, terrainExplosionSize));
		}

		owner->Destroy();
		return;
	}

	bool hasActorDied = false;
	if (HealthComponent* health = nearestHit.actor->GetComponent<HealthComponent>())
	{
		health->TakeDamage(damage);
		hasActorDied = nearestHit.actor->IsDestroyed();
		if (nearestHit.actor->CompareTag("Player") || nearestHit.actor->CompareTag("Enemy"))
		{
			if (World_LevelBase* level = dynamic_cast<World_LevelBase*>(GetWorld()))
			{
				level->AddImpactScorch(nearestHit.actor, Ray{ .origin = previousPosition, .direction = stepDirection }, impactScorchSize);
			}
		}

		LOG_INFO("대상 피격: 이름={}, 현재 체력={}", nearestHit.actor->GetName(), health->GetHealth());
	}
	else
	{
		nearestHit.actor->Destroy();
	}

	if (!hasActorDied)
	{
		static_cast<void>(SpawnExplosionBillboard(context, GetWorld(), nearestHit.point, targetExplosionSize));
	}

	LOG_INFO(
		"발사체 명중: 발사체 이름={}, 태그={}; 대상 이름={}, 태그={}",
		owner->GetName(),
		owner->GetTag(),
		nearestHit.actor->GetName(),
		nearestHit.actor->GetTag());

	owner->Destroy();
}

Vector3D<F32> ProjectileController::ComputePositionAt(F32 time) const noexcept
{
	Vector3D<F32> position = launchPosition + launchDirection * (moveSpeed * time);
	position.SetY(position.GetY() + 0.5f * gravity * time * time);
	return position;
}

Vector3D<F32> ProjectileController::ComputeVelocityAt(F32 time) const noexcept
{
	Vector3D<F32> velocity = launchDirection * moveSpeed;
	velocity.SetY(velocity.GetY() + gravity * time);
	return velocity;
}

#ifdef _DEBUG
void ProjectileController::OnDrawGizmos(SystemContext& context)
{
	if (!debugGizmoEnabled)
	{
		return;
	}

	if (!debugGizmoMaterial)
	{
		if (AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>())
		{
			debugGizmoMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/DebugCollider.tukmat");
		}
	}

	if (!debugGizmoMaterial)
	{
		return;
	}

	RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
	if (!renderSubsystem)
	{
		return;
	}

	GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();

	constexpr F32                      MUZZLE_HALF = 0.65f;
	const std::array<Vector3D<F32>, 6> muzzleCross{
		launchPosition + Vector3D<F32>{ -MUZZLE_HALF, 0.0f, 0.0f },
		launchPosition + Vector3D<F32>{ MUZZLE_HALF, 0.0f, 0.0f },
		launchPosition + Vector3D<F32>{ 0.0f, -MUZZLE_HALF, 0.0f },
		launchPosition + Vector3D<F32>{ 0.0f, MUZZLE_HALF, 0.0f },
		launchPosition + Vector3D<F32>{ 0.0f, 0.0f, -MUZZLE_HALF },
		launchPosition + Vector3D<F32>{ 0.0f, 0.0f, MUZZLE_HALF }
	};
	const ColorRGBA<F32> MUZZLE_COLOR{ 1.0f, 0.92f, 0.25f, 1.0f };
	MeshRenderer::DrawDebugLines(commandBuffer, debugGizmoMaterial, MUZZLE_COLOR, muzzleCross);

	if (elapsedTime > 0.001f)
	{
		constexpr U32                                TRAIL_SEGMENTS = 10;
		std::array<Vector3D<F32>, TRAIL_SEGMENTS * 2> trailVertices{};
		for (U32 segment = 0; segment < TRAIL_SEGMENTS; ++segment)
		{
			const F32 t0 = elapsedTime * (static_cast<F32>(segment) / static_cast<F32>(TRAIL_SEGMENTS));
			const F32 t1 = elapsedTime * (static_cast<F32>(segment + 1) / static_cast<F32>(TRAIL_SEGMENTS));
			trailVertices[segment * 2] = ComputePositionAt(t0);
			trailVertices[segment * 2 + 1] = ComputePositionAt(t1);
		}

		const ColorRGBA<F32> TRAIL_COLOR{ 0.55f, 1.0f, 0.30f, 1.0f };
		MeshRenderer::DrawDebugLines(commandBuffer, debugGizmoMaterial, TRAIL_COLOR, trailVertices);
	}

	const F32 endTime = std::min(lifetime, elapsedTime + 1.5f);
	if (endTime > elapsedTime + 0.001f)
	{
		constexpr U32                                    PREDICT_SEGMENTS = 14;
		std::array<Vector3D<F32>, PREDICT_SEGMENTS * 2> predictVertices{};
		const F32                                        span = endTime - elapsedTime;
		for (U32 segment = 0; segment < PREDICT_SEGMENTS; ++segment)
		{
			const F32 t0 = elapsedTime + span * (static_cast<F32>(segment) / static_cast<F32>(PREDICT_SEGMENTS));
			const F32 t1 = elapsedTime + span * (static_cast<F32>(segment + 1) / static_cast<F32>(PREDICT_SEGMENTS));
			predictVertices[segment * 2] = ComputePositionAt(t0);
			predictVertices[segment * 2 + 1] = ComputePositionAt(t1);
		}

		const ColorRGBA<F32> PREDICT_COLOR{ 0.20f, 0.92f, 1.0f, 1.0f };
		MeshRenderer::DrawDebugLines(commandBuffer, debugGizmoMaterial, PREDICT_COLOR, predictVertices);
	}
}
#endif
