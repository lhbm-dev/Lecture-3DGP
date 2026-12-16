/**
 * @file
 * @brief 플레이어와 적 제트기가 공유하는 이동 설정과 발사체 생성을 정의합니다.
 */

#include "Precompiled.hpp"
#include "JetControllerBase.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

#include "ProjectileController.hpp"

using namespace TUK;

JetControllerBase::JetControllerBase(
	Actor*               owner,
	F32                  initialMoveSpeed,
	F32                  initialRotationSpeed,
	const Vector3D<F32>& initialMuzzleOffset) noexcept
	: ComponentBase(owner)
	, moveSpeed(initialMoveSpeed)
	, rotationSpeed(initialRotationSpeed)
	, muzzleOffset(initialMuzzleOffset)
{
}

void JetControllerBase::OnStart(SystemContext& context)
{
	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	projectileMesh = assets->LoadAsset<MeshAsset>("Content/Meshes/SM_Bullet_01/SM_Bullet_01.tukmesh");
	projectileMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/Bullets_M.tukmat");
}

Vector3D<F32> JetControllerBase::GetMuzzleWorldPosition(const Transform* transform) const noexcept
{
	return transform->GetWorldPosition() + transform->TransformDirection(muzzleOffset);
}

void JetControllerBase::SpawnProjectile(
	const Vector3D<F32>&   position,
	const Quaternion<F32>& aimRotation,
	EProjectileSide        side)
{
	if (!projectileMesh || !projectileMaterial)
	{
		return;
	}

	WorldBase* world = GetWorld();

	const bool            isPlayerProjectile = side == EProjectileSide::PLAYER;
	const Vector3D<F32>   direction = aimRotation * Vector3D<F32>::GetForward();
	const Quaternion<F32> rotation = Quaternion<F32>::Euler(90.0f, 0.0f, 0.0f) * aimRotation;

	Actor* projectile = world->Instantiate(position, rotation);
	projectile->SetName(isPlayerProjectile ? "Player Projectile" : "Enemy Projectile");
	projectile->SetTag(isPlayerProjectile ? "PlayerProjectile" : "EnemyProjectile");
	projectile->GetTransform()->SetLocalScale(ProjectileController::SampleVisualScale());

	MeshRenderer* renderer = projectile->AddComponent<MeshRenderer>();
	renderer->SetMesh(projectileMesh);
	renderer->SetMaterial(projectileMaterial);
	renderer->SetColor(
		isPlayerProjectile ? ColorRGBA<F32>(0.2f, 0.8f, 1.0f, 1.0f) : ColorRGBA<F32>(1.0f, 0.3f, 0.2f, 1.0f));

	ProjectileController* controller = projectile->AddComponent<ProjectileController>();
	controller->SetLaunchPosition(position);
	controller->SetLaunchDirection(direction);
	controller->SetMoveSpeed(projectileSpeed);
	controller->SetLifetime(projectileLifetime);
	controller->SetTargetTag(isPlayerProjectile ? "Enemy" : "Player");
}

F32 JetControllerBase::GetMoveSpeed() const noexcept
{
	return moveSpeed;
}

void JetControllerBase::SetMoveSpeed(F32 value) noexcept
{
	moveSpeed = value;
}

F32 JetControllerBase::GetRotationSpeed() const noexcept
{
	return rotationSpeed;
}

void JetControllerBase::SetRotationSpeed(F32 value) noexcept
{
	rotationSpeed = value;
}

F32 JetControllerBase::GetProjectileSpeed() const noexcept
{
	return projectileSpeed;
}

void JetControllerBase::SetProjectileSpeed(F32 value) noexcept
{
	projectileSpeed = value;
}

F32 JetControllerBase::GetProjectileLifetime() const noexcept
{
	return projectileLifetime;
}

void JetControllerBase::SetProjectileLifetime(F32 value) noexcept
{
	projectileLifetime = value;
}

const Vector3D<F32>& JetControllerBase::GetMuzzleOffset() const noexcept
{
	return muzzleOffset;
}

void JetControllerBase::SetMuzzleOffset(const Vector3D<F32>& value) noexcept
{
	muzzleOffset = value;
}
