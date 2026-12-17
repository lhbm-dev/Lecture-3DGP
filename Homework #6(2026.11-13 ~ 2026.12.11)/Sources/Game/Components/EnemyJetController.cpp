/**
 * @file
 * @brief 적 비행체의 이동, 공격 대상 선택과 발사 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "EnemyJetController.hpp"

#include <algorithm>
#include <cmath>

#include "Framework/Core.hpp"
#include "Framework/Math.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Utilities.hpp"

#include "BuildingCollisionResolver.hpp"

#include "ProjectileController.hpp"
#include "TargetTracker.hpp"

using namespace TUK;

EnemyJetController::EnemyJetController(Actor* owner) noexcept
	: JetControllerBase(owner, DEFAULT_MOVE_SPEED, DEFAULT_ROTATION_SPEED, DEFAULT_MUZZLE_OFFSET)
{
}

void EnemyJetController::OnStart(SystemContext&)
{
	yawDegrees = Random::RandFloat(-180.0f, 180.0f);
	targetYawDegrees = yawDegrees;
	strafeDirection = Random::RandFloat(0.0f, 1.0f) < 0.5f ? -1.0f : 1.0f;
	strafeSwitchTimeRemaining = Random::RandFloat(3.5f, 6.5f);
	tiltPitchDegrees = 0.0f;
	tiltRollDegrees = 0.0f;
	currentVelocity = Vector3D<F32>::GetZero();

	GetTransform()->SetWorldRotation(Quaternion<F32>::Euler(0.0f, yawDegrees, 0.0f));
	SelectRandomDirection();
}

