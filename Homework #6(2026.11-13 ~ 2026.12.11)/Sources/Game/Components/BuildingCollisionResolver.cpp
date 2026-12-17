/**
 * @file
 * @brief 정적 건물·성벽 충돌체와의 겹침을 검사하고 기체 위치를 바깥으로 보정하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "BuildingCollisionResolver.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Framework/Actors.hpp"

using namespace TUK;

bool BuildingCollisionResolver::Resolve(
	const PhysicsSubsystem& physics,
	Vector3D<F32>&          position,
	F32                     radius,
	F32                     bottomOffset,
	F32                     topOffset) const
{
	const F32           centerYOffset = (bottomOffset + topOffset) * 0.5f;
	const F32           halfHeight = std::max(0.0f, (topOffset - bottomOffset) * 0.5f);
	const Vector3D<F32> queryCenter = position + Vector3D<F32>(0.0f, centerYOffset, 0.0f);
	const F32           queryRadius = std::hypot(radius, halfHeight) + 0.5f;

	const std::vector<Collider*> overlaps =
		physics.OverlapSphere(queryCenter, queryRadius, LayerMask::FromLayer(BUILDING_LAYER));
	bool collided = false;

	for (const Collider* collider : overlaps)
	{
		if (!collider || collider->IsTrigger() || !collider->CompareTag("Building"))
		{
			continue;
		}

		const BoxCollider* box = dynamic_cast<const BoxCollider*>(collider);
		if (!box)
		{
			continue;
		}

		const Transform*    buildingTransform = box->GetTransform();
		const Vector3D<F32> boxCenter = box->GetCenter();
		const Vector3D<F32> halfSize = box->GetSize() * 0.5f;
		const Vector3D<F32> boxMin = boxCenter - halfSize;
		const Vector3D<F32> boxMax = boxCenter + halfSize;

		Vector3D<F32> localPos = buildingTransform->InverseTransformPoint(position);
		const F32     actorBottomY = localPos.GetY() + bottomOffset;
		const F32     actorTopY = localPos.GetY() + topOffset;
		if (actorBottomY >= boxMax.GetY() || actorTopY <= boxMin.GetY())
		{
			continue;
		}

		const F32 closestX = std::clamp(localPos.GetX(), boxMin.GetX(), boxMax.GetX());
		const F32 closestZ = std::clamp(localPos.GetZ(), boxMin.GetZ(), boxMax.GetZ());
		const F32 deltaX = localPos.GetX() - closestX;
		const F32 deltaZ = localPos.GetZ() - closestZ;
		const F32 distSq = deltaX * deltaX + deltaZ * deltaZ;
		if (distSq >= radius * radius)
		{
			continue;
		}

		const F32 penetrationTop = boxMax.GetY() - actorBottomY;
		if (distSq > 1.0e-6f)
		{
			const F32 distance = std::sqrt(distSq);
			const F32 penetrationHorizontal = radius - distance;
			if (penetrationTop > 0.0f && penetrationTop < penetrationHorizontal && penetrationTop < 1.5f)
			{
				localPos.SetY(boxMax.GetY() - bottomOffset);
			}
			else
			{
				localPos.SetX(localPos.GetX() + (deltaX / distance) * penetrationHorizontal);
				localPos.SetZ(localPos.GetZ() + (deltaZ / distance) * penetrationHorizontal);
			}
		}
		else
		{
			const F32 toMinX = localPos.GetX() - boxMin.GetX();
			const F32 toMaxX = boxMax.GetX() - localPos.GetX();
			const F32 toMinZ = localPos.GetZ() - boxMin.GetZ();
			const F32 toMaxZ = boxMax.GetZ() - localPos.GetZ();
			const F32 minHorizontal = std::min({ toMinX, toMaxX, toMinZ, toMaxZ });
			if (penetrationTop > 0.0f && penetrationTop < minHorizontal + radius && penetrationTop < 1.5f)
			{
				localPos.SetY(boxMax.GetY() - bottomOffset);
			}
			else if (minHorizontal == toMinX)
			{
				localPos.SetX(boxMin.GetX() - radius);
			}
			else if (minHorizontal == toMaxX)
			{
				localPos.SetX(boxMax.GetX() + radius);
			}
			else if (minHorizontal == toMinZ)
			{
				localPos.SetZ(boxMin.GetZ() - radius);
			}
			else
			{
				localPos.SetZ(boxMax.GetZ() + radius);
			}
		}

		position = buildingTransform->TransformPoint(localPos);
		collided = true;
	}

	return collided;
}
