/**
 * @file
 * @brief 활성 충돌체를 관리하고 공간 질의와 고정 시간 간격 충돌 이벤트를 정의합니다.
 */

#include "Precompiled.hpp"
#include "PhysicsSubsystem.hpp"

#include <algorithm>
#include <cmath>
#include <functional>

#include "../Math/BoundingOrientedBox.hpp"
#include "../Math/BoundingSphere.hpp"

#include "../Actors/Actor.hpp"
#include "../Actors/ComponentBase.hpp"
#include "../Actors/Transform.hpp"

#include "Collider.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 지정한 콜라이더가 레이어 마스크를 통과하고 충돌 질의에 참여할 수 있는지 확인합니다.
		 * @param[in] collider 검사할 콜라이더
		 * @param[in] layerMask 허용할 레이어 마스크
		 * @return 질의 대상 포함 여부
		 */
		[[nodiscard]] bool MatchesLayerQuery(const Collider* collider, LayerMask layerMask) noexcept
		{
			if (!collider || !collider->IsQueryEnabled())
			{
				return false;
			}

			const Actor* owner = collider->GetOwner();
			return owner && layerMask.Contains(owner->GetLayer());
		}

		/**
		 * @brief 광선 질의 입력(원점, 방향, 최대 거리)이 유효한지 확인합니다.
		 * @param[in] ray 검사할 광선
		 * @param[in] maxDistance 최대 탐색 거리
		 * @param[in] directionLengthSquared 광선 방향 벡터의 길이 제곱
		 * @return 유한하고 0보다 큰 방향과 음수가 아닌 거리를 가진 경우 참
		 */
		[[nodiscard]] bool IsValidRayQuery(const Ray& ray, F32 maxDistance, F32 directionLengthSquared) noexcept
		{
			if (!ray.origin.IsFinite() || !ray.direction.IsFinite())
			{
				return false;
			}

			if (!std::isfinite(directionLengthSquared) || directionLengthSquared <= 0.0f)
			{
				return false;
			}

			return std::isfinite(maxDistance) && maxDistance >= 0.0f;
		}
	}

	PhysicsSubsystem::PhysicsSubsystem() noexcept
		: AppSubsystem(30)
	{
		collisionMatrix.fill(LayerMask::ALL);
	}

	void PhysicsSubsystem::AddCollider(Collider* collider)
	{
		if (!collider)
		{
			return;
		}

		if (registeredColliders.insert(collider).second)
		{
			colliders.push_back(collider);
		}
	}

	void PhysicsSubsystem::RemoveCollider(Collider* collider) noexcept
	{
		if (registeredColliders.erase(collider) == 0)
		{
			return;
		}

		std::erase(colliders, collider);
		std::erase_if(
			activePairs,
			[collider](const auto& entry)
			{
				return entry.first.first == collider || entry.first.second == collider;
			});
	}

	void PhysicsSubsystem::SetLayerCollision(U8 layerA, U8 layerB, bool enabled) noexcept
	{
		if (layerA >= LayerMask::MAX_LAYER_COUNT || layerB >= LayerMask::MAX_LAYER_COUNT)
		{
			return;
		}

		const U32 bitA = 1u << layerA;
		const U32 bitB = 1u << layerB;
		if (enabled)
		{
			collisionMatrix[layerA] |= bitB;
			collisionMatrix[layerB] |= bitA;
		}
		else
		{
			collisionMatrix[layerA] &= ~bitB;
			collisionMatrix[layerB] &= ~bitA;
		}
	}

	bool PhysicsSubsystem::CanLayersCollide(U8 layerA, U8 layerB) const noexcept
	{
		if (layerA >= LayerMask::MAX_LAYER_COUNT || layerB >= LayerMask::MAX_LAYER_COUNT)
		{
			return false;
		}

		return (collisionMatrix[layerA] & (1u << layerB)) != 0u;
	}

	bool PhysicsSubsystem::Raycast(
		const Ray&                        ray,
		RaycastHit&                       outHit,
		F32                               maxDistance,
		LayerMask                         layerMask,
		const Predicate<const Collider*>& accept) const
	{
		outHit = RaycastHit{};
		const F32 lengthSquared = ray.direction.GetSqrMagnitude();
		if (!IsValidRayQuery(ray, maxDistance, lengthSquared))
		{
			return false;
		}

		const Vector3D<F32> unitDirection = ray.direction / std::sqrt(lengthSquared);
		F32                 bestDistance = maxDistance;
		Collider*           bestCollider = nullptr;

		for (Collider* collider : colliders)
		{
			if (!MatchesLayerQuery(collider, layerMask))
			{
				continue;
			}

			if (accept && !accept(collider))
			{
				continue;
			}

			F32 hitDistance = 0.0f;
			if (!collider->Raycast(ray.origin, unitDirection, hitDistance, bestDistance))
			{
				continue;
			}

			if (!bestCollider || hitDistance < bestDistance)
			{
				bestDistance = hitDistance;
				bestCollider = collider;
			}
		}

		if (!bestCollider)
		{
			return false;
		}

		Actor* owner = bestCollider->GetOwner();
		outHit.actor = owner;
		outHit.collider = bestCollider;
		outHit.transform = owner->GetTransform();
		outHit.point = ray.origin + unitDirection * bestDistance;
		outHit.distance = bestDistance;
		return true;
	}

	bool PhysicsSubsystem::Raycast(
		const Vector3D<F32>& origin,
		const Vector3D<F32>& direction,
		RaycastHit&          outHit,
		F32                  maxDistance,
		LayerMask            layerMask) const noexcept
	{
		return Raycast(Ray{ .origin = origin, .direction = direction }, outHit, maxDistance, layerMask);
	}

	std::vector<RaycastHit> PhysicsSubsystem::RaycastAll(const Ray& ray, F32 maxDistance, LayerMask layerMask) const
	{
		std::vector<RaycastHit> hits;
		const F32               lengthSquared = ray.direction.GetSqrMagnitude();
		if (!IsValidRayQuery(ray, maxDistance, lengthSquared))
		{
			return hits;
		}

		const Vector3D<F32> unitDirection = ray.direction / std::sqrt(lengthSquared);
		for (Collider* collider : colliders)
		{
			if (!MatchesLayerQuery(collider, layerMask))
			{
				continue;
			}

			F32 hitDistance = 0.0f;
			if (collider->Raycast(ray.origin, unitDirection, hitDistance, maxDistance))
			{
				Actor* owner = collider->GetOwner();
				hits.push_back(
					RaycastHit{ .actor = owner,
								.collider = collider,
								.transform = owner->GetTransform(),
								.point = ray.origin + unitDirection * hitDistance,
								.distance = hitDistance });
			}
		}

		std::ranges::sort(
			hits,
			[](const RaycastHit& left, const RaycastHit& right) noexcept
			{
				return left.distance < right.distance;
			});
		return hits;
	}

	std::vector<Collider*> PhysicsSubsystem::OverlapSphere(const Vector3D<F32>& center, F32 radius, LayerMask layerMask)
		const
	{
		std::vector<Collider*> results;
		if (!center.IsFinite() || !std::isfinite(radius) || radius < 0.0f)
		{
			return results;
		}

		const BoundingSphere sphere(center, radius);
		for (Collider* collider : colliders)
		{
			if (MatchesLayerQuery(collider, layerMask) && collider->Intersects(sphere))
			{
				results.push_back(collider);
			}
		}

		return results;
	}

	std::vector<Collider*> PhysicsSubsystem::OverlapBox(
		const Vector3D<F32>&   center,
		const Vector3D<F32>&   halfExtents,
		const Quaternion<F32>& rotation,
		LayerMask              layerMask) const
	{
		std::vector<Collider*> results;
		if (!center.IsFinite() || !halfExtents.IsFinite() || !rotation.IsFinite() || halfExtents.GetX() < 0.0f ||
			halfExtents.GetY() < 0.0f || halfExtents.GetZ() < 0.0f)
		{
			return results;
		}

		const BoundingOrientedBox box(center, halfExtents, rotation.GetNormalized());
		for (Collider* collider : colliders)
		{
			if (MatchesLayerQuery(collider, layerMask) && collider->Intersects(box))
			{
				results.push_back(collider);
			}
		}

		return results;
	}

	bool PhysicsSubsystem::CheckSphere(const Vector3D<F32>& center, F32 radius, LayerMask layerMask) const noexcept
	{
		if (!center.IsFinite() || !std::isfinite(radius) || radius < 0.0f)
		{
			return false;
		}

		const BoundingSphere sphere(center, radius);
		for (const Collider* collider : colliders)
		{
			if (MatchesLayerQuery(collider, layerMask) && collider->Intersects(sphere))
			{
				return true;
			}
		}

		return false;
	}

	bool PhysicsSubsystem::CheckBox(
		const Vector3D<F32>&   center,
		const Vector3D<F32>&   halfExtents,
		const Quaternion<F32>& rotation,
		LayerMask              layerMask) const noexcept
	{
		if (!center.IsFinite() || !halfExtents.IsFinite() || !rotation.IsFinite() || halfExtents.GetX() < 0.0f ||
			halfExtents.GetY() < 0.0f || halfExtents.GetZ() < 0.0f)
		{
			return false;
		}

		const BoundingOrientedBox box(center, halfExtents, rotation.GetNormalized());
		for (const Collider* collider : colliders)
		{
			if (MatchesLayerQuery(collider, layerMask) && collider->Intersects(box))
			{
				return true;
			}
		}

		return false;
	}

	SystemStatus PhysicsSubsystem::OnStartup([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	void PhysicsSubsystem::OnShutdown([[maybe_unused]] SystemContext& context)
	{
		registeredColliders.clear();
		colliders.clear();
		activePairs.clear();
	}

	SystemStatus PhysicsSubsystem::OnEarlyUpdate([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus PhysicsSubsystem::OnFixedUpdate([[maybe_unused]] SystemContext& context)
	{
		std::map<ColliderPair, bool> currentPairs;
		const USize                  colliderCount = colliders.size();
		for (USize firstIndex = 0; firstIndex < colliderCount; ++firstIndex)
		{
			Collider* first = colliders[firstIndex];
			if (!first || !first->IsStarted() || !first->IsQueryEnabled())
			{
				continue;
			}

			const Actor* firstOwner = first->GetOwner();
			for (USize secondIndex = firstIndex + 1; secondIndex < colliderCount; ++secondIndex)
			{
				Collider* second = colliders[secondIndex];
				if (!second || !second->IsStarted() || !second->IsQueryEnabled())
				{
					continue;
				}

				const Actor* secondOwner = second->GetOwner();
				if (firstOwner == secondOwner || firstOwner->GetWorld() != secondOwner->GetWorld())
				{
					continue;
				}

				if (!CanLayersCollide(firstOwner->GetLayer(), secondOwner->GetLayer()))
				{
					continue;
				}

				if (!first->Intersects(second))
				{
					continue;
				}

				const ColliderPair pair = MakePair(first, second);
				currentPairs[pair] = first->IsTrigger() || second->IsTrigger();
			}
		}

		struct PendingEvent final
		{
			ColliderPair  pair{};
			bool          isTrigger = false;
			EContactPhase phase = EContactPhase::ENTER;
		};

		std::vector<PendingEvent> events;
		events.reserve(currentPairs.size() + activePairs.size());

		for (const auto& [pair, wasTrigger] : activePairs)
		{
			const auto current = currentPairs.find(pair);
			if (current == currentPairs.end() || current->second != wasTrigger)
			{
				events.push_back({ pair, wasTrigger, EContactPhase::EXIT });
			}
		}

		for (const auto& [pair, isTrigger] : currentPairs)
		{
			const auto previous = activePairs.find(pair);
			const bool sameContact = previous != activePairs.end() && previous->second == isTrigger;
			events.push_back({ pair, isTrigger, sameContact ? EContactPhase::STAY : EContactPhase::ENTER });
		}

		activePairs = std::move(currentPairs);

		for (const PendingEvent& event : events)
		{
			DispatchContactEvent(event.pair, event.isTrigger, event.phase);
		}

		return SystemStatus::CONTINUE;
	}

	SystemStatus PhysicsSubsystem::OnUpdate([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus PhysicsSubsystem::OnLateUpdate([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	PhysicsSubsystem::ColliderPair PhysicsSubsystem::MakePair(Collider* a, Collider* b) noexcept
	{
		if (std::less<const Collider*>{}(b, a))
		{
			return ColliderPair{ .first = b, .second = a };
		}

		return ColliderPair{ .first = a, .second = b };
	}

	bool PhysicsSubsystem::IsRegistered(const Collider* collider) const noexcept
	{
		return registeredColliders.contains(collider);
	}

	void PhysicsSubsystem::DispatchContactEvent(const ColliderPair& pair, bool isTrigger, EContactPhase phase)
	{
		if (!pair.first || !pair.second)
		{
			return;
		}

		NotifyActor(pair.first, pair.second, isTrigger, phase);
		NotifyActor(pair.second, pair.first, isTrigger, phase);
	}

	void PhysicsSubsystem::NotifyActor(
		Collider*     selfCollider,
		Collider*     otherCollider,
		bool          isTrigger,
		EContactPhase phase)
	{
		if (!IsRegistered(selfCollider) || !IsRegistered(otherCollider) || selfCollider->IsDestroyed() ||
			otherCollider->IsDestroyed())
		{
			return;
		}

		if (phase != EContactPhase::EXIT && (!selfCollider->IsQueryEnabled() || !otherCollider->IsQueryEnabled()))
		{
			return;
		}

		Actor*  selfOwner = selfCollider->GetOwner();
		Actor*  otherOwner = otherCollider->GetOwner();
		if (!selfOwner || !otherOwner || selfOwner->IsDestroyed() || !selfOwner->IsEnabled())
		{
			return;
		}

		// 콜백 실행 중 컴포넌트 목록이 바뀔 수 있으므로 대상 포인터를 먼저 수집합니다.
		std::vector<ComponentBase*> targets;
		for (ComponentBase* component : selfOwner->GetComponents())
		{
			if (component->IsStarted() && component->IsEnabled() && !component->IsDestroyed())
			{
				targets.push_back(component);
			}
		}

		const Collision collision{ .actor = otherOwner,
								   .collider = otherCollider,
								   .selfCollider = selfCollider,
								   .transform = otherOwner->GetTransform() };

		for (ComponentBase* component : targets)
		{
			if (!IsRegistered(selfCollider) || !IsRegistered(otherCollider) || selfOwner->IsDestroyed() ||
				!selfOwner->IsEnabled())
			{
				break;
			}

			if (phase != EContactPhase::EXIT && (!selfCollider->IsQueryEnabled() || !otherCollider->IsQueryEnabled()))
			{
				break;
			}

			if (!component->IsEnabled() || component->IsDestroyed())
			{
				continue;
			}

			if (isTrigger)
			{
				switch (phase)
				{
					case EContactPhase::ENTER:
					{
						component->OnTriggerEnter(otherCollider);
						break;
					}
					case EContactPhase::STAY:
					{
						component->OnTriggerStay(otherCollider);
						break;
					}
					case EContactPhase::EXIT:
					{
						component->OnTriggerExit(otherCollider);
						break;
					}
					default:
					{
						break;
					}
				}
			}
			else
			{
				switch (phase)
				{
					case EContactPhase::ENTER:
					{
						component->OnCollisionEnter(collision);
						break;
					}
					case EContactPhase::STAY:
					{
						component->OnCollisionStay(collision);
						break;
					}
					case EContactPhase::EXIT:
					{
						component->OnCollisionExit(collision);
						break;
					}
					default:
					{
						break;
					}
				}
			}
		}
	}
}