void EnemyJetController::OnUpdate(SystemContext& context)
{
	constexpr F32 RADIANS_TO_DEGREES = 180.0f / std::numbers::pi_v<F32>;

	Transform*           transform = GetTransform();
	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32           deltaTime = timeSubsystem->GetDeltaTime();
	const Vector3D<F32> position = transform->GetWorldPosition();
	const Terrain*      terrain = GetTerrain();
	const F32           altitudeCeiling = GetMaxAltitude();
	const F32           terrainY = terrain ? terrain->SampleHeightAtWorldPosition(position) : 0.0f;
	const F32           maxAllowedY = std::min(altitudeCeiling, terrainY + std::max(minAltitude + 10.0f, DEFAULT_MAX_ALTITUDE));
	const F32           minAllowedY = std::min(terrainY + minAltitude, maxAllowedY);

	const TargetTracker* targetTracker = GetComponent<TargetTracker>();
	const Actor*         player = targetTracker ? targetTracker->GetTarget() : nullptr;
	const Transform*     playerTransform = player ? player->GetTransform() : nullptr;
	if (Animator* animator = GetComponent<Animator>())
	{
		animator->SetBool("HasTarget", playerTransform != nullptr);
	}

	const F32     moveSpeed = GetMoveSpeed();
	F32           desiredYawDegrees = targetYawDegrees;
	F32           desiredY = std::clamp(terrainY + targetAltitude, minAllowedY, maxAllowedY);
	Vector3D<F32> desiredHorizontalVelocity = Vector3D<F32>::GetZero();

	if (playerTransform)
	{
		const Vector3D<F32> playerPosition = playerTransform->GetWorldPosition();
		Vector3D<F32>       toPlayer = playerPosition - position;
		toPlayer.SetY(0.0f);

		const F32 horizontalDistance = toPlayer.GetMagnitude();
		if (horizontalDistance > Mathf::EPSILON)
		{
			const Vector3D<F32> toPlayerDir = toPlayer / horizontalDistance;
			const Vector3D<F32> strafeRight = Vector3D<F32>::Cross(Vector3D<F32>::GetUp(), toPlayerDir).GetNormalized();
			desiredYawDegrees = std::atan2(toPlayerDir.GetX(), toPlayerDir.GetZ()) * RADIANS_TO_DEGREES;

			strafeSwitchTimeRemaining -= deltaTime;
			if (strafeSwitchTimeRemaining <= 0.0f)
			{
				strafeDirection = -strafeDirection;
				strafeSwitchTimeRemaining = Random::RandFloat(3.5f, 6.5f);
			}

			if (horizontalDistance > PREFERRED_COMBAT_DISTANCE + 8.0f)
			{
				desiredHorizontalVelocity = toPlayerDir * moveSpeed + strafeRight * (strafeDirection * 3.0f);
			}
			else if (horizontalDistance < MIN_COMBAT_DISTANCE)
			{
				desiredHorizontalVelocity =
					-toPlayerDir * (moveSpeed * 0.55f) + strafeRight * (strafeDirection * STRAFE_SPEED);
			}
			else
			{
				const F32 radialCorrection = std::clamp((horizontalDistance - PREFERRED_COMBAT_DISTANCE) * 0.4f, -4.0f, 4.0f);
				desiredHorizontalVelocity =
					toPlayerDir * radialCorrection + strafeRight * (strafeDirection * STRAFE_SPEED);
			}
		}

		desiredY = std::clamp(playerPosition.GetY(), minAllowedY, maxAllowedY);
		directionChangeTimeRemaining = 0.0f;
	}
	else
	{
		directionChangeTimeRemaining -= deltaTime;
		if (directionChangeTimeRemaining <= 0.0f)
		{
			SelectRandomDirection();
		}

		desiredYawDegrees = targetYawDegrees;
	}

	const F32             yawError = std::remainder(desiredYawDegrees - yawDegrees, 360.0f);
	const F32             maxYawStep = GetRotationSpeed() * deltaTime;
	yawDegrees = std::remainder(yawDegrees + std::clamp(yawError, -maxYawStep, maxYawStep), 360.0f);

	const Quaternion<F32> yawRotation = Quaternion<F32>::Euler(0.0f, yawDegrees, 0.0f);
	if (!playerTransform)
	{
		const Vector3D<F32> headingForward = yawRotation * Vector3D<F32>::GetForward();
		desiredHorizontalVelocity = headingForward * (moveSpeed * 0.75f);
	}

	const F32           desiredVerticalSpeed = std::clamp((desiredY - position.GetY()) * 1.5f, -VERTICAL_SPEED, VERTICAL_SPEED);
	const Vector3D<F32> desiredVelocity(
		desiredHorizontalVelocity.GetX(),
		desiredVerticalSpeed,
		desiredHorizontalVelocity.GetZ());

	const F32 velocityBlend = 1.0f - std::exp(-VELOCITY_SMOOTH_SPEED * std::max(0.0f, deltaTime));
	currentVelocity = Vector3D<F32>(
		Mathf::Lerp(currentVelocity.GetX(), desiredVelocity.GetX(), velocityBlend),
		Mathf::Lerp(currentVelocity.GetY(), desiredVelocity.GetY(), velocityBlend),
		Mathf::Lerp(currentVelocity.GetZ(), desiredVelocity.GetZ(), velocityBlend));

	Vector3D<F32> nextPosition = position + currentVelocity * deltaTime;
	if (const PhysicsSubsystem* physics = context.GetAppSubsystem<PhysicsSubsystem>())
	{
		constexpr F32 ENEMY_HELI_COLLISION_RADIUS = 3.5f;
		constexpr F32 ENEMY_HELI_COLLISION_BOTTOM = -1.2f;
		constexpr F32 ENEMY_HELI_COLLISION_TOP = 2.2f;
		const BuildingCollisionResolver* buildingCollision = GetComponent<BuildingCollisionResolver>();
		const bool                       hitBuilding =
			buildingCollision && buildingCollision->Resolve(
			*physics,
			nextPosition,
			ENEMY_HELI_COLLISION_RADIUS,
			ENEMY_HELI_COLLISION_BOTTOM,
			ENEMY_HELI_COLLISION_TOP);
		if (hitBuilding)
		{
			if (playerTransform)
			{
				strafeDirection = -strafeDirection;
			}
			else
			{
				SelectRandomDirection();
			}
		}
	}

	if (terrain)
	{
		const F32 halfWidth = terrain->GetLocalWidth() * 0.38f;
		const F32 halfDepth = terrain->GetLocalDepth() * 0.38f;
		const F32 nextMinY = terrain->SampleHeightAtWorldPosition(nextPosition) + minAltitude;
		const bool nearMountainBoundary =
			std::abs(nextPosition.GetX()) > halfWidth ||
			std::abs(nextPosition.GetZ()) > halfDepth ||
			nextMinY > altitudeCeiling;
		if (nearMountainBoundary)
		{
			nextPosition.SetX(std::clamp(nextPosition.GetX(), -halfWidth, halfWidth));
			nextPosition.SetZ(std::clamp(nextPosition.GetZ(), -halfDepth, halfDepth));
			targetYawDegrees = std::atan2(-nextPosition.GetX(), -nextPosition.GetZ()) * RADIANS_TO_DEGREES;
			directionChangeTimeRemaining = 2.0f;
		}

		const F32 safeMinY = terrain->SampleHeightAtWorldPosition(nextPosition) + minAltitude;
		if (nextPosition.GetY() < safeMinY)
		{
			nextPosition.SetY(safeMinY);
			currentVelocity.SetY(std::max(0.0f, currentVelocity.GetY()));
		}
	}

	if (nextPosition.GetY() > altitudeCeiling)
	{
		nextPosition.SetY(altitudeCeiling);
		currentVelocity.SetY(std::min(0.0f, currentVelocity.GetY()));
	}

	const Vector3D<F32> localVelocity = Quaternion<F32>::Inverse(yawRotation) * currentVelocity;
	const F32           safeMoveSpeed = std::max(1.0f, moveSpeed);
	const F32           forwardRatio = std::clamp(localVelocity.GetZ() / safeMoveSpeed, -0.7f, 1.0f);
	const F32           lateralRatio = std::clamp(localVelocity.GetX() / safeMoveSpeed, -1.0f, 1.0f);
	const F32           turnBankRatio = std::clamp(yawError / 45.0f, -1.0f, 1.0f);
	const F32           targetPitch = forwardRatio * MAX_TILT_PITCH_DEGREES;
	const F32           targetRoll = -std::clamp(lateralRatio + turnBankRatio * 0.35f, -1.0f, 1.0f) * MAX_TILT_ROLL_DEGREES;
	const F32           tiltBlend = 1.0f - std::exp(-TILT_SMOOTH_SPEED * std::max(0.0f, deltaTime));

	tiltPitchDegrees = Mathf::Lerp(tiltPitchDegrees, targetPitch, tiltBlend);
	tiltRollDegrees = Mathf::Lerp(tiltRollDegrees, targetRoll, tiltBlend);

	const Quaternion<F32> tiltRotation = Quaternion<F32>::Euler(tiltPitchDegrees, 0.0f, tiltRollDegrees);
	transform->SetWorldRotation(tiltRotation * yawRotation);
	transform->SetWorldPosition(nextPosition);
}

