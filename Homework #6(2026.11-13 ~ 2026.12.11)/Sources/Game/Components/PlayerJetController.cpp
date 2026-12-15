/**
 * @file
 * @brief 입력 상태를 비행체 회전, 이동과 발사 동작으로 변환하는 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerJetController.hpp"

#include "Framework/Core.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"

#include "HealthComponent.hpp"
#include "ProjectileController.hpp"

using namespace TUK;

PlayerJetController::PlayerJetController(Entity* owner) noexcept
	: JetControllerBase(owner, DEFAULT_MOVE_SPEED, DEFAULT_ROTATION_SPEED, DEFAULT_MUZZLE_OFFSET)
{
}

void PlayerJetController::OnUpdate(SystemContext& context)
{
	const InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	if (!UpdateMovement(context, *input))
	{
		return;
	}

	const Vector2D<I32> mouseDelta = input->GetMousePositionDelta();
	if (mouseDelta.GetX() == 0 && mouseDelta.GetY() == 0)
	{
		return;
	}

	const F32 pitch = static_cast<F32>(mouseDelta.GetY()) * GetRotationSpeed();
	const F32 yaw = static_cast<F32>(mouseDelta.GetX()) * GetRotationSpeed();
	GetTransform()->Rotate(Vector3D<F32>(pitch, yaw, 0.0f));
}

void PlayerJetController::OnLateUpdate(SystemContext& context)
{
	const InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	if (!input->IsMouseButtonPressed(ButtonCode::LEFT))
	{
		return;
	}

	const Transform*    transform = GetTransform();
	const Vector3D<F32> direction = transform->GetForward();
	SpawnProjectile(
		GetMuzzleWorldPosition(transform),
		ProjectileController::ComputeAimRotation(direction),
		EProjectileSide::PLAYER);
}

void PlayerJetController::OnCollisionEnter(const Collision& collision)
{
	if (!collision.entity || !collision.entity->CompareTag("Terrain"))
	{
		return;
	}

	CrashIntoTerrain();
}

bool PlayerJetController::UpdateMovement(SystemContext& context, const InputSubsystem& input)
{
	const InputAction*  moveAction = input.GetAction("Move");
	const Vector2D<F32> axis = moveAction ? moveAction->GetValue() : Vector2D<F32>{};
	if (axis.IsZero())
	{
		return true;
	}

	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	Vector3D<F32> direction(axis.GetX(), 0.0f, axis.GetY());
	if (direction.GetSqrMagnitude() > 1.0f)
	{
		direction.Normalize();
	}

	Transform*          transform = GetTransform();
	const F32           speedMultiplier = input.IsKeyHeld(KeyCode::LEFT_SHIFT) ? boostMultiplier : 1.0f;
	const F32           distance = GetMoveSpeed() * speedMultiplier * timeSubsystem->GetDeltaTime();
	const Vector3D<F32> position = transform->GetWorldPosition();
	const Vector3D<F32> movement = transform->TransformDirection(direction) * distance;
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
			CrashIntoTerrain();
			return false;
		}
	}

	transform->SetWorldPosition(position + movement);
	return true;
}

void PlayerJetController::CrashIntoTerrain()
{
	Entity* owner = GetOwner();
	LOG_INFO("LevelJet 게임 오버: 지형 충돌 발생 (오브젝트 이름={}, 태그={})", owner->GetName(), owner->GetTag());

	if (HealthComponent* health = GetComponent<HealthComponent>())
	{
		health->Kill();
	}
	else
	{
		owner->Destroy();
	}
}
