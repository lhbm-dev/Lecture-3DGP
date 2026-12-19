/**
 * @file
 * @brief 입력 상태를 비행체 회전, 이동과 발사 동작으로 변환하는 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerJetController.hpp"

#include <algorithm>
#include <array>
#include <cmath>

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Utilities.hpp"

#include "../Actors/EnemyJet.hpp"

#include "BuildingCollisionResolver.hpp"
#include "HealthComponent.hpp"
#include "PlayerBoostTrail.hpp"
#include "PlayerCameraController.hpp"
#include "ProjectileController.hpp"

using namespace TUK;

void PlayerJetController::OnStart(SystemContext&)
{
	const Vector3D<F32> euler = GetTransform()->GetWorldRotation().GetEulerAngles();
	pitchDegrees = std::clamp(euler.GetX(), -MAX_PITCH_DEGREES, MAX_PITCH_DEGREES);
	yawDegrees = euler.GetY();
	baseRotation = Quaternion<F32>::Euler(pitchDegrees, yawDegrees, 0.0f);
	tiltPitchDegrees = 0.0f;
	tiltRollDegrees = 0.0f;
	ammoRemaining = MAGAZINE_CAPACITY;
	fireCooldownRemaining = 0.0f;
	reloadTimeRemaining = 0.0f;
	ApplyOrientation();
}

void PlayerJetController::OnUpdate(SystemContext& context)
{
	if (PlayerBoostTrail* boostTrail = GetComponent<PlayerBoostTrail>())
	{
		boostTrail->SetEmitting(false);
	}

	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 deltaTime = timeSubsystem->GetDeltaTime();

	const InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	if (deltaTime > 0.0f && input->IsKeyPressed(KeyCode::Q))
	{
		SelectFocusTarget();
	}

	UpdateFocusRotation(0.0f);

	const Vector2D<I32> mouseDelta = input->GetMousePositionDelta();
	if (!focusTarget && (mouseDelta.GetX() != 0 || mouseDelta.GetY() != 0))
	{
		pitchDegrees = std::clamp(
			pitchDegrees + static_cast<F32>(mouseDelta.GetY()) * GetRotationSpeed(),
			-MAX_PITCH_DEGREES,
			MAX_PITCH_DEGREES);
		yawDegrees += static_cast<F32>(mouseDelta.GetX()) * GetRotationSpeed();
		baseRotation = Quaternion<F32>::Euler(pitchDegrees, yawDegrees, 0.0f);
	}

	const InputAction*  moveAction = input->GetAction("Move");
	const Vector2D<F32> axis = moveAction ? moveAction->GetValue() : Vector2D<F32>{};
	const bool          isBoosting = input->IsKeyHeld(KeyCode::LEFT_SHIFT);
	if (Animator* animator = GetComponent<Animator>())
	{
		animator->SetBool("IsBoosting", isBoosting);
	}

	if (!UpdateMovement(context, axis, isBoosting, deltaTime))
	{
		return;
	}

	UpdateFocusRotation(deltaTime);
	UpdateTilt(axis, isBoosting, deltaTime);
	ApplyOrientation();
}

void PlayerJetController::OnLateUpdate(SystemContext& context)
{
	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	const F32 deltaTime = timeSubsystem->GetDeltaTime();
	const F32 previousFireCooldown = fireCooldownRemaining;
	const F32 previousReloadTime = reloadTimeRemaining;

	fireCooldownRemaining = std::max(0.0f, fireCooldownRemaining - deltaTime);
	if (reloadTimeRemaining > 0.0f)
	{
		reloadTimeRemaining = std::max(0.0f, reloadTimeRemaining - deltaTime);
		if (reloadTimeRemaining <= 0.0f)
		{
			ammoRemaining = MAGAZINE_CAPACITY;
		}
	}

	const InputProvider* provider = input->GetProvider();
	if (provider && provider->IsMouseButtonHeld(ButtonCode::LEFT))
	{
		Fire();
	}

	UpdateMissileBurst(input->IsKeyPressed(KeyCode::R), deltaTime);

	if (fireCooldownRemaining != previousFireCooldown)
	{
		onFireCooldownChanged.Broadcast(fireCooldownRemaining);
	}

	if (reloadTimeRemaining != previousReloadTime)
	{
		onReloadTimeChanged.Broadcast(reloadTimeRemaining);
	}
}

void PlayerJetController::OnCollisionEnter(const Collision& collision)
{
	if (!collision.actor || !collision.actor->CompareTag("Terrain"))
	{
		return;
	}

	CrashIntoObstacle("지형");
}

void PlayerJetController::SetCameraController(PlayerCameraController* value) noexcept
{
	cameraController = value;
}

bool PlayerJetController::UpdateMovement(
	SystemContext&       context,
	const Vector2D<F32>& axis,
	bool                 isBoosting,
	F32                  deltaTime)
{
	if (axis.IsZero())
	{
		return true;
	}

	Vector3D<F32> direction(axis.GetX(), 0.0f, axis.GetY());
	if (direction.GetSqrMagnitude() > 1.0f)
	{
		direction.Normalize();
	}

	Transform*          transform = GetTransform();
	const F32           speedMultiplier = isBoosting ? boostMultiplier : 1.0f;
	const F32           distance = GetMoveSpeed() * speedMultiplier * deltaTime;
	const Vector3D<F32> position = transform->GetWorldPosition();
	Vector3D<F32>       nextPosition = position + (baseRotation * direction) * distance;
	const F32           altitudeCeiling = GetMaxAltitude();
	if (nextPosition.GetY() > altitudeCeiling)
	{
		nextPosition.SetY(altitudeCeiling);
	}

	const Vector3D<F32> movement = nextPosition - position;
	const F32           travelDistance = movement.GetMagnitude();

	if (travelDistance > 0.0f)
	{
		const PhysicsSubsystem* physics = context.GetAppSubsystem<PhysicsSubsystem>();
		ASSERT_FMT(physics, "PhysicsSubsystem을 찾을 수 없습니다.");

		const auto isTerrainCollider = [](const Collider* collider)
		{
			return !collider->IsTrigger() && collider->CompareTag("Terrain");
		};

		RaycastHit hit{};
		const bool hitTerrain = physics->Raycast(
			Ray{ .origin = position, .direction = movement },
			hit,
			travelDistance,
			LayerMask(LayerMask::ALL),
			isTerrainCollider);

		if (hitTerrain)
		{
			transform->SetWorldPosition(hit.point);
			CrashIntoObstacle("지형");
			return false;
		}
	}

	if (const PhysicsSubsystem* physics = context.GetAppSubsystem<PhysicsSubsystem>())
	{
		constexpr F32 HELI_COLLISION_RADIUS = 2.6f;
		constexpr F32 HELI_COLLISION_BOTTOM = -1.1f;
		constexpr F32 HELI_COLLISION_TOP = 1.6f;
		const BuildingCollisionResolver* buildingCollision = GetComponent<BuildingCollisionResolver>();
		const bool                       hitBuilding =
			buildingCollision && buildingCollision->Resolve(
			*physics,
			nextPosition,
			HELI_COLLISION_RADIUS,
			HELI_COLLISION_BOTTOM,
			HELI_COLLISION_TOP);
		if (hitBuilding && travelDistance > 0.0f && isBoosting && boostMultiplier > 1.0f)
		{
			transform->SetWorldPosition(nextPosition);
			CrashIntoObstacle("건물");
			return false;
		}
	}

	transform->SetWorldPosition(nextPosition);

	const Vector3D<F32> DISPLACEMENT = transform->GetWorldPosition() - position;
	const bool MOVED_WITH_BOOST = isBoosting && boostMultiplier > 1.0f && !DISPLACEMENT.IsZero();
	if (MOVED_WITH_BOOST)
	{
		if (cameraController)
		{
			cameraController->NotifyBoostMovement();
		}

		if (PlayerBoostTrail* boostTrail = GetComponent<PlayerBoostTrail>())
		{
			boostTrail->SetEmitting(true);
		}
	}

	return true;
}

void PlayerJetController::UpdateTilt(const Vector2D<F32>& axis, bool isBoosting, F32 deltaTime) noexcept
{
	if (focusTarget || (cameraController && cameraController->IsFirstPerson()))
	{
		tiltPitchDegrees = 0.0f;
		tiltRollDegrees = 0.0f;
		return;
	}

	Vector2D<F32> moveInput = axis;
	if (moveInput.GetSqrMagnitude() > 1.0f)
	{
		moveInput.Normalize();
	}

	const F32 tiltScale = isBoosting ? BOOST_TILT_MULTIPLIER : 1.0f;
	const F32 targetPitch = moveInput.GetY() * MOVE_TILT_PITCH_DEGREES * tiltScale;
	const F32 targetRoll = -moveInput.GetX() * MOVE_TILT_ROLL_DEGREES * tiltScale;
	const F32 blend = 1.0f - std::exp(-TILT_SMOOTH_SPEED * std::max(0.0f, deltaTime));

	tiltPitchDegrees = Mathf::Lerp(tiltPitchDegrees, targetPitch, blend);
	tiltRollDegrees = Mathf::Lerp(tiltRollDegrees, targetRoll, blend);
}

const Actor* PlayerJetController::GetFocusTarget() const noexcept
{
	if (focusReleaseRequested)
	{
		return nullptr;
	}

	const Actor* target = ProjectileController::FindActiveTarget(GetWorld(), focusTarget);
	if (!target)
	{
		return nullptr;
	}

	const Vector3D<F32> OFFSET = target->GetTransform()->GetWorldPosition() - GetTransform()->GetWorldPosition();
	return OFFSET.GetSqrMagnitude() <= FOCUS_RANGE * FOCUS_RANGE ? target : nullptr;
}

void PlayerJetController::OnDestroy(SystemContext&)
{
	ClearFocusTarget();
}

void PlayerJetController::SelectFocusTarget()
{
	ClearFocusTarget();

	Actor* target = FindClosestEnemyJet();
	if (!target)
	{
		return;
	}

	HealthComponent* health = target->GetComponent<HealthComponent>();
	if (!health)
	{
		return;
	}

	focusTarget = target;
	if (!GetFocusTarget())
	{
		focusTarget = nullptr;
		return;
	}

	focusHealthListenerId = health->SubscribeToValueChanged(
		[this](I32 healthValue, I32 maxHealth)
		{
			constexpr I64 RELEASE_HEALTH_PERCENT = 15;
			focusReleaseRequested |= static_cast<I64>(healthValue) * 100 <=
				static_cast<I64>(maxHealth) * RELEASE_HEALTH_PERCENT;
		});
}

void PlayerJetController::ClearFocusTarget() noexcept
{
	if (focusTarget && GetWorld()->IsEntered())
	{
		for (Actor* actor : GetWorld()->GetActors())
		{
			if (actor != focusTarget)
			{
				continue;
			}

			if (HealthComponent* health = actor->GetComponent<HealthComponent>())
			{
				health->OnValueChanged().RemoveListener(focusHealthListenerId);
			}

			break;
		}
	}

	focusTarget = nullptr;
	nextMissile = MISSILE_COUNT;
	missileCountdown = 0.0f;
	focusHealthListenerId = 0;
	focusReleaseRequested = false;
}

void PlayerJetController::UpdateFocusRotation(F32 deltaTime) noexcept
{
	if (!focusTarget)
	{
		return;
	}

	if (!GetFocusTarget())
	{
		ClearFocusTarget();
		return;
	}

	const BoxCollider* collider = focusTarget->GetComponent<BoxCollider>();
	const Vector3D<F32> AIM_POINT = collider ? collider->GetWorldBox().GetCenter() :
		focusTarget->GetTransform()->GetWorldPosition();
	const Vector3D<F32> DIRECTION = AIM_POINT - GetTransform()->GetWorldPosition();
	if (DIRECTION.GetSqrMagnitude() <= Mathf::EPSILON)
	{
		return;
	}

	if (deltaTime <= 0.0f)
	{
		return;
	}

	constexpr F32 FOCUS_TURN_SPEED = 9.44355f;
	constexpr F32 FOCUS_TURN_RESPONSE = 12.03f;

	const Quaternion<F32> DESIRED_ROTATION = ProjectileController::ComputeAimRotation(DIRECTION.GetNormalized());
	const F32              DOT = std::abs(Quaternion<F32>::Dot(baseRotation, DESIRED_ROTATION));
	const F32              ANGLE = 2.0f * std::acos(std::clamp(DOT, 0.0f, 1.0f));
	const F32              RESPONSE_STEP = 1.0f - std::exp(-FOCUS_TURN_RESPONSE * deltaTime);
	const F32              STEP = ANGLE > Mathf::EPSILON ?
		std::min(RESPONSE_STEP, FOCUS_TURN_SPEED * deltaTime / ANGLE) : 1.0f;

	baseRotation = Quaternion<F32>::Slerp(baseRotation, DESIRED_ROTATION, STEP);
	const Vector3D<F32> ANGLES = baseRotation.GetEulerAngles();
	pitchDegrees = std::clamp(ANGLES.GetX(), -MAX_PITCH_DEGREES, MAX_PITCH_DEGREES);
	yawDegrees = ANGLES.GetY();
}

void PlayerJetController::ApplyOrientation() noexcept
{
	const Quaternion<F32> tiltRotation = Quaternion<F32>::Euler(tiltPitchDegrees, 0.0f, tiltRollDegrees);
	GetTransform()->SetWorldRotation(tiltRotation * baseRotation);

	if (cameraAnchor && !cameraAnchor->IsDestroyed())
	{
		cameraAnchor->SetWorldRotation(baseRotation);
	}
}

void PlayerJetController::Fire()
{
	if (fireCooldownRemaining > 0.0f || reloadTimeRemaining > 0.0f || ammoRemaining <= 0)
	{
		return;
	}

	const Vector3D<F32> DIRECTION = baseRotation * Vector3D<F32>::GetForward();
	SpawnProjectile(
		GetMuzzleWorldPosition(GetTransform()),
		ProjectileController::ComputeAimRotation(DIRECTION),
		EProjectileSide::PLAYER);

	--ammoRemaining;
	if (ammoRemaining <= 0)
	{
		reloadTimeRemaining = RELOAD_DURATION;
	}
	else
	{
		fireCooldownRemaining = FIRE_INTERVAL;
	}
}

Actor* PlayerJetController::FindClosestEnemyJet() noexcept
{
	const Vector3D<F32> POSITION = GetTransform()->GetWorldPosition();
	Actor*              closest = nullptr;
	F32                 closestDistance = 0.0f;

	for (Actor* candidate : GetWorld()->GetActors())
	{
		const bool IS_ACTIVE_ENEMY = candidate->CompareTag("Enemy") && candidate->IsEnabled() && !candidate->IsDestroyed();
		if (!IS_ACTIVE_ENEMY || !dynamic_cast<const EnemyJet*>(candidate))
		{
			continue;
		}

		const F32 DISTANCE = (candidate->GetTransform()->GetWorldPosition() - POSITION).GetSqrMagnitude();
		if (!closest || DISTANCE < closestDistance)
		{
			closest = candidate;
			closestDistance = DISTANCE;
		}
	}

	return closest;
}

void PlayerJetController::UpdateMissileBurst(bool pressed, F32 deltaTime)
{
	if (deltaTime <= 0.0f || (!pressed && nextMissile == MISSILE_COUNT))
	{
		return;
	}

	const Actor* target = GetFocusTarget();
	if (!target)
	{
		nextMissile = MISSILE_COUNT;
		return;
	}

	if (nextMissile == MISSILE_COUNT)
	{
		nextMissile = 0;
		missileCountdown = 0.0f;
	}
	else
	{
		missileCountdown -= deltaTime;
	}

	while (nextMissile < MISSILE_COUNT && missileCountdown <= 0.0f)
	{
		if (!FireHomingMissile(target, nextMissile))
		{
			nextMissile = MISSILE_COUNT;
			return;
		}

		++nextMissile;
		missileCountdown += Random::RandFloat(MIN_MISSILE_INTERVAL, MAX_MISSILE_INTERVAL);
	}
}

bool PlayerJetController::FireHomingMissile(const Actor* target, USize patternIndex)
{
	const Vector3D<F32>    POSITION = GetMuzzleWorldPosition(GetTransform());
	const Quaternion<F32> AIM_ROTATION = ProjectileController::ComputeAimRotation(
		baseRotation * Vector3D<F32>::GetForward());
	ProjectileController* missile = CreateProjectile(POSITION, AIM_ROTATION, EProjectileSide::PLAYER);
	if (!missile)
	{
		return false;
	}

	static const std::array<ProjectileController::BezierPattern, MISSILE_COUNT> PATTERNS{ {
		{ { -0.95f, 0.08f }, { -0.60f, 0.02f } },
		{ { 0.95f, 0.08f }, { 0.60f, 0.02f } },
		{ { 0.30f, -0.55f }, { 0.43f, -0.20f } },
		{ { -0.30f, 0.85f }, { -0.28f, 0.50f } },
		{ { -0.90f, 0.32f }, { 0.80f, -0.30f } },
		{ { 0.90f, -0.32f }, { -0.80f, 0.30f } },
		{ { -0.48f, -0.62f }, { -0.68f, -0.25f } },
		{ { 0.45f, 0.60f }, { 0.18f, 0.72f } },
		{ { -0.18f, -0.48f }, { 0.15f, 0.52f } },
		{ { 0.70f, 0.40f }, { -0.70f, 0.38f } }
	} };
	missile->SetBezierFlight(target, PATTERNS[patternIndex]);
	missile->SetTargetHealthDamageRatio(0.5f);

	TrailRenderer* trail = missile->GetOwner()->AddComponent<TrailRenderer>();
	trail->SetEmitting(false);
	trail->SetTime(0.36f);
	trail->SetStartWidth(2.3f);
	trail->SetEndWidth(0.0f);
	trail->SetStartColor(ColorRGBA<F32>{ 0.72f, 0.96f, 1.0f, 1.0f });
	trail->SetEndColor(ColorRGBA<F32>{ 0.08f, 0.48f, 1.0f, 0.0f });
	trail->AddPosition(POSITION);
	return true;
}

void PlayerJetController::CrashIntoObstacle(std::string_view obstacleType)
{
	Actor* owner = GetOwner();
	LOG_INFO("LevelGrass 게임 오버: {} 충돌 발생 (오브젝트 이름={}, 태그={})", obstacleType, owner->GetName(), owner->GetTag());

	if (HealthComponent* health = GetComponent<HealthComponent>())
	{
		health->Kill();
	}
	else
	{
		owner->Destroy();
	}
}
