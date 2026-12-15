/**
 * @file
 * @brief 부모-자식 변환 계층과 로컬·월드 변환 행렬 계산을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Transform.hpp"

namespace TUK
{
	const Vector3D& Transform::GetLocalPosition() const
	{
		return position;
	}

	void Transform::SetLocalPosition(const Vector3D& newPosition)
	{
		position = newPosition;
	}

	const Quaternion& Transform::GetLocalRotation() const
	{
		return rotation;
	}

	void Transform::SetLocalRotation(const Quaternion& newRotation)
	{
		rotation = Quaternion::Normalize(newRotation);
	}

	const Vector3D& Transform::GetLocalScale() const
	{
		return scale;
	}

	void Transform::SetLocalScale(const Vector3D& newScale)
	{
		scale = newScale;
	}

	Vector3D Transform::GetWorldPosition() const
	{
		return GetWorldMatrix().GetWorldPosition();
	}

	void Transform::SetWorldPosition(const Vector3D& newPosition)
	{
		if (!parent)
		{
			position = newPosition;
			return;
		}

		Matrix4x4 parentWorldInverse;
		if (parent->GetWorldMatrix().TryGetInverse(parentWorldInverse))
		{
			position = parentWorldInverse.MultiplyPoint(newPosition);
			return;
		}

		position = newPosition;
	}

	Quaternion Transform::GetWorldRotation() const
	{
		return GetWorldMatrix().GetRotation();
	}

	void Transform::SetWorldRotation(const Quaternion& newRotation)
	{
		const Quaternion normalizedRotation = Quaternion::Normalize(newRotation);

		if (!parent)
		{
			rotation = normalizedRotation;
			return;
		}

		const Quaternion parentWorldRotation = parent->GetWorldRotation();
		rotation = Quaternion::Normalize(normalizedRotation * Quaternion::Inverse(parentWorldRotation));
	}

	Vector3D Transform::GetWorldScale() const
	{
		return GetWorldMatrix().GetScale();
	}

	void Transform::SetWorldScale(const Vector3D& newScale)
	{
		if (!parent)
		{
			scale = newScale;
			return;
		}

		const Vector3D parentWorldScale = parent->GetWorldScale();
		scale.x = std::abs(parentWorldScale.x) > Mathf::EPSILON ? (newScale.x / parentWorldScale.x) : newScale.x;
		scale.y = std::abs(parentWorldScale.y) > Mathf::EPSILON ? (newScale.y / parentWorldScale.y) : newScale.y;
		scale.z = std::abs(parentWorldScale.z) > Mathf::EPSILON ? (newScale.z / parentWorldScale.z) : newScale.z;
	}

	Transform* Transform::GetParent()
	{
		return parent;
	}

	const Transform* Transform::GetParent() const
	{
		return parent;
	}

	Matrix4x4 Transform::GetLocalMatrix() const
	{
		return Matrix4x4::TRS(position, rotation, scale);
	}

	Matrix4x4 Transform::GetWorldMatrix() const
	{
		const Matrix4x4 localMatrix = GetLocalMatrix();
		return parent ? (localMatrix * parent->GetWorldMatrix()) : localMatrix;
	}
}
