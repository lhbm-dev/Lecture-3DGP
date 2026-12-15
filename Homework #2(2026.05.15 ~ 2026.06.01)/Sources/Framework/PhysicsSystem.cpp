/**
 * @file
 * @brief 공간 그리드 기반 충돌 검사와 광선 교차 판정 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PhysicsSystem.hpp"

#include "Collider.hpp"
#include "GameObject.hpp"
#include "Transform.hpp"

namespace TUK
{
	PhysicsSystem::PhysicsSystem()
	{
		CreateGrid();
	}

	void PhysicsSystem::Update(float fixedDeltaTime)
	{
		isProcessingPhysics = true;
		ProcessPhysics(fixedDeltaTime);
		isProcessingPhysics = false;
		ApplyPendingColliderChanges();
	}

	void PhysicsSystem::RegisterCollider(Collider* newCollider)
	{
		AddCollider(newCollider);
	}

	void PhysicsSystem::UnregisterCollider(Collider* newCollider)
	{
		RemoveCollider(newCollider);
	}

	void PhysicsSystem::AddCollider(Collider* newCollider)
	{
		if (newCollider == nullptr)
		{
			return;
		}

		if (isProcessingPhysics)
		{
			pendingAddColliders.emplace_back(newCollider);
			return;
		}

		if (std::find(colliders.begin(), colliders.end(), newCollider) == colliders.end())
		{
			colliders.emplace_back(newCollider);

			if (newCollider->IsStatic())
			{
				RegisterStaticObjectsToGrid();
			}
		}
	}

	void PhysicsSystem::RemoveCollider(Collider* newCollider)
	{
		if (newCollider == nullptr)
		{
			return;
		}

		if (isProcessingPhysics)
		{
			pendingRemoveColliders.emplace_back(newCollider);
			return;
		}

		std::vector<Collider*>::iterator it{ std::find(colliders.begin(), colliders.end(), newCollider) };
		if (it != colliders.end())
		{
			colliders.erase(it);
			RemoveColliderFromCollisionHistory(newCollider);

			if (newCollider->IsStatic())
			{
				RegisterStaticObjectsToGrid();
			}
		}
	}

	bool PhysicsSystem::CheckCollision(Collider* newCollider) const
	{
		return IsCollidingWithStatic(newCollider);
	}

	bool PhysicsSystem::IsCollidingWithStatic(Collider* newCollider) const
	{
		if (newCollider == nullptr || newCollider->GetOwner() == nullptr)
		{
			return false;
		}

		const DirectX::BoundingBox aabb{ newCollider->GetBoundingVolume() };

		const int minX{ static_cast<int>((aabb.Center.x - aabb.Extents.x - gridOrigin.x) / cellSize) };
		const int minZ{ static_cast<int>((aabb.Center.z - aabb.Extents.z - gridOrigin.z) / cellSize) };
		const int maxX{ static_cast<int>((aabb.Center.x + aabb.Extents.x - gridOrigin.x) / cellSize) };
		const int maxZ{ static_cast<int>((aabb.Center.z + aabb.Extents.z - gridOrigin.z) / cellSize) };

		for (int z{ minZ }; z <= maxZ; ++z)
		{
			for (int x{ minX }; x <= maxX; ++x)
			{
				if (x >= 0 && x < gridWidth && z >= 0 && z < gridHeight)
				{
					for (Collider* staticCol : grid[z][x].staticColliders)
					{
						if (staticCol == nullptr || staticCol == newCollider || staticCol->GetOwner() == nullptr)
						{
							continue;
						}

						const std::wstring& name{ staticCol->GetOwner()->GetName() };
						if (name.find(L"Wall") != std::wstring::npos || name.find(L"Stair") != std::wstring::npos)
						{
							if (newCollider->IsIntersects(staticCol))
							{
								return true;
							}
						}
					}
				}
			}
		}

		return false;
	}

	bool PhysicsSystem::Raycast(
		const Vector3D& rayOrigin,
		const Vector3D& rayDir,
		RaycastHit&     newHitInfo,
		float           maxDistance) const
	{
		Collider* closestCollider{ nullptr };
		float     minDistance{ maxDistance };

		for (Collider* col : colliders)
		{
			const GameObject* owner{ col != nullptr ? col->GetOwner() : nullptr };
			const bool        isActiveCollider{ owner != nullptr && !owner->IsDestroyed() && owner->IsActive() };
			if (!isActiveCollider)
			{
				continue;
			}

			float distance{ 0.0f };
			if (col->IsIntersects(rayOrigin, rayDir, distance) && distance <= minDistance)
			{
				minDistance = distance;
				closestCollider = col;
			}
		}

		if (closestCollider == nullptr)
		{
			return false;
		}

		newHitInfo.collider = closestCollider;
		newHitInfo.gameObject = closestCollider->GetOwner();
		newHitInfo.distance = minDistance;
		newHitInfo.point = rayOrigin + rayDir.GetNormalized() * minDistance;
		newHitInfo.normal = Vector3D::GetUp();

		return true;
	}

