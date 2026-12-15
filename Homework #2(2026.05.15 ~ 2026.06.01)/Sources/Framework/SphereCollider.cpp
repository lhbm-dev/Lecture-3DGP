/**
 * @file
 * @brief 구형 충돌체의 경계 갱신과 교차 판정 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "SphereCollider.hpp"

#include "CubeCollider.hpp"
#include "GameObject.hpp"
#include "Transform.hpp"

namespace TUK
{
	float SphereCollider::GetRadius() const noexcept
	{
		return localSphere.Radius;
	}

	void SphereCollider::SetRadius(float radius) noexcept
	{
		localSphere.Radius = radius;
	}

	const DirectX::BoundingSphere& SphereCollider::GetVolume() const noexcept
	{
		return worldSphere;
	}

	void SphereCollider::UpdateVolume()
	{
		Transform* transform{ GetOwner()->GetComponent<Transform>() };
		if (transform == nullptr)
		{
			return;
		}

		localSphere.Transform(worldSphere, Matrix4x4::Load(transform->GetWorldMatrix()));
	}

	void SphereCollider::OnUpdate(float deltaTime)
	{
		UpdateVolume();
	}

	bool SphereCollider::IsIntersects(const Collider* other) const
	{
		// 첫 번째 디스패치에서 해당 구형 충돌체를 상대의 가상 함수 IsIntersects에 전달
		return other->IsIntersects(this);
	}

	bool SphereCollider::IsIntersects(const SphereCollider* other) const
	{
		return worldSphere.Intersects(other->worldSphere);
	}

	bool SphereCollider::IsIntersects(const CubeCollider* other) const
	{
		return worldSphere.Intersects(other->GetVolume());
	}

	bool SphereCollider::IsIntersects(const Vector3D& rayOrigin, const Vector3D& rayDir, float& distance) const
	{
		return worldSphere.Intersects(Vector3D::Load(rayOrigin), Vector3D::Load(rayDir), distance);
	}

	bool SphereCollider::IsIntersects(const DirectX::BoundingFrustum& frustum) const
	{
		return frustum.Intersects(worldSphere);
	}

	DirectX::BoundingBox SphereCollider::GetBoundingVolume() const
	{
		DirectX::BoundingBox box;
		DirectX::BoundingBox::CreateFromSphere(box, worldSphere);
		return box;
	}
}
