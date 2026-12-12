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
