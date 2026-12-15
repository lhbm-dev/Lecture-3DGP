/**
 * @file
 * @brief 계단 경사면 충돌체의 쐐기 경계 판정과 광선 교차 검사를 정의합니다.
 */

#include "Precompiled.hpp"
#include "StairCollider.hpp"

#include "CubeCollider.hpp"
#include "GameObject.hpp"
#include "SphereCollider.hpp"
#include "Transform.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	void StairCollider::SetCenter(const Vector3D& center) noexcept
	{
		localCenter = center;
	}

	void StairCollider::SetSize(const Vector3D& size) noexcept
	{
		localSize = size;
	}

	void StairCollider::SetSlopeAxis(SlopeAxis axis) noexcept
	{
		slopeAxis = axis;
	}

	bool StairCollider::IsIntersects(const Collider* other) const
	{
		if (const SphereCollider* sphere{ dynamic_cast<const SphereCollider*>(other) })
		{
			return IsIntersects(sphere);
		}

		if (const CubeCollider* cube{ dynamic_cast<const CubeCollider*>(other) })
		{
			return IsIntersects(cube);
		}

		return false;
	}

	bool StairCollider::IsIntersects(const SphereCollider* other) const
	{
		return worldBox.Intersects(other->GetVolume());
	}

	bool StairCollider::IsIntersects(const CubeCollider* other) const
	{
		if (!worldBox.Intersects(other->GetVolume()))
		{
			return false;
		}

		Transform* transform{ GetOwner()->GetComponent<Transform>() };
		if (transform == nullptr)
		{
			return false;
		}

		const Matrix4x4 invWorld{ transform->GetWorldMatrix().GetInverse() };
		Vector3D        cubeCorners[8];
		other->GetVolume().GetCorners(cubeCorners);

		for (const Vector3D& corner : cubeCorners)
		{
			const Vector3D localPoint{ invWorld.MultiplyPoint(corner) };
			if (IsPointInsideWedgeLocal(localPoint))
			{
				return true;
			}
		}

		const Vector3D half{ localSize * 0.5f };
		const Vector3D min{ localCenter - half };
		const Vector3D max{ localCenter + half };
		Vector3D       candidates[8]{
			Vector3D(min.x, min.y, min.z), Vector3D(max.x, min.y, min.z), Vector3D(min.x, min.y, max.z),
			Vector3D(max.x, min.y, max.z), Vector3D(min.x, max.y, min.z), Vector3D(max.x, max.y, min.z),
			Vector3D(min.x, max.y, max.z), Vector3D(max.x, max.y, max.z),
		};

		const Matrix4x4 world{ transform->GetWorldMatrix() };
		for (const Vector3D& candidate : candidates)
		{
			if (!IsPointInsideWedgeLocal(candidate))
			{
				continue;
			}

			const Vector3D worldPoint{ world.MultiplyPoint(candidate) };
			if (other->GetVolume().Contains(Vector3D::Load(worldPoint)) != DirectX::ContainmentType::DISJOINT)
			{
				return true;
			}
		}

		return false;
	}

	bool StairCollider::IsIntersects(const Vector3D& rayOrigin, const Vector3D& rayDir, float& distance) const
	{
		return worldBox.Intersects(Vector3D::Load(rayOrigin), Vector3D::Load(rayDir), distance);
	}

	bool StairCollider::IsIntersects(const DirectX::BoundingFrustum& frustum) const
	{
		return frustum.Intersects(worldBox);
	}

	DirectX::BoundingBox StairCollider::GetBoundingVolume() const
	{
		Vector3D corners[8];
		worldBox.GetCorners(corners);

		Vector3D min = corners[0];
		Vector3D max = corners[0];
		for (int i = 1; i < 8; ++i)
		{
			min = Vector3D::Min(min, corners[i]);
			max = Vector3D::Max(max, corners[i]);
		}

		DirectX::BoundingBox box;
		DirectX::BoundingBox::CreateFromPoints(box, Vector3D::Load(min), Vector3D::Load(max));
		return box;
	}

	void StairCollider::UpdateVolume()
	{
		Transform* transform{ GetOwner()->GetComponent<Transform>() };
		if (transform == nullptr)
		{
			return;
		}

		DirectX::BoundingOrientedBox localBox{ { localCenter.x, localCenter.y, localCenter.z },
											   { localSize.x * 0.5f, localSize.y * 0.5f, localSize.z * 0.5f },
											   { 0.0f, 0.0f, 0.0f, 1.0f } };

		localBox.Transform(worldBox, Matrix4x4::Load(transform->GetWorldMatrix()));
	}

	void StairCollider::OnUpdate(float deltaTime)
	{
		UpdateVolume();
	}

	bool StairCollider::IsPointInsideWedgeLocal(const Vector3D& pointLocal) const
	{
		const float epsilon{ 0.0001f };

		const Vector3D half{ localSize * 0.5f };
		const Vector3D min{ localCenter - half };
		const Vector3D max{ localCenter + half };

		if (pointLocal.x < min.x - epsilon || pointLocal.x > max.x + epsilon)
		{
			return false;
		}

		if (pointLocal.z < min.z - epsilon || pointLocal.z > max.z + epsilon)
		{
			return false;
		}

		if (pointLocal.y < min.y - epsilon || pointLocal.y > max.y + epsilon)
		{
			return false;
		}

		float t{ 0.0f };
		switch (slopeAxis)
		{
			case SlopeAxis::POSITIVE_Z: t = (pointLocal.z - min.z) / std::max(max.z - min.z, epsilon); break;
			case SlopeAxis::NEGATIVE_Z: t = (max.z - pointLocal.z) / std::max(max.z - min.z, epsilon); break;
			case SlopeAxis::POSITIVE_X: t = (pointLocal.x - min.x) / std::max(max.x - min.x, epsilon); break;
			case SlopeAxis::NEGATIVE_X: t = (max.x - pointLocal.x) / std::max(max.x - min.x, epsilon); break;
			default: return false;
		}

		const float topY{ min.y + t * (max.y - min.y) };
		return pointLocal.y <= topY + epsilon;
	}
}
