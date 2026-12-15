/**
 * @file
 * @brief 적 비행체의 이동, 공격 대상 선택과 발사 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "EnemyJetController.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Utilities.hpp"

#include "ProjectileController.hpp"
#include "TargetTracker.hpp"

using namespace TUK;

EnemyJetController::EnemyJetController(Entity* owner) noexcept
	: JetControllerBase(owner, DEFAULT_MOVE_SPEED, DEFAULT_ROTATION_SPEED, DEFAULT_MUZZLE_OFFSET)
{
}

void EnemyJetController::OnStart(SystemContext& context)
{
	SelectRandomDirection();
	JetControllerBase::OnStart(context);
}

void EnemyJetController::OnUpdate(SystemContext& context)
{
	Transform* transform = GetTransform();

	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32           deltaTime = timeSubsystem->GetDeltaTime();
	const Vector3D<F32> position = transform->GetWorldPosition();

	const TargetTracker* targetTracker = GetComponent<TargetTracker>();
	const Entity*        player = targetTracker ? targetTracker->GetTarget() : nullptr;
	const Transform*     playerTransform = player ? player->GetTransform() : nullptr;
	if (playerTransform)
	{
		const Vector3D<F32> direction = playerTransform->GetWorldPosition() - position;
		if (!direction.IsZero())
		{
			targetRotation = ProjectileController::ComputeAimRotation(direction.GetNormalized());
		}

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
		Quaternion<F32>::RotateTowards(transform->GetWorldRotation(), targetRotation, GetRotationSpeed() * deltaTime);
	const Vector3D<F32> forward = rotation * Vector3D<F32>::GetForward();
	Vector3D<F32>       nextPosition = position + forward * (GetMoveSpeed() * deltaTime);

	if (const Terrain* terrain = GetTerrain())
	{
		const F32 minAllowedY = terrain->SampleHeightAtWorldPosition(nextPosition) + minAltitude;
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

void EnemyJetController::OnLateUpdate(SystemContext& context)
{
	const Transform*     transform = GetTransform();
	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 deltaTime = timeSubsystem->GetDeltaTime();
	fireTimeRemaining = std::max(0.0f, fireTimeRemaining - deltaTime);

	const TargetTracker* targetTracker = GetComponent<TargetTracker>();
	const Entity*        attackTarget = targetTracker ? targetTracker->GetTarget() : nullptr;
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

	Fire(muzzlePosition, direction.GetNormalized());
	fireTimeRemaining = fireInterval;
}

const Terrain* EnemyJetController::GetTerrain() const noexcept
{
	const Entity*  terrainEntity = GetWorld()->FindEntityByTag("Terrain");
	const Terrain* terrain = terrainEntity ? terrainEntity->GetComponent<Terrain>() : nullptr;
	return terrain && terrain->IsValid() ? terrain : nullptr;
}

void EnemyJetController::SelectRandomDirection()
{
	const F32 yaw = Random::RandFloat(-std::numbers::pi_v<F32>, std::numbers::pi_v<F32>);
	F32       minHeightRatio = -0.5f;

	if (const Terrain* terrain = GetTerrain())
	{
		const Vector3D<F32> position = GetTransform()->GetWorldPosition();
		const F32           terrainY = terrain->SampleHeightAtWorldPosition(position);
		if (position.GetY() <= terrainY + minAltitude * 1.5f)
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

void EnemyJetController::Fire(const Vector3D<F32>& position, const Vector3D<F32>& direction)
{
	const Quaternion<F32> aimRotation = ProjectileController::ComputeAimRotation(direction);
	for (I32 index = -1; index <= 1; ++index)
	{
		const Quaternion<F32> rotation =
			aimRotation * Quaternion<F32>::Euler(0.0f, static_cast<F32>(index) * barrageAngle, 0.0f);
		SpawnProjectile(position, rotation, EProjectileSide::ENEMY);
	}
}
