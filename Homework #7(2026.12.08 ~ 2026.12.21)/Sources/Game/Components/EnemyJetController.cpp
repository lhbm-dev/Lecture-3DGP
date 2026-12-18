/**
 * @file
 * @brief 적 비행체의 이동, 공격 대상 선택과 발사 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "EnemyJetController.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <span>

#include "Framework/Core.hpp"
#include "Framework/Math.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Utilities.hpp"

#include "BuildingCollisionResolver.hpp"

#include "HealthComponent.hpp"
#include "ProjectileController.hpp"
#include "TargetTracker.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 기체와 겹치는 건물 상자 면에서 충돌 직전 기체에 가까운 접촉점을 구합니다.
	 * @param[in] aircraftBox 추락한 기체의 월드 경계 상자
	 * @param[in] buildingBox 접촉한 건물의 월드 경계 상자
	 * @param[in] previousPosition 이번 이동 구간 시작 시의 기체 위치
	 * @param[out] contact 건물 표면의 접촉점과 법선
	 * @return 접촉한 건물 외벽 또는 지붕을 찾았는지 여부
	 */
	[[nodiscard]] bool TryGetBuildingContact(
		const BoundingOrientedBox&        aircraftBox,
		const BoundingOrientedBox&        buildingBox,
		const Vector3D<F32>&              previousPosition,
		EnemyJetController::CrashContact& contact) noexcept
	{
		const Vector3D<F32>    center = buildingBox.GetCenter();
		const Vector3D<F32>    extents = buildingBox.GetExtents();
		const Quaternion<F32> orientation = buildingBox.GetOrientation();
		F32                   closestDistance = std::numeric_limits<F32>::max();

		for (USize axis = 0; axis < 3; ++axis)
		{
			Vector3D<F32> firstEdge{};
			Vector3D<F32> secondEdge{};
			firstEdge[(axis + 1) % 3] = extents[(axis + 1) % 3];
			secondEdge[(axis + 2) % 3] = extents[(axis + 2) % 3];
			firstEdge = orientation * firstEdge;
			secondEdge = orientation * secondEdge;

			for (const F32 SIGN : { -1.0f, 1.0f })
			{
				Vector3D<F32> axisNormal{};
				axisNormal[axis] = SIGN;
				const Vector3D<F32> normal = orientation * axisNormal;
				const Vector3D<F32> faceCenter = center + normal * extents[axis];
				const std::array    surface{
					faceCenter - firstEdge - secondEdge,
					faceCenter + firstEdge - secondEdge,
					faceCenter + firstEdge + secondEdge,
					faceCenter - firstEdge + secondEdge };
				Vector3D<F32> point{};
				if (!aircraftBox.TryGetSurfaceContact(surface, point))
				{
					continue;
				}

				const F32 distance = (point - previousPosition).GetSqrMagnitude();
				if (distance < closestDistance)
				{
					closestDistance = distance;
					contact.point = point;
					contact.normal = normal;
				}
			}
		}

		return closestDistance < std::numeric_limits<F32>::max();
	}

	/**
	 * @brief 기체와 겹치는 표면 중 직전 기체 위치에 가까운 추락 접촉을 구합니다.
	 * @param[in] box 접촉 영역을 검사할 기체의 월드 경계 상자
	 * @param[in] previousPosition 이번 이동 구간 시작 시의 기체 위치
	 * @param[in] overlaps 기체와 겹치는 충돌체 목록
	 * @return 가장 가까운 접촉 정보, 찾지 못하면 대상이 널인 접촉 정보
	 */
	[[nodiscard]] EnemyJetController::CrashContact GetClosestCrashContact(
		const BoundingOrientedBox& box,
		const Vector3D<F32>&       previousPosition,
		std::span<Collider* const> overlaps) noexcept
	{
		EnemyJetController::CrashContact closestContact{};
		F32                              closestDistance = std::numeric_limits<F32>::max();

		for (Collider* surface : overlaps)
		{
			EnemyJetController::CrashContact contact{};
			bool                             foundContact = false;

			if (const auto* ground = dynamic_cast<const TerrainCollider*>(surface))
			{
				foundContact = ground->TryGetBoxContact(box, contact.point, contact.normal);
			}
			else if (const auto* building = dynamic_cast<const BoxCollider*>(surface))
			{
				foundContact = TryGetBuildingContact(box, building->GetWorldBox(), previousPosition, contact);
			}

			if (!foundContact)
			{
				continue;
			}

			const F32 distance = (contact.point - previousPosition).GetSqrMagnitude();
			if (distance < closestDistance)
			{
				closestDistance = distance;
				contact.target = surface->GetOwner();
				closestContact = contact;
			}
		}

		return closestContact;
	}
}

EnemyJetController::EnemyJetController(Actor* owner) noexcept
	: JetControllerBase(owner, DEFAULT_MOVE_SPEED, DEFAULT_ROTATION_SPEED, DEFAULT_MUZZLE_OFFSET)
{
}

I32 EnemyJetController::GetCrashHealthThreshold(I32 maxHealth) noexcept
{
	constexpr I32 CRASH_HEALTH_PERCENT = 30;
	return static_cast<I32>(static_cast<I64>(maxHealth) * CRASH_HEALTH_PERCENT / 100);
}

