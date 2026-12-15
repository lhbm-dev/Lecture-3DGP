/**
 * @file
 * @brief 엔티티의 로컬 및 월드 변환 갱신과 좌표 공간 변환을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Transform.hpp"

#include <cmath>

#include "../Core/Assert.hpp"

namespace TUK
{
	void Transform::OnDestroy([[maybe_unused]] SystemContext& context)
	{
		if (parent)
		{
			std::erase(parent->children, this);
			parent = nullptr;
		}

		for (Transform* child : children)
		{
			child->parent = nullptr;
			child->UpdateMatrices();
		}

		children.clear();
		UpdateMatrices();
	}

	const Vector3D<F32>& Transform::GetLocalPosition() const noexcept
	{
		return localPosition;
	}

	void Transform::SetLocalPosition(const Vector3D<F32>& position) noexcept
	{
		if (!position.IsFinite())
		{
			std::abort();
		}

		localPosition = position;
		UpdateMatrices();
	}

	const Quaternion<F32>& Transform::GetLocalRotation() const noexcept
	{
		return localRotation;
	}

	void Transform::SetLocalRotation(const Quaternion<F32>& rotation) noexcept
	{
		const F32 lengthSquared = rotation.GetSqrMagnitude();
		if (!rotation.IsFinite() || !std::isfinite(lengthSquared) || lengthSquared <= 0.0f)
		{
			std::abort();
		}

		localRotation = rotation.GetNormalized();
		UpdateMatrices();
	}

	const Vector3D<F32>& Transform::GetLocalScale() const noexcept
	{
		return localScale;
	}

	void Transform::SetLocalScale(const Vector3D<F32>& scale) noexcept
	{
		if (!scale.IsFinite())
		{
			std::abort();
		}

		localScale = scale;
		UpdateMatrices();
	}

	Matrix4x4<F32> Transform::GetLocalMatrix() const noexcept
	{
		return Matrix4x4<F32>::TRS(localPosition, localRotation, localScale);
	}

	void Transform::SetLocalMatrix(const Matrix4x4<F32>& matrix) noexcept
	{
		constexpr F32 TOLERANCE = 0.0001f;
		for (USize index = 0; index < 16; ++index)
		{
			if (!std::isfinite(matrix[index]))
			{
				std::abort();
			}
		}

		if (std::abs(matrix[3]) > TOLERANCE || std::abs(matrix[7]) > TOLERANCE || std::abs(matrix[11]) > TOLERANCE ||
			std::abs(matrix[15] - 1.0f) > TOLERANCE)
		{
			std::abort();
		}

		Vector3D<F32>   position{};
		Quaternion<F32> rotation{};
		Vector3D<F32>   scale{};
		if (!matrix.TryDecompose(position, rotation, scale))
		{
			std::abort();
		}

		const Matrix4x4<F32> recomposed = Matrix4x4<F32>::TRS(position, rotation, scale);
		for (USize index = 0; index < 16; ++index)
		{
			if (!std::isfinite(recomposed[index]) ||
				std::abs(recomposed[index] - matrix[index]) > TOLERANCE * std::max(1.0f, std::abs(matrix[index])))
			{
				std::abort();
			}
		}

		localPosition = position;
		localRotation = rotation;
		localScale = scale;
		UpdateMatrices();
	}

	Vector3D<F32> Transform::GetWorldPosition() const noexcept
	{
		return cachedWorldMatrix.GetWorldPosition();
	}

	void Transform::SetWorldPosition(const Vector3D<F32>& position) noexcept
	{
		if (parent)
		{
			Matrix4x4<F32> inverse{};
			if (!parent->GetWorldMatrix().TryGetInverse(inverse))
			{
				std::abort();
			}

			SetLocalPosition(inverse.MultiplyPoint3x4(position));
		}
		else
		{
			SetLocalPosition(position);
		}
	}

	Quaternion<F32> Transform::GetWorldRotation() const noexcept
	{
		return parent ? (localRotation * parent->GetWorldRotation()).GetNormalized() : localRotation;
	}

	void Transform::SetWorldRotation(const Quaternion<F32>& rotation) noexcept
	{
		if (parent)
		{
			SetLocalRotation(rotation * Quaternion<F32>::Inverse(parent->GetWorldRotation()));
		}
		else
		{
			SetLocalRotation(rotation);
		}
	}

	Vector3D<F32> Transform::GetWorldScale() const noexcept
	{
		if (!parent)
		{
			return localScale;
		}

		const Vector3D<F32> parentScale = parent->GetWorldScale();
		return Vector3D<F32>(
			localScale.GetX() * parentScale.GetX(),
			localScale.GetY() * parentScale.GetY(),
			localScale.GetZ() * parentScale.GetZ());
	}

	void Transform::SetWorldScale(const Vector3D<F32>& scale) noexcept
	{
		if (parent)
		{
			const Vector3D<F32> parentScale = parent->GetWorldScale();
			if (!parentScale.IsFinite() || parentScale.GetX() == 0.0f || parentScale.GetY() == 0.0f ||
				parentScale.GetZ() == 0.0f)
			{
				std::abort();
			}

			SetLocalScale(
				Vector3D<F32>(
					scale.GetX() / parentScale.GetX(),
					scale.GetY() / parentScale.GetY(),
					scale.GetZ() / parentScale.GetZ()));
		}
		else
		{
			SetLocalScale(scale);
		}
	}

	const Matrix4x4<F32>& Transform::GetWorldMatrix() const noexcept
	{
		return cachedWorldMatrix;
	}

	void Transform::SetWorldMatrix(const Matrix4x4<F32>& matrix) noexcept
	{
		if (parent)
		{
			Matrix4x4<F32> inverse{};
			if (!parent->GetWorldMatrix().TryGetInverse(inverse))
			{
				std::abort();
			}

			SetLocalMatrix(matrix * inverse);
		}
		else
		{
			SetLocalMatrix(matrix);
		}
	}

	Vector3D<F32> Transform::GetForward() const noexcept
	{
		return GetWorldRotation() * Vector3D<F32>::GetForward();
	}

	Vector3D<F32> Transform::GetRight() const noexcept
	{
		return GetWorldRotation() * Vector3D<F32>::GetRight();
	}

	Vector3D<F32> Transform::GetUp() const noexcept
	{
		return GetWorldRotation() * Vector3D<F32>::GetUp();
	}

	Vector3D<F32> Transform::TransformPoint(const Vector3D<F32>& localPoint) const noexcept
	{
		return cachedWorldMatrix.MultiplyPoint3x4(localPoint);
	}

	Vector3D<F32> Transform::InverseTransformPoint(const Vector3D<F32>& worldPoint) const noexcept
	{
		Matrix4x4<F32> inverse{};
		if (!cachedWorldMatrix.TryGetInverse(inverse))
		{
			return Vector3D<F32>::GetZero();
		}

		return inverse.MultiplyPoint3x4(worldPoint);
	}

	Vector3D<F32> Transform::TransformDirection(const Vector3D<F32>& localDirection) const noexcept
	{
		return GetWorldRotation() * localDirection;
	}

	Vector3D<F32> Transform::InverseTransformDirection(const Vector3D<F32>& worldDirection) const noexcept
	{
		return Quaternion<F32>::Inverse(GetWorldRotation()) * worldDirection;
	}

	void Transform::Translate(const Vector3D<F32>& translation, ETransformSpace relativeTo) noexcept
	{
		if (relativeTo == ETransformSpace::WORLD)
		{
			SetWorldPosition(GetWorldPosition() + translation);
		}
		else
		{
			SetWorldPosition(GetWorldPosition() + TransformDirection(translation));
		}
	}

	void Transform::Rotate(const Quaternion<F32>& rotation, ETransformSpace relativeTo) noexcept
	{
		if (relativeTo == ETransformSpace::WORLD)
		{
			SetWorldRotation(GetWorldRotation() * rotation);
		}
		else
		{
			SetLocalRotation(rotation * localRotation);
		}
	}

	void Transform::Rotate(const Vector3D<F32>& eulerAngles, ETransformSpace relativeTo) noexcept
	{
		Rotate(Quaternion<F32>::Euler(eulerAngles), relativeTo);
	}

	void Transform::LookAt(const Vector3D<F32>& worldTarget, const Vector3D<F32>& worldUp) noexcept
	{
		const Vector3D<F32> direction = worldTarget - GetWorldPosition();
		if (direction.IsZero())
		{
			return;
		}

		SetWorldRotation(Quaternion<F32>::LookRotation(direction, worldUp));
	}

	Transform* Transform::Find(std::string_view path) noexcept
	{
		if (path.empty() || path.starts_with('/') || path.ends_with('/'))
		{
			return nullptr;
		}

		Transform* current = this;
		while (!path.empty())
		{
			const USize            separator = path.find('/');
			const std::string_view segment = path.substr(0, separator);
			if (segment.empty())
			{
				return nullptr;
			}

			Transform* match = nullptr;
			for (Transform* child : current->children)
			{
				const Entity* childOwner = child->GetOwner();
				if (!child->IsDestroyed() && !childOwner->IsDestroyed() && childOwner->GetName() == segment)
				{
					match = child;
					break;
				}
			}

			if (!match)
			{
				return nullptr;
			}

			current = match;
			if (separator == std::string_view::npos)
			{
				break;
			}

			path.remove_prefix(separator + 1);
		}

		return current;
	}

	const Transform* Transform::Find(std::string_view path) const noexcept
	{
		if (path.empty() || path.starts_with('/') || path.ends_with('/'))
		{
			return nullptr;
		}

		const Transform* current = this;
		while (!path.empty())
		{
			const USize            separator = path.find('/');
			const std::string_view segment = path.substr(0, separator);
			if (segment.empty())
			{
				return nullptr;
			}

			const Transform* match = nullptr;
			for (const Transform* child : current->children)
			{
				const Entity* childOwner = child->GetOwner();
				if (!child->IsDestroyed() && !childOwner->IsDestroyed() && childOwner->GetName() == segment)
				{
					match = child;
					break;
				}
			}

			if (!match)
			{
				return nullptr;
			}

			current = match;
			if (separator == std::string_view::npos)
			{
				break;
			}

			path.remove_prefix(separator + 1);
		}

		return current;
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

	std::span<const Transform* const> Transform::GetChildren() const noexcept
	{
		return children;
	}

	void Transform::SetParent(Transform* nextParent) noexcept
	{
		if (parent == nextParent)
		{
			return;
		}

		ASSERT_FMT(
			!nextParent || (nextParent->GetWorld() == GetWorld() && !nextParent->GetOwner()->IsDestroyed()),
			"부모 Transform은 같은 월드에 속한 살아 있는 엔티티여야 합니다.");

		for (const Transform* ancestor = nextParent; ancestor; ancestor = ancestor->parent)
		{
			if (ancestor == this)
			{
				std::abort();
			}
		}

		if (nextParent)
		{
			nextParent->children.push_back(this);
		}

		if (parent)
		{
			std::erase(parent->children, this);
		}

		parent = nextParent;
		UpdateMatrices();
	}

	void Transform::UpdateMatrices() noexcept
	{
		cachedWorldMatrix = parent ? GetLocalMatrix() * parent->GetWorldMatrix() : GetLocalMatrix();
		for (Transform* child : children)
		{
			child->UpdateMatrices();
		}
	}
}
