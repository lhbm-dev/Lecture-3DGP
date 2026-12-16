/**
 * @file
 * @brief 플레이어 제트기의 전투 컴포넌트 초기화를 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerJet.hpp"

#include "../Components/HealthComponent.hpp"
#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerJetController.hpp"

#include "Framework/Core.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

void PlayerJet::SetCameraController(PlayerCameraController* value) noexcept
{
	cameraController = value;
}

void PlayerJet::OnStart(SystemContext& context)
{
	constexpr I32 MAX_HEALTH = 10;
	constexpr F32 MOVE_SPEED = 20.0f;
	constexpr F32 ROTATION_SPEED = 0.1f;

	SetName("Jet");
	SetTag("Player");

	Transform* transform = GetTransform();
	transform->SetLocalRotation(Quaternion<F32>{});
	transform->SetLocalScale(Vector3D<F32>::GetOne());
	if (cameraController)
	{
		cameraController->SetTarget(transform);
	}

	AddComponent<HealthComponent>()->InitializeHealth(MAX_HEALTH);
	PlayerJetController* controller = AddComponent<PlayerJetController>();
	controller->SetMoveSpeed(MOVE_SPEED);
	controller->SetRotationSpeed(ROTATION_SPEED);
	controller->SetMuzzleOffset(Vector3D<F32>(0.0f, 0.0f, 5.5f));

	const auto [mesh, material] = LoadProjectileAssets(context);
	controller->SetProjectileAssets(mesh, material);

	BoxCollider* collider = AddComponent<BoxCollider>();
	collider->SetSize(Vector3D<F32>(2.0f, 1.0f, 2.0f));

	NotifyComponentsReady();
}
