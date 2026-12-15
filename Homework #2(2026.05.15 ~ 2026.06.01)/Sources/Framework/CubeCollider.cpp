/**
 * @file
 * @brief 방향성 상자 충돌체의 경계 갱신과 교차 판정 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "CubeCollider.hpp"

#include "GameObject.hpp"
#include "SphereCollider.hpp"
#include "Transform.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	void CubeCollider::SetCenter(const Vector3D& center) noexcept
	{
		localBox.Center = { center.x, center.y, center.z };
	}

	void CubeCollider::SetSize(const Vector3D& size) noexcept
	{
		localBox.Extents = { size.x * 0.5f, size.y * 0.5f, size.z * 0.5f };
	}

	Vector3D CubeCollider::GetSize() const noexcept
	{
		return Vector3D{ localBox.Extents.x * 2.0f, localBox.Extents.y * 2.0f, localBox.Extents.z * 2.0f };
	}

	const DirectX::BoundingOrientedBox& CubeCollider::GetVolume() const noexcept
	{
		return worldBox;
	}

	bool CubeCollider::IsIntersects(const Collider* other) const
	{
		return other->IsIntersects(this);
	}

	bool CubeCollider::IsIntersects(const SphereCollider* other) const
	{
		return other->IsIntersects(this);
	}

	bool CubeCollider::IsIntersects(const CubeCollider* other) const
	{
		return worldBox.Intersects(other->worldBox);
	}

	bool CubeCollider::IsIntersects(const Vector3D& rayOrigin, const Vector3D& rayDir, float& distance) const
	{
		return worldBox.Intersects(Vector3D::Load(rayOrigin), Vector3D::Load(rayDir), distance);
	}

	bool CubeCollider::IsIntersects(const DirectX::BoundingFrustum& frustum) const
	{
		return frustum.Intersects(worldBox);
	}

	void CubeCollider::UpdateVolume()
	{
		Transform* transform{ GetOwner()->GetComponent<Transform>() };
		if (transform == nullptr)
		{
			return;
		}

		localBox.Transform(worldBox, Matrix4x4::Load(transform->GetWorldMatrix()));
	}

	void CubeCollider::OnUpdate(float deltaTime)
	{
		UpdateVolume();
	}

	DirectX::BoundingBox CubeCollider::GetBoundingVolume() const
	{
		Vector3D corners[8];
		worldBox.GetCorners(corners);

		Vector3D min = corners[0];
		Vector3D max = corners[0];

		for (int i{ 1 }; i < 8; ++i)
		{
			min = Vector3D::Min(min, corners[i]);
			max = Vector3D::Max(max, corners[i]);
		}

		DirectX::BoundingBox box;
		DirectX::BoundingBox::CreateFromPoints(box, Vector3D::Load(min), Vector3D::Load(max));
		return box;
	}
}
