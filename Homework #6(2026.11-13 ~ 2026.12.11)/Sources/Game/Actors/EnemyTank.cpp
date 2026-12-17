/**
 * @file
 * @brief 적 전차의 전투 컴포넌트 초기화를 정의합니다.
 */

#include "Precompiled.hpp"
#include "EnemyTank.hpp"

#include "../Components/EnemyTankController.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/TargetTracker.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

void EnemyTank::SetAnimatorController(const AnimatorController* value) noexcept
{
	animatorController = value;
}

void EnemyTank::OnStart(SystemContext& context)
{
	constexpr I32 MAX_HEALTH = 30;
	constexpr F32 DETECTION_RANGE = 140.0f;
	constexpr F32 RELEASE_RANGE = 190.0f;
	constexpr F32 SCALE = 2.0f;

	SetTag("Enemy");

	Transform* transform = GetTransform();
	transform->SetLocalRotation(Quaternion<F32>{});
	transform->SetLocalScale(Vector3D<F32>(SCALE, SCALE, SCALE));

	Animator* animator = AddComponent<Animator>();
	if (animatorController)
	{
		animator->SetController(animatorController);
	}

	AddComponent<HealthComponent>()->InitializeHealth(MAX_HEALTH);

	TargetTracker* targetTracker = AddComponent<TargetTracker>();
	targetTracker->SetDetectionRange(DETECTION_RANGE);
	targetTracker->SetReleaseRange(RELEASE_RANGE);

	EnemyTankController* controller = AddComponent<EnemyTankController>();
	controller->SetMuzzleOffset(Vector3D<F32>(0.0f, 1.99f, 3.71f));

	const auto [mesh, material] = LoadTankProjectileAssets(context);
	controller->SetProjectileAssets(mesh, material);

	BoxCollider* collider = AddComponent<BoxCollider>();
	collider->SetCenter(Vector3D<F32>(0.0f, 1.25f, -0.05f));
	collider->SetSize(Vector3D<F32>(2.9f, 2.5f, 6.0f));

	NotifyComponentsReady();
}
