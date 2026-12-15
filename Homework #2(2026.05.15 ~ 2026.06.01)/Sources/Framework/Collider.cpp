/**
 * @file
 * @brief 충돌체 컴포넌트의 기본 동작과 물리 시스템 등록 해제를 정의합니다.
 */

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
