/**
 * @file
 * @brief 계층적 위치·회전·스케일 변환과 월드 행렬 캐시 갱신을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Transform.hpp"

#include "Matrix4x4.hpp"

namespace TUK
{
	void Transform::OnDestroy()
	{
		if (parent != nullptr)
		{
			std::vector<Transform*>& pc{ parent->children };
			pc.erase(std::remove(pc.begin(), pc.end(), this), pc.end());
			parent = nullptr;
		}

		for (Transform* child : children)
		{
			child->parent = nullptr;
			child->UpdateMatrices();
		}

		children.clear();
	}

	const Vector3D& Transform::GetLocalPosition() const noexcept
	{
		return position;
	}

	void Transform::SetLocalPosition(const Vector3D& newPosition)
	{
		position = newPosition;
		UpdateMatrices();
	}

	const Quaternion& Transform::GetLocalRotation() const noexcept
	{
		return rotation;
	}

	void Transform::SetLocalRotation(const Quaternion& newRotation)
	{
		rotation = newRotation;
		UpdateMatrices();
	}

	const Vector3D& Transform::GetLocalScale() const noexcept
	{
		return scale;
	}

	void Transform::SetLocalScale(const Vector3D& newScale)
	{
		scale = newScale;
		UpdateMatrices();
	}

	Matrix4x4 Transform::GetLocalMatrix() const noexcept
	{
		Matrix4x4 result;
		result.SetTRS(position, rotation, scale);
		return result;
	}

	Vector3D Transform::GetWorldPosition() const noexcept
	{
		return GetWorldMatrix().GetWorldPosition();
	}

	void Transform::SetWorldPosition(const Vector3D& newPosition)
	{
		if (parent != nullptr)
		{
			const Matrix4x4 parentWorldInverse{ parent->GetWorldMatrix().GetInverse() };
			SetLocalPosition(parentWorldInverse.MultiplyPoint(newPosition));
		}
		else
		{
			SetLocalPosition(newPosition);
		}
	}

	Quaternion Transform::GetWorldRotation() const noexcept
	{
		if (parent != nullptr)
		{
			return parent->GetWorldRotation() * GetLocalRotation();
		}
		else
		{
			return GetLocalRotation();
		}
	}

	void Transform::SetWorldRotation(const Quaternion& newRotation)
	{
		if (parent != nullptr)
		{
			const Quaternion parentWorldInverse{ Quaternion::Inverse(parent->GetWorldRotation()) };
			SetLocalRotation(parentWorldInverse * newRotation);
		}
		else
		{
			SetLocalRotation(newRotation);
		}
	}

	Vector3D Transform::GetWorldScale() const noexcept
	{
		if (parent != nullptr)
		{
			const Vector3D parentWorldScale{ parent->GetWorldScale() };
			return Vector3D(scale.x * parentWorldScale.x, scale.y * parentWorldScale.y, scale.z * parentWorldScale.z);
		}
		else
		{
			return scale;
		}
	}

	void Transform::SetWorldScale(const Vector3D& newScale)
	{
		if (parent != nullptr)
		{
			const Vector3D pScale{ parent->GetWorldScale() };
			SetLocalScale(Vector3D(newScale.x / pScale.x, newScale.y / pScale.y, newScale.z / pScale.z));
		}
		else
		{
			SetLocalScale(newScale);
		}
	}

	const Matrix4x4& Transform::GetWorldMatrix() const noexcept
	{
		return cachedWorldMatrix;
	}

	void Transform::SetWorldMatrix(const Matrix4x4& matrix)
	{
		if (parent != nullptr)
		{
			Matrix4x4 parentInverse{ parent->GetWorldMatrix().GetInverse() };
			Matrix4x4 localMatrix{ matrix * parentInverse };

			scale = localMatrix.GetScale();
			rotation = localMatrix.GetRotation();
			position = localMatrix.GetWorldPosition();
		}
		else
		{
			scale = matrix.GetScale();
			rotation = matrix.GetRotation();
			position = matrix.GetWorldPosition();
		}

		UpdateMatrices();
	}

	Transform* Transform::GetParent() noexcept
	{
		return parent;
	}

	const Transform* Transform::GetParent() const noexcept
	{
		return parent;
	}

	std::span<Transform* const> Transform::GetChildren() noexcept
	{
		return children;
	}

	std::span<Transform* const> Transform::GetChildren() const noexcept
	{
		return children;
	}

	void Transform::SetParent(Transform* const newParent)
	{
		if (parent == newParent)
		{
			return;
		}

		if (parent != nullptr)
		{
			std::vector<Transform*>& pc{ parent->children };
			pc.erase(std::remove(pc.begin(), pc.end(), this), pc.end());
		}

		parent = newParent;

		if (parent != nullptr)
		{
			parent->children.push_back(this);
		}

		UpdateMatrices();
	}

	void Transform::UpdateMatrices()
	{
		if (parent != nullptr)
		{
			cachedWorldMatrix = GetLocalMatrix() * parent->GetWorldMatrix();
		}
		else
		{
			cachedWorldMatrix = GetLocalMatrix();
		}

		for (Transform* child : children)
		{
			child->UpdateMatrices();
		}
	}
}
