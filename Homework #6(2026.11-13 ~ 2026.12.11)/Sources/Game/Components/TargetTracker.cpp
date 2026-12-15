/**
 * @file
 * @brief 탐지 거리와 해제 거리를 기준으로 추적 대상 엔티티를 유지·갱신하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TargetTracker.hpp"

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"

using namespace TUK;

void TargetTracker::OnUpdate([[maybe_unused]] SystemContext& context)
{
	const Entity*       owner = GetOwner();
	World*              world = GetWorld();
	const Vector3D<F32> position = GetTransform()->GetWorldPosition();

	target = GetTarget();
	if (target)
	{
		const F32 sqrDistance = (target->GetTransform()->GetWorldPosition() - position).GetSqrMagnitude();
		if (sqrDistance <= releaseRange * releaseRange)
		{
			return;
		}
	}

	target = nullptr;
	F32 closestDistance = detectionRange * detectionRange;
	for (Entity* candidate : world->GetEntities())
	{
		const bool isValidCandidate = candidate != owner && !candidate->IsDestroyed() && candidate->IsEnabled() &&
									  candidate->CompareTag(targetTag);
		if (!isValidCandidate)
		{
			continue;
		}

		const F32 distance = (candidate->GetTransform()->GetWorldPosition() - position).GetSqrMagnitude();
		if (distance <= closestDistance)
		{
			closestDistance = distance;
			target = candidate;
		}
	}
}

Entity* TargetTracker::GetTarget() const noexcept
{
	if (!target || !IsEnabled() || target == GetOwner())
	{
		return nullptr;
	}

	for (const Entity* entity : GetWorld()->GetEntities())
	{
		if (entity == target)
		{
			return !entity->IsDestroyed() && entity->IsEnabled() && entity->CompareTag(targetTag) ? target : nullptr;
		}
	}

	return nullptr;
}