void EnemyJetController::OnLateUpdate(SystemContext& context)
{
	const Transform*     transform = GetTransform();
	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 deltaTime = timeSubsystem->GetDeltaTime();
	fireTimeRemaining = std::max(0.0f, fireTimeRemaining - deltaTime);

	const TargetTracker* targetTracker = GetComponent<TargetTracker>();
	const Actor*         attackTarget = targetTracker ? targetTracker->GetTarget() : nullptr;
	const Transform*     targetTransform = attackTarget ? attackTarget->GetTransform() : nullptr;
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

	const Vector3D<F32> muzzlePosition = GetMuzzleWorldPosition(transform);
	const Vector3D<F32> direction = targetTransform->GetWorldPosition() - muzzlePosition;
	if (direction.IsZero())
	{
		return;
	}

	const Vector3D<F32> aimDirection = direction.GetNormalized();
	if (std::abs(aimDirection.GetY()) > MAX_FIRE_PITCH_SIN)
	{
		return;
	}

	Vector3D<F32> horizontalOffset = direction;
	horizontalOffset.SetY(0.0f);
	if (horizontalOffset.GetSqrMagnitude() < MIN_FIRE_HORIZONTAL_DISTANCE * MIN_FIRE_HORIZONTAL_DISTANCE)
	{
		return;
	}

	const Vector3D<F32> horizontalForward = Quaternion<F32>::Euler(0.0f, yawDegrees, 0.0f) * Vector3D<F32>::GetForward();
	if (horizontalForward.Dot(horizontalOffset.GetNormalized()) < MIN_FIRE_HORIZONTAL_ALIGNMENT)
	{
		return;
	}

	const Vector3D<F32> actualForward = transform->GetForward().GetNormalized();
	if (actualForward.Dot(aimDirection) < MIN_FIRE_3D_ALIGNMENT)
	{
		return;
	}

	Fire(muzzlePosition, aimDirection);
	fireTimeRemaining = fireInterval;
}

const Terrain* EnemyJetController::GetTerrain() const noexcept
{
	const Actor*   terrainActor = GetWorld()->FindActorByTag("Terrain");
	const Terrain* terrain = terrainActor ? terrainActor->GetComponent<Terrain>() : nullptr;
	return terrain && terrain->IsValid() ? terrain : nullptr;
}

void EnemyJetController::SelectRandomDirection()
{
	constexpr F32 RADIANS_TO_DEGREES = 180.0f / std::numbers::pi_v<F32>;

	const Vector3D<F32> position = GetTransform()->GetWorldPosition();
	const Terrain*      terrain = GetTerrain();
	if (terrain)
	{
		const F32 maxRadiusX = terrain->GetLocalWidth() * 0.42f;
		const F32 maxRadiusZ = terrain->GetLocalDepth() * 0.42f;
		if (std::abs(position.GetX()) > maxRadiusX || std::abs(position.GetZ()) > maxRadiusZ)
		{
			const F32 inwardYaw = std::atan2(-position.GetX(), -position.GetZ()) * RADIANS_TO_DEGREES;
			targetYawDegrees = std::remainder(inwardYaw + Random::RandFloat(-30.0f, 30.0f), 360.0f);
			targetAltitude = Random::RandFloat(minAltitude + 5.0f, std::max(minAltitude + 10.0f, DEFAULT_MAX_ALTITUDE - 5.0f));
			directionChangeTimeRemaining = directionChangeInterval;
			return;
		}
	}

	targetYawDegrees = std::remainder(yawDegrees + Random::RandFloat(-110.0f, 110.0f), 360.0f);
	targetAltitude = Random::RandFloat(minAltitude + 5.0f, std::max(minAltitude + 10.0f, DEFAULT_MAX_ALTITUDE - 5.0f));
	directionChangeTimeRemaining = directionChangeInterval;
}

void EnemyJetController::Fire(const Vector3D<F32>& position, const Vector3D<F32>& direction)
{
	const Quaternion<F32> aimRotation = ProjectileController::ComputeAimRotation(direction);
	for (I32 index = -1; index <= 1; ++index)
	{
		const Quaternion<F32> rotation =
			aimRotation * Quaternion<F32>::Euler(0.0f, static_cast<F32>(index) * barrageAngle, 0.0f);
		SpawnProjectile(position, rotation, EProjectileSide::ENEMY, index == 0);
	}
}
