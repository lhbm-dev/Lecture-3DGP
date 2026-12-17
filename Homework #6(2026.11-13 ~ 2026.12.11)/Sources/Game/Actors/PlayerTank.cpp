/**
 * @file
 * @brief 플레이어 전차의 전투 컴포넌트 초기화를 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerTank.hpp"

#include "../Components/HealthComponent.hpp"
#include "../Components/PlayerAfterimage.hpp"
#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerTankController.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

void PlayerTank::SetCameraController(PlayerCameraController* value) noexcept
{
	cameraController = value;
}

void PlayerTank::SetAnimatorController(const AnimatorController* value) noexcept
{
	animatorController = value;
}

void PlayerTank::OnStart(SystemContext& context)
{
	constexpr I32 MAX_HEALTH = 10;

	SetName("Tank");
	SetTag("Player");

	Transform* transform = GetTransform();
	transform->SetLocalRotation(Quaternion<F32>{});
	transform->SetLocalScale(Vector3D<F32>::GetOne());
	if (cameraController)
	{
		cameraController->SetTarget(transform);
	}

	Animator* animator = AddComponent<Animator>();
	if (animatorController)
	{
		animator->SetController(animatorController);
	}

	AddComponent<HealthComponent>()->InitializeHealth(MAX_HEALTH);
	PlayerTankController* controller = AddComponent<PlayerTankController>();
	controller->SetCameraController(cameraController);

	const auto [mesh, material] = LoadTankProjectileAssets(context);
	controller->SetProjectileAssets(mesh, material);

	BoxCollider* collider = AddComponent<BoxCollider>();
	collider->SetCenter(Vector3D<F32>(0.0f, 1.0f, 0.0f));
	collider->SetSize(Vector3D<F32>(2.4f, 2.0f, 3.6f));

	AddComponent<PlayerAfterimage>();
	NotifyComponentsReady();
}