	bool PhysicsSystem::Raycast(const Vector3D& rayOrigin, const Vector3D& rayDir, float maxDistance) const
	{
		RaycastHit hitInfo;
		return Raycast(rayOrigin, rayDir, hitInfo, maxDistance);
	}

	GameObject* PhysicsSystem::Raycast(const Vector3D& rayOrigin, const Vector3D& rayDir, float* newDistance) const
	{
		RaycastHit hitInfo;
		if (Raycast(rayOrigin, rayDir, hitInfo) == false)
		{
			if (newDistance != nullptr)
			{
				*newDistance = std::numeric_limits<float>::max();
			}

			return nullptr;
		}

		if (newDistance != nullptr)
		{
			*newDistance = hitInfo.distance;
		}

		return hitInfo.gameObject;
	}

	void PhysicsSystem::Clear()
	{
		colliders.clear();
		pendingAddColliders.clear();
		pendingRemoveColliders.clear();
		previousCollisions.clear();

		for (std::vector<Cell>& row : grid)
		{
			for (Cell& cell : row)
			{
				cell.staticColliders.clear();
				cell.dynamicColliders.clear();
			}
		}
	}

	void PhysicsSystem::ApplyPendingColliderChanges()
	{
		if (pendingRemoveColliders.empty() == false)
		{
			std::sort(pendingRemoveColliders.begin(), pendingRemoveColliders.end());
			pendingRemoveColliders.erase(
				std::unique(pendingRemoveColliders.begin(), pendingRemoveColliders.end()),
				pendingRemoveColliders.end());
			for (Collider* collider : pendingRemoveColliders)
			{
				if (collider == nullptr)
				{
					continue;
				}

				std::vector<Collider*>::iterator it{ std::find(colliders.begin(), colliders.end(), collider) };
				if (it != colliders.end())
				{
					const bool wasStatic{ (*it)->IsStatic() };
					colliders.erase(it);
					RemoveColliderFromCollisionHistory(collider);
					if (wasStatic)
					{
						RegisterStaticObjectsToGrid();
					}
				}
			}

			pendingRemoveColliders.clear();
		}

		if (pendingAddColliders.empty() == false)
		{
			std::sort(pendingAddColliders.begin(), pendingAddColliders.end());
			pendingAddColliders.erase(
				std::unique(pendingAddColliders.begin(), pendingAddColliders.end()),
				pendingAddColliders.end());
			for (Collider* collider : pendingAddColliders)
			{
				if (collider == nullptr)
				{
					continue;
				}

				if (std::find(colliders.begin(), colliders.end(), collider) == colliders.end())
				{
					colliders.emplace_back(collider);
					if (collider->IsStatic())
					{
						RegisterStaticObjectsToGrid();
					}
				}
			}

			pendingAddColliders.clear();
		}
	}

	void PhysicsSystem::RemoveColliderFromCollisionHistory(Collider* newCollider)
	{
		if (newCollider == nullptr)
		{
			return;
		}

		std::erase_if(
			previousCollisions,
			[newCollider](const ColliderPair& pair)
			{
				return pair.c1 == newCollider || pair.c2 == newCollider;
			});
	}

