#include "Precompiled.hpp"
#include "Collider.hpp"

#include "PhysicsSystem.hpp"

namespace TUK
{
	bool Collider::IsTrigger() const noexcept
	{
		return isTrigger;
	}

	void Collider::SetTrigger(bool newIsTrigger) noexcept
	{
		isTrigger = newIsTrigger;
	}

	bool Collider::IsStatic() const noexcept
	{
		return isStatic;
	}

	void Collider::SetStatic(bool newIsStatic) noexcept
	{
		if (isStatic == newIsStatic)
		{
			return;
		}

		isStatic = newIsStatic;
		PhysicsSystem::GetInstance().RegisterStaticObjectsToGrid();
	}

	void Collider::OnEnable()
	{
		PhysicsSystem::GetInstance().AddCollider(this);
	}

	void Collider::OnDisable()
	{
		PhysicsSystem::GetInstance().RemoveCollider(this);
	}
}