const EnemyJetController::CrashContact* EnemyJetController::GetCrashContact() const noexcept
{
	return crashContact.target ? &crashContact : nullptr;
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

	const F32 deltaTime = timeSubsystem->GetDeltaTime();
	if (isCrashing || ShouldStartCrash())
	{
		UpdateCrash(context, deltaTime);
		return;
	}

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
	if (isCrashing || ShouldStartCrash())
	{
		return;
	}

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

bool EnemyJetController::ShouldStartCrash() const noexcept
{
	const HealthComponent* health = GetComponent<HealthComponent>();
	return health && health->IsAlive() && health->GetHealth() <= GetCrashHealthThreshold(health->GetMaxHealth());
}

void EnemyJetController::UpdateCrash(SystemContext& context, F32 deltaTime)
{
	constexpr F32 LOSS_OF_CONTROL_DURATION = 1.5f;
	constexpr F32 MAX_COLLISION_STEP = 1.0f / 60.0f;
	constexpr F32 MAX_DESCENT_SPEED = 28.0f;
	constexpr LayerMask CRASH_COLLISION_LAYERS =
		LayerMask::FromLayer(BuildingCollisionResolver::TERRAIN_LAYER) |
		LayerMask::FromLayer(BuildingCollisionResolver::BUILDING_LAYER);

	if (!isCrashing)
	{
		isCrashing = true;
		currentVelocity.SetY(std::min(0.0f, currentVelocity.GetY()));

		if (Animator* animator = GetComponent<Animator>())
		{
			animator->SetBool("HasTarget", false);
		}
	}

	Transform*              transform = GetTransform();
	const BoxCollider*      collider = GetComponent<BoxCollider>();
	const PhysicsSubsystem* physics = context.GetAppSubsystem<PhysicsSubsystem>();
	const Terrain*          terrain = GetTerrain();
	ASSERT_FMT(collider && physics, "적 헬기의 추락에 필요한 충돌체 또는 PhysicsSubsystem을 찾을 수 없습니다.");

	// 한 프레임을 짧은 구간으로 나눠 낙하 중 건물이나 지형을 건너뛰는 거리를 줄입니다.
	while (deltaTime > 0.0f)
	{
		const F32 step = std::min(deltaTime, MAX_COLLISION_STEP);
		deltaTime -= step;
		crashElapsed += step;

		const F32 instability = std::min(crashElapsed / LOSS_OF_CONTROL_DURATION, 1.0f);
		const F32 yawSpeed = Mathf::Lerp(18.0f, 105.0f, instability);
		const F32 wobble = std::sin(crashElapsed * 7.0f);
		yawDegrees = std::remainder(yawDegrees + strafeDirection * yawSpeed * step, 360.0f);

		const F32 targetPitch = Mathf::Lerp(10.0f, 32.0f, instability) + wobble * 7.0f * instability;
		const F32 targetRoll = strafeDirection * (Mathf::Lerp(18.0f, 55.0f, instability) + wobble * 15.0f * instability);
		const F32 tiltBlend = 1.0f - std::exp(-TILT_SMOOTH_SPEED * step);
		tiltPitchDegrees = Mathf::Lerp(tiltPitchDegrees, targetPitch, tiltBlend);
		tiltRollDegrees = Mathf::Lerp(tiltRollDegrees, targetRoll, tiltBlend);

		const Quaternion<F32> yawRotation = Quaternion<F32>::Euler(0.0f, yawDegrees, 0.0f);
		const Quaternion<F32> tiltRotation = Quaternion<F32>::Euler(tiltPitchDegrees, 0.0f, tiltRollDegrees);
		const Vector3D<F32>   driftVelocity = yawRotation * Vector3D<F32>(strafeDirection * 8.0f, 0.0f, 6.0f);
		const F32             driftBlend = 1.0f - std::exp(-step);
		const F32             fallAcceleration = Mathf::Lerp(4.0f, 17.0f, instability);
		currentVelocity.SetX(Mathf::Lerp(currentVelocity.GetX(), driftVelocity.GetX(), driftBlend));
		currentVelocity.SetY(std::max(-MAX_DESCENT_SPEED, currentVelocity.GetY() - fallAcceleration * step));
		currentVelocity.SetZ(Mathf::Lerp(currentVelocity.GetZ(), driftVelocity.GetZ(), driftBlend));

		const Vector3D<F32> previousPosition = transform->GetWorldPosition();
		const Vector3D<F32> nextPosition = previousPosition + currentVelocity * step;
		transform->SetWorldRotation(tiltRotation * yawRotation);
		transform->SetWorldPosition(nextPosition);

		const BoundingOrientedBox box = collider->GetWorldBox();
		const auto                overlaps = physics->OverlapBox(
			box.GetCenter(),
			box.GetExtents(),
			box.GetOrientation(),
			CRASH_COLLISION_LAYERS);
		if (overlaps.empty())
		{
			const F32  groundY = terrain ? terrain->SampleHeightAtWorldPosition(nextPosition) : 0.0f;
			const bool hasTerrainSurface = terrain && terrain->ContainsWorldPosition(nextPosition);
			const F32  ceilingY = hasTerrainSurface ? box.GetCenter().GetY() + box.GetExtents().GetMagnitude() : nextPosition.GetY();

			// 지형 높이 보정은 충돌 상자 전체가 표면 아래에 있거나 지형 밖으로 벗어났을 때 적용합니다.
			if (ceilingY > groundY)
			{
				continue;
			}
		}

		crashContact = GetClosestCrashContact(box, previousPosition, overlaps);
		GetComponent<HealthComponent>()->Kill();
		return;
	}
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
