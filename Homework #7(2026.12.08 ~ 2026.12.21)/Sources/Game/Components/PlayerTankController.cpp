/**
 * @file
 * @brief 입력 상태를 전차 이동, 조준 및 발사 동작으로 변환하는 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerTankController.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"

#include "BuildingCollisionResolver.hpp"
#include "HealthComponent.hpp"
#include "PlayerBoostTrail.hpp"
#include "PlayerCameraController.hpp"
#include "ProjectileController.hpp"

using namespace TUK;

void PlayerTankController::OnStart(SystemContext&)
{
	Transform* transform = GetTransform();
	BindTankModel(*transform);
	const Transform* barrel = GetBarrel();
	if (cameraController && barrel)
	{
		const Vector3D<F32> cameraOffset =
			ToBarrelLocal(muzzleOffset) + Vector3D<F32>::GetForward() * FIRST_PERSON_MUZZLE_CLEARANCE;
		cameraController->SetFirstPersonTarget(barrel, cameraOffset);
	}

	yawRotation = ExtractHorizontalYawRotation(transform->GetWorldRotation());
	Vector3D<F32>         position = transform->GetWorldPosition();
	const Quaternion<F32> alignedRotation = AlignToTerrain(position, yawRotation * Vector3D<F32>::GetForward(), 1.0f);
	transform->SetWorldPosition(position);
	transform->SetWorldRotation(alignedRotation);
}

void PlayerTankController::SetProjectileAssets(const MeshAsset* mesh, const MaterialAsset* material) noexcept
{
	projectileMesh = mesh;
	projectileMaterial = material;
}

void PlayerTankController::OnUpdate(SystemContext& context)
{
	if (PlayerBoostTrail* boostTrail = GetComponent<PlayerBoostTrail>())
	{
		boostTrail->SetEmitting(false);
	}

	Transform*            transform = GetTransform();
	const InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const bool          isFirstPerson = cameraController && cameraController->IsFirstPerson();
	const InputAction*  moveAction = input->GetAction("Move");
	const Vector2D<F32> axis = moveAction ? moveAction->GetValue() : Vector2D<F32>{};
	const Vector2D<I32> mouseDelta = input->GetMousePositionDelta();
	const F32           deltaTime = timeSubsystem->GetDeltaTime();

	yawRotation *= Quaternion<F32>::Euler(Vector3D<F32>::GetDown() * (axis.GetX() * rotationSpeed * deltaTime));
	if (GetBarrel())
	{
		constexpr F32 THIRD_PERSON_MAX_TURRET_YAW = 90.0f;
		RotateAimBy(
			static_cast<F32>(mouseDelta.GetX()) * mouseSensitivity,
			static_cast<F32>(mouseDelta.GetY()) * mouseSensitivity,
			isFirstPerson ? 0.0f : THIRD_PERSON_MAX_TURRET_YAW);
	}
	else
	{
		yawRotation *= Quaternion<F32>::Euler(0.0f, static_cast<F32>(mouseDelta.GetX()) * mouseSensitivity, 0.0f);
	}

	yawRotation.Normalize();

	const bool            BOOST_HELD = input->IsKeyHeld(KeyCode::LEFT_SHIFT);
	const F32             SPEED_MULTIPLIER = BOOST_HELD ? boostMultiplier : 1.0f;
	const Vector3D<F32>   previousPosition = transform->GetWorldPosition();
	const Quaternion<F32> previousRotation = transform->GetWorldRotation();

	Vector3D<F32> movement = previousPosition;
	movement +=
		(previousRotation * Vector3D<F32>::GetForward()) * (axis.GetY() * moveSpeed * SPEED_MULTIPLIER * deltaTime);

	if (const PhysicsSubsystem* physics = context.GetAppSubsystem<PhysicsSubsystem>())
	{
		constexpr F32 TANK_COLLISION_RADIUS = 2.0f;
		constexpr F32 TANK_COLLISION_TOP = 2.2f;
		const BuildingCollisionResolver* buildingCollision = GetComponent<BuildingCollisionResolver>();
		const bool                       hitBuilding =
			buildingCollision && buildingCollision->Resolve(
			*physics,
			movement,
			TANK_COLLISION_RADIUS,
			0.0f,
			TANK_COLLISION_TOP);
		if (hitBuilding && axis.GetY() != 0.0f && BOOST_HELD && boostMultiplier > 1.0f)
		{
			transform->SetWorldPosition(movement);

			Actor* owner = GetOwner();
			LOG_INFO(
				"LevelRock 게임 오버: 부스트 중 건물 충돌 발생 (오브젝트 이름={}, 태그={})",
				owner->GetName(),
				owner->GetTag());

			if (HealthComponent* health = GetComponent<HealthComponent>())
			{
				health->Kill();
			}
			else
			{
				owner->Destroy();
			}

			return;
		}
	}

	static_cast<void>(ResolveTerrainSlope(previousPosition, movement));

	const F32             blendFactor = ComputeTiltBlendFactor(tiltAlignSpeed, deltaTime);
	const Quaternion<F32> alignedRotation =
		AlignToTerrain(movement, yawRotation * Vector3D<F32>::GetForward(), blendFactor);

	transform->SetWorldPosition(movement);
	transform->SetWorldRotation(alignedRotation);
	AdvanceTreads(movement - previousPosition, previousRotation, alignedRotation, deltaTime);

	const Vector3D<F32> DISPLACEMENT = transform->GetWorldPosition() - previousPosition;
	const bool MOVED_ON_GROUND = DISPLACEMENT.GetX() != 0.0f || DISPLACEMENT.GetZ() != 0.0f;
	const bool MOVED_WITH_BOOST = BOOST_HELD && boostMultiplier > 1.0f && MOVED_ON_GROUND;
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
}