	void PhysicsSystem::ProcessPhysics(float fixedDeltaTime)
	{
		for (std::vector<Cell>& row : grid)
		{
			for (Cell& cell : row)
			{
				cell.dynamicColliders.clear();
			}
		}

		std::vector<Collider*> dynamicColliders;
		for (Collider* col : colliders)
		{
			const GameObject* owner{ col != nullptr ? col->GetOwner() : nullptr };
			const bool        isActiveCollider{ owner != nullptr && !owner->IsDestroyed() && owner->IsActive() };
			if (!isActiveCollider)
			{
				continue;
			}

			if (col->IsStatic() == false)
			{
				dynamicColliders.emplace_back(col);

				const DirectX::BoundingBox aabb{ col->GetBoundingVolume() };

				const int minX{ static_cast<int>((aabb.Center.x - aabb.Extents.x - gridOrigin.x) / cellSize) };
				const int minZ{ static_cast<int>((aabb.Center.z - aabb.Extents.z - gridOrigin.z) / cellSize) };
				const int maxX{ static_cast<int>((aabb.Center.x + aabb.Extents.x - gridOrigin.x) / cellSize) };
				const int maxZ{ static_cast<int>((aabb.Center.z + aabb.Extents.z - gridOrigin.z) / cellSize) };

				for (int z{ minZ }; z <= maxZ; ++z)
				{
					for (int x{ minX }; x <= maxX; ++x)
					{
						if (x >= 0 && x < gridWidth && z >= 0 && z < gridHeight)
						{
							grid[z][x].dynamicColliders.emplace_back(col);
						}
					}
				}
			}
		}

		std::set<ColliderPair> currentCollisions;
		for (Collider* col1 : dynamicColliders)
		{
			if (col1 == nullptr || col1->GetOwner() == nullptr)
			{
				continue;
			}

			const DirectX::BoundingBox aabb{ col1->GetBoundingVolume() };

			const int minX{ static_cast<int>((aabb.Center.x - aabb.Extents.x - gridOrigin.x) / cellSize) };
			const int minZ{ static_cast<int>((aabb.Center.z - aabb.Extents.z - gridOrigin.z) / cellSize) };
			const int maxX{ static_cast<int>((aabb.Center.x + aabb.Extents.x - gridOrigin.x) / cellSize) };
			const int maxZ{ static_cast<int>((aabb.Center.z + aabb.Extents.z - gridOrigin.z) / cellSize) };

			for (int z{ minZ }; z <= maxZ; ++z)
			{
				for (int x{ minX }; x <= maxX; ++x)
				{
					if (x >= 0 && x < gridWidth && z >= 0 && z < gridHeight)
					{
						for (Collider* col2 : grid[z][x].dynamicColliders)
						{
							if (col2 == nullptr || col2->GetOwner() == nullptr)
							{
								continue;
							}

							if (reinterpret_cast<uintptr_t>(col1) <= reinterpret_cast<uintptr_t>(col2))
							{
								continue;
							}

							if (col1->IsIntersects(col2))
							{
								currentCollisions.insert({ col1, col2 });
							}
						}

						for (Collider* col2 : grid[z][x].staticColliders)
						{
							if (col2 == nullptr || col2->GetOwner() == nullptr)
							{
								continue;
							}

							if (col1->IsIntersects(col2))
							{
								const uintptr_t ptr1{ reinterpret_cast<uintptr_t>(col1) };
								const uintptr_t ptr2{ reinterpret_cast<uintptr_t>(col2) };
								currentCollisions.insert(
									ptr1 < ptr2 ? ColliderPair{ col1, col2 } : ColliderPair{ col2, col1 });
							}
						}
					}
				}
			}
		}

		for (const ColliderPair& pair : currentCollisions)
		{
			if (pair.c1 == nullptr || pair.c2 == nullptr || pair.c1->GetOwner() == nullptr ||
				pair.c2->GetOwner() == nullptr)
			{
				continue;
			}

			GameObject* owner1{ pair.c1->GetOwner() };
			GameObject* owner2{ pair.c2->GetOwner() };
			if (owner1 == nullptr || owner2 == nullptr || owner1->IsDestroyed() || owner2->IsDestroyed())
			{
				continue;
			}

			if (previousCollisions.find(pair) != previousCollisions.end())
			{
				owner1->NotifyCollisionStay(pair.c2);
				if (pair.c2->GetOwner() != nullptr && pair.c2->GetOwner()->IsDestroyed() == false)
				{
					pair.c2->GetOwner()->NotifyCollisionStay(pair.c1);
				}
			}
			else
			{
				owner1->NotifyCollisionEnter(pair.c2);
				if (pair.c2->GetOwner() != nullptr && pair.c2->GetOwner()->IsDestroyed() == false)
				{
					pair.c2->GetOwner()->NotifyCollisionEnter(pair.c1);
				}
			}
		}

		for (const ColliderPair& pair : previousCollisions)
		{
			if (pair.c1 == nullptr || pair.c2 == nullptr || pair.c1->GetOwner() == nullptr ||
				pair.c2->GetOwner() == nullptr)
			{
				continue;
			}

			if (currentCollisions.find(pair) == currentCollisions.end())
			{
				pair.c1->GetOwner()->NotifyCollisionExit(pair.c2);
				pair.c2->GetOwner()->NotifyCollisionExit(pair.c1);
			}
		}

		previousCollisions = std::move(currentCollisions);
	}

