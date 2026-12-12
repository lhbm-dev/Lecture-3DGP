#include "Precompiled.hpp"
#include "TargetTracker.hpp"

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"

using namespace TUK;

void TargetTracker::OnUpdate([[maybe_unused]] SystemContext& systemContext)
{
	const Entity*       owner = GetOwner();
	World*              world = GetWorld();
	const Vector3D<F32> position = GetTransform()->GetWorldPosition();

	target = GetTarget();
	if (target &&
		(target->GetTransform()->GetWorldPosition() - position).GetSqrMagnitude() <= releaseRange * releaseRange)
	{
		return;
	}

	target = nullptr;
	F32 closestDistance = detectionRange * detectionRange;
	for (Entity* candidate : world->GetEntities())
	{
		if (candidate == owner || candidate->IsDestroyed() || !candidate->IsEnabled() ||
			!candidate->CompareTag(targetTag))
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