void PlayerTankController::OnLateUpdate(SystemContext& context)
{
	const InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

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

	if (input->IsMouseButtonPressed(ButtonCode::LEFT))
	{
		Fire();
	}

	if (fireCooldownRemaining != previousFireCooldown)
	{
		onFireCooldownChanged.Broadcast(fireCooldownRemaining);
	}

	if (reloadTimeRemaining != previousReloadTime)
	{
		onReloadTimeChanged.Broadcast(reloadTimeRemaining);
	}
}

void PlayerTankController::Fire()
{
	if (fireCooldownRemaining > 0.0f || reloadTimeRemaining > 0.0f || ammoRemaining <= 0)
	{
		return;
	}

	if (!projectileMesh || !projectileMaterial)
	{
		return;
	}

	WorldBase* world = GetWorld();

	const Transform*    transform = GetTransform();
	const Transform*    barrel = GetBarrel();
	const Transform*    aimTransform = barrel ? barrel : transform;
	const Vector3D<F32> direction = aimTransform->GetForward();
	const Vector3D<F32> position = barrel
									   ? barrel->TransformPoint(ToBarrelLocal(muzzleOffset))
									   : transform->GetWorldPosition() + aimTransform->TransformDirection(muzzleOffset);

	const Quaternion<F32> aimRotation = ProjectileController::ComputeAimRotation(direction);
	const Vector3D<F32>   shotDirection = aimRotation * Vector3D<F32>::GetForward();
	const Quaternion<F32> projectileRotation = Quaternion<F32>::Euler(90.0f, 0.0f, 0.0f) * aimRotation;

	Actor* projectile = world->Instantiate(position, projectileRotation);
	projectile->SetName("Player Projectile");
	projectile->SetTag("PlayerProjectile");
	projectile->GetTransform()->SetLocalScale(ProjectileController::SampleVisualScale());

	MeshRenderer* renderer = projectile->AddComponent<MeshRenderer>();
	renderer->SetMesh(projectileMesh);
	renderer->SetMaterial(projectileMaterial);
	renderer->SetColor(ColorRGBA<F32>(0.2f, 0.8f, 1.0f, 1.0f));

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
	controller->SetDamage(SHELL_DAMAGE);
	controller->SetTargetTag("Enemy");
	ProjectileController::SpawnMuzzleSmoke(world, position, shotDirection);
	TriggerFireAnimation();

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
