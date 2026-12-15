/**
 * @file
 * @brief 충돌체 컴포넌트의 경계 교차 검사 및 갱신 흐름을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Collider.hpp"

namespace TUK
{
	bool Collider::Intersects(const Collider& other) const
	{
		return GetWorldAABB().Intersects(other.GetWorldAABB());
	}

	void Collider::OnAttach()
	{
		UpdateBounds();
	}

	void Collider::OnUpdate()
	{
		UpdateBounds();
	}
}