	std::vector<Collider*> PhysicsSystem::OverlapBox(const Vector3D& center, const Vector3D& halfExtents) const
	{
		std::vector<Collider*> result;

		DirectX::BoundingBox queryBox{};
		queryBox.Center = center;
		queryBox.Extents = halfExtents;

		for (Collider* col : colliders)
		{
			if (col == nullptr || col->GetOwner() == nullptr || col->GetOwner()->IsActive() == false)
			{
				continue;
			}

			if (queryBox.Intersects(col->GetBoundingVolume()))
			{
				result.emplace_back(col);
			}
		}

		return result;
	}

	void PhysicsSystem::CreateGrid()
	{
		grid.assign(gridHeight, std::vector<Cell>(gridWidth));
		isGridInitialized = true;
	}

	void PhysicsSystem::RegisterStaticObjectsToGrid()
	{
		if (isGridInitialized == false)
		{
			return;
		}

		for (std::vector<Cell>& row : grid)
		{
			for (Cell& cell : row)
			{
				cell.staticColliders.clear();
			}
		}

		for (Collider* col : colliders)
		{
			if (col == nullptr || col->GetOwner() == nullptr || col->GetOwner()->IsActive() == false)
			{
				continue;
			}

			if (!col->IsStatic())
			{
				continue;
			}

			const DirectX::BoundingBox aabb{ col->GetBoundingVolume() };

			const int minX{ static_cast<int>((aabb.Center.x - aabb.Extents.x - gridOrigin.x) / cellSize) };
			const int minZ{ static_cast<int>((aabb.Center.z - aabb.Extents.z - gridOrigin.z) / cellSize) };
			const int maxX{ static_cast<int>((aabb.Center.x + aabb.Extents.x - gridOrigin.x) / cellSize) };
			const int maxZ{ static_cast<int>((aabb.Center.z + aabb.Extents.z - gridOrigin.z) / cellSize) };

			for (int z{ minZ }; z <= maxZ; ++z)
			{
				if (z < 0 || z >= gridHeight)
				{
					continue;
				}

				for (int x{ minX }; x <= maxX; ++x)
				{
					if (x < 0 || x >= gridWidth)
					{
						continue;
					}

					grid[z][x].staticColliders.emplace_back(col);
				}
			}
		}
	}

	std::vector<Collider*> PhysicsSystem::GetNearbyStaticColliders(Collider* newCollider) const
	{
		std::vector<Collider*> result;
		if (newCollider == nullptr || newCollider->GetOwner() == nullptr)
		{
			return result;
		}

		const DirectX::BoundingBox aabb{ newCollider->GetBoundingVolume() };

		const int minX{ static_cast<int>((aabb.Center.x - aabb.Extents.x - gridOrigin.x) / cellSize) };
		const int minZ{ static_cast<int>((aabb.Center.z - aabb.Extents.z - gridOrigin.z) / cellSize) };
		const int maxX{ static_cast<int>((aabb.Center.x + aabb.Extents.x - gridOrigin.x) / cellSize) };
		const int maxZ{ static_cast<int>((aabb.Center.z + aabb.Extents.z - gridOrigin.z) / cellSize) };

		const bool outOfGrid{ maxX < 0 || maxZ < 0 || minX >= gridWidth || minZ >= gridHeight };

		if (!outOfGrid)
		{
			for (int z{ minZ }; z <= maxZ; ++z)
			{
				if (z < 0 || z >= gridHeight)
				{
					continue;
				}

				for (int x{ minX }; x <= maxX; ++x)
				{
					if (x < 0 || x >= gridWidth)
					{
						continue;
					}

					for (Collider* staticCol : grid[z][x].staticColliders)
					{
						if (staticCol == nullptr || staticCol == newCollider || staticCol->GetOwner() == nullptr)
						{
							continue;
						}

						result.emplace_back(staticCol);
					}
				}
			}
		}

		// 대상이 격자 바깥에 있거나 격자 검색 결과가 없으면 모든 정적 충돌체를 검사합니다.
		if (outOfGrid || result.empty())
		{
			for (Collider* staticCol : colliders)
			{
				if (staticCol == nullptr || staticCol == newCollider || staticCol->GetOwner() == nullptr)
				{
					continue;
				}

				if (!staticCol->IsStatic())
				{
					continue;
				}

				result.emplace_back(staticCol);
			}
		}

		std::sort(result.begin(), result.end());
		result.erase(std::unique(result.begin(), result.end()), result.end());

		return result;
	}
}
