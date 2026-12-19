/**
 * @file
 * @brief 적 전차의 지형 이동, 조준 및 발사 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "EnemyTankController.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Utilities.hpp"

#include "BuildingCollisionResolver.hpp"

#include "ProjectileController.hpp"
#include "TargetTracker.hpp"

using namespace TUK;

void EnemyTankController::OnStart(SystemContext&)
{
	Transform* transform = GetTransform();
	BindTankModel(*transform);

	Vector3D<F32>         position = transform->GetWorldPosition();
	const Quaternion<F32> alignedRotation = AlignToTerrain(position, wanderDirection, 1.0f);
	transform->SetWorldPosition(position);
	transform->SetWorldRotation(alignedRotation);
}

void EnemyTankController::SetProjectileAssets(const MeshAsset* mesh, const MaterialAsset* material) noexcept
{
	projectileMesh = mesh;
	projectileMaterial = material;
}

void EnemyTankController::OnUpdate(SystemContext& context)
{
	Transform* transform = GetTransform();

	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32           deltaTime = timeSubsystem->GetDeltaTime();
	const Vector3D<F32> position = transform->GetWorldPosition();
	Vector3D<F32>       direction = wanderDirection;
	F32                 movementDistance = moveSpeed * deltaTime;

	const TargetTracker* targetTracker = GetComponent<TargetTracker>();
	const Actor*         player = targetTracker ? targetTracker->GetTarget() : nullptr;
	const Transform*     playerTransform = player ? player->GetTransform() : nullptr;
	if (playerTransform)
	{
		Vector3D<F32> offset = playerTransform->GetWorldPosition() - position;
		offset.SetY(0.0f);

		const F32 distance = offset.GetMagnitude();
		const F32 engagementRange = attackRange * ENGAGEMENT_RANGE_RATIO;
		const F32 chaseMultiplier = distance > attackRange ? OUT_OF_RANGE_CHASE_MULTIPLIER : CHASE_SPEED_MULTIPLIER;
		const F32 chaseDistance = moveSpeed * chaseMultiplier * deltaTime;
		movementDistance = std::min(chaseDistance, std::max(0.0f, distance - engagementRange));
		if (!offset.IsZero())
		{
			direction = offset / distance;
		}
	}
	else
	{
		wanderTimeRemaining -= deltaTime;
		if (wanderTimeRemaining <= 0.0f)
		{
			ChooseWanderDirection();
		}

		direction = wanderDirection;
	}

	const Quaternion<F32> previousRotation = transform->GetWorldRotation();
	const Quaternion<F32> heading = Quaternion<F32>::RotateTowards(
		ExtractHorizontalYawRotation(previousRotation),
		Quaternion<F32>::LookRotation(direction, Vector3D<F32>::GetUp()),
		HULL_TURN_SPEED * deltaTime);

	const Vector3D<F32> forward = heading * Vector3D<F32>::GetForward();
	const F32           alignment = std::max(0.0f, forward.Dot(direction));
	Vector3D<F32> nextPosition = position + forward * (movementDistance * alignment);
	if (const PhysicsSubsystem* physics = context.GetAppSubsystem<PhysicsSubsystem>())
	{
		constexpr F32 ENEMY_TANK_COLLISION_RADIUS = 3.6f;
		constexpr F32 ENEMY_TANK_COLLISION_TOP = 4.5f;
		const BuildingCollisionResolver* buildingCollision = GetComponent<BuildingCollisionResolver>();
		const bool                       hitBuilding =
			buildingCollision && buildingCollision->Resolve(
			*physics,
			nextPosition,
			ENEMY_TANK_COLLISION_RADIUS,
			0.0f,
			ENEMY_TANK_COLLISION_TOP);
		if (hitBuilding && !playerTransform)
		{
			ChooseWanderDirection();
		}
	}

	const bool hitSteepSlope = ResolveTerrainSlope(position, nextPosition);
	if (hitSteepSlope && !playerTransform)
	{
		ChooseWanderDirection();
	}

	const F32             blendFactor = ComputeTiltBlendFactor(tiltAlignSpeed, deltaTime);
	const Quaternion<F32> alignedRotation = AlignToTerrain(nextPosition, forward, blendFactor);

	transform->SetWorldRotation(alignedRotation);
	transform->SetWorldPosition(nextPosition);
	AdvanceTreads(nextPosition - position, previousRotation, alignedRotation, deltaTime);
}

void EnemyTankController::OnLateUpdate(SystemContext& context)
{
	const Transform*     transform = GetTransform();
	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 deltaTime = timeSubsystem->GetDeltaTime();
	fireTimeRemaining = std::max(0.0f, fireTimeRemaining - deltaTime);

	const TargetTracker* targetTracker = GetComponent<TargetTracker>();
	const Actor*         attackTarget = targetTracker ? targetTracker->GetTarget() : nullptr;
	const Transform*     targetTransform = attackTarget ? attackTarget->GetTransform() : nullptr;
	const F32            yawStep = TURRET_TURN_SPEED * deltaTime;
	const F32            pitchStep = GUN_TURN_SPEED * deltaTime;
	if (!targetTransform)
	{
		AimTowards(nullptr, yawStep, pitchStep, MAX_GUN_DEPRESSION);
		return;
	}

	const Vector3D<F32> targetPosition = targetTransform->GetWorldPosition();
	const Vector3D<F32> aimPosition = targetPosition + aimOffset;
	const Transform*    barrel = GetBarrel();
	const Vector3D<F32> muzzlePosition =
		barrel ? barrel->TransformPoint(ToBarrelLocal(muzzleOffset)) : transform->TransformPoint(muzzleOffset);
	const Vector3D<F32> desiredDirection =
		ComputeBallisticDirection(muzzlePosition, aimPosition, projectileSpeed, projectileGravity);
	AimTowardsDirection(desiredDirection, yawStep, pitchStep, MAX_GUN_DEPRESSION);

	if (fireTimeRemaining > 0.0f)
	{
		return;
	}

	const Vector3D<F32> offset = targetPosition - transform->GetWorldPosition();
	if (offset.GetSqrMagnitude() > attackRange * attackRange)
	{
		return;
	}

	Vector3D<F32> horizontalOffset = offset;
	horizontalOffset.SetY(0.0f);
	if (!horizontalOffset.IsZero())
	{
		Vector3D<F32> hullForward = transform->GetForward();
		hullForward.SetY(0.0f);
		if (!hullForward.IsZero() && hullForward.GetNormalized().Dot(horizontalOffset.GetNormalized()) < MIN_HULL_FIRE_ALIGNMENT)
		{
			return;
		}
	}

	const Vector3D<F32> aimOffsetFromMuzzle = aimPosition - muzzlePosition;
	if (aimOffsetFromMuzzle.IsZero())
	{
		return;
	}

	const Vector3D<F32> shotDirection = barrel ? barrel->GetForward() : transform->GetForward();
	if (shotDirection.Dot(desiredDirection) < MIN_FIRE_ALIGNMENT)
	{
		return;
	}

	Fire(muzzlePosition, shotDirection);
	fireTimeRemaining = fireInterval;
}

void EnemyTankController::ChooseWanderDirection()
{
	const F32 angle = Random::RandFloat(0.0f, 360.0f);
	wanderDirection = Quaternion<F32>::Euler(0.0f, angle, 0.0f) * Vector3D<F32>::GetForward();
	wanderTimeRemaining = wanderInterval;
}

void EnemyTankController::Fire(const Vector3D<F32>& position, const Vector3D<F32>& direction)
{
	if (!projectileMesh || !projectileMaterial)
	{
		return;
	}

	WorldBase* world = GetWorld();

	const Quaternion<F32> aimRotation = ProjectileController::ComputeAimRotation(direction);
	const Vector3D<F32>   shotDirection = aimRotation * Vector3D<F32>::GetForward();
	const Quaternion<F32> projectileRotation = Quaternion<F32>::Euler(90.0f, 0.0f, 0.0f) * aimRotation;

	Actor* projectile = world->Instantiate(position, projectileRotation);
	projectile->SetName("Enemy Projectile");
	projectile->SetTag("EnemyProjectile");
	projectile->GetTransform()->SetLocalScale(ProjectileController::SampleVisualScale());

	MeshRenderer* renderer = projectile->AddComponent<MeshRenderer>();
	renderer->SetMesh(projectileMesh);
	renderer->SetMaterial(projectileMaterial);
	renderer->SetColor(ColorRGBA<F32>(1.0f, 0.3f, 0.2f, 1.0f));

	ProjectileController* controller = projectile->AddComponent<ProjectileController>();
	controller->SetLaunchPosition(position);
	controller->SetLaunchDirection(shotDirection);
	controller->SetMoveSpeed(projectileSpeed);
	controller->SetGravity(projectileGravity);
	controller->SetTerrainExplosionSize(SHELL_TERRAIN_EXPLOSION_SIZE);
	controller->SetTargetExplosionSize(SHELL_TARGET_EXPLOSION_SIZE);
	controller->SetTerrainScorchSize(SHELL_TERRAIN_SCORCH_SIZE);
	controller->SetImpactScorchSize(SHELL_IMPACT_SCORCH_SIZE);
	controller->SetLifetime(projectileLifetime);
	controller->SetTargetTag("Player");

	ProjectileController::SpawnMuzzleSmoke(world, position, shotDirection);
	TriggerFireAnimation();
}
