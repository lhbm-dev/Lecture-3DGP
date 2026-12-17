/**
 * @file
 * @brief 적 제트기의 전투 컴포넌트 초기화를 정의합니다.
 */

#include "Precompiled.hpp"
#include "EnemyJet.hpp"

#include "../Components/EnemyJetController.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/TargetTracker.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

void EnemyJet::SetAnimatorController(const AnimatorController* value) noexcept
{
	animatorController = value;
}

void EnemyJet::OnStart(SystemContext& context)
{
	constexpr I32 MAX_HEALTH = 30;
	constexpr F32 DETECTION_RANGE = 175.0f;
	constexpr F32 RELEASE_RANGE = 230.0f;

	SetTag("Enemy");

	Transform* transform = GetTransform();
	transform->SetLocalRotation(Quaternion<F32>{});
	transform->SetLocalScale(Vector3D<F32>::GetOne());

	Animator* animator = AddComponent<Animator>();
	if (animatorController)
	{
		animator->SetController(animatorController);
	}

	AddComponent<HealthComponent>()->InitializeHealth(MAX_HEALTH);

	TargetTracker* targetTracker = AddComponent<TargetTracker>();
	targetTracker->SetDetectionRange(DETECTION_RANGE);
	targetTracker->SetReleaseRange(RELEASE_RANGE);

	EnemyJetController* controller = AddComponent<EnemyJetController>();

	controller->SetMuzzleOffset(Vector3D<F32>(0.0f, -0.40f, 5.67f));

	const auto [mesh, material] = LoadJetProjectileAssets(context);
	controller->SetProjectileAssets(mesh, material);

	BoxCollider* collider = AddComponent<BoxCollider>();
	collider->SetSize(Vector3D<F32>(11.0f, 5.0f, 12.0f));

	NotifyComponentsReady();
}
