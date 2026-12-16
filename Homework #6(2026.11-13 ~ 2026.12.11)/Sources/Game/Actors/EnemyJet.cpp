/**
 * @file
 * @brief 적 제트기의 전투 컴포넌트 초기화를 정의합니다.
 */

#include "Precompiled.hpp"
#include "EnemyJet.hpp"

#include "../Components/EnemyJetController.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/TargetTracker.hpp"

#include "Framework/Core.hpp"
#include "Framework/Physics.hpp"

using namespace TUK;

void EnemyJet::OnStart(SystemContext& context)
{
	constexpr I32 MAX_HEALTH = 5;
	constexpr F32 DETECTION_RANGE = 50.0f;
	constexpr F32 RELEASE_RANGE = 70.0f;

	SetTag("Enemy");

	Transform* transform = GetTransform();
	transform->SetLocalRotation(Quaternion<F32>{});
	transform->SetLocalScale(Vector3D<F32>::GetOne());

	AddComponent<HealthComponent>()->InitializeHealth(MAX_HEALTH);

	TargetTracker* targetTracker = AddComponent<TargetTracker>();
	targetTracker->SetDetectionRange(DETECTION_RANGE);
	targetTracker->SetReleaseRange(RELEASE_RANGE);

	EnemyJetController* controller = AddComponent<EnemyJetController>();

	const auto [mesh, material] = LoadProjectileAssets(context);
	controller->SetProjectileAssets(mesh, material);

	BoxCollider* collider = AddComponent<BoxCollider>();
	collider->SetSize(Vector3D<F32>(11.0f, 5.0f, 12.0f));

	NotifyComponentsReady();
}
