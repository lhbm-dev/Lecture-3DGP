/**
 * @file
 * @brief `Camera`의 활성 등록과 뷰·투영 행렬 계산 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Camera.hpp"

#include "../Entities/Entity.hpp"
#include "../Entities/Transform.hpp"
#include "../Entities/World.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

namespace TUK
{
	void Camera::OnEnable()
	{
		GetOwner().GetWorld().AddCamera(*this);
	}

	void Camera::OnDisable()
	{
		GetOwner().GetWorld().RemoveCamera(*this);
	}

	Matrix4x4<F32> Camera::GetViewMatrix() const noexcept
	{
		const Transform* transform = GetOwner().GetComponent<Transform>();
		if (!transform)
		{
			return Matrix4x4<F32>::GetIdentity();
		}

		const Vector3D<F32>   position = transform->GetWorldPosition();
		const Quaternion<F32> rotation = transform->GetWorldRotation();

		const Matrix4x4<F32> translationMatrix = Matrix4x4<F32>::Translate(-position);
		const Matrix4x4<F32> rotationMatrix = Matrix4x4<F32>::Rotate(Quaternion<F32>::Inverse(rotation));

		// 행 벡터 규칙: 카메라 위치를 제거한 뒤 카메라 회전의 역회전을 적용합니다.
		return translationMatrix * rotationMatrix;
	}

	Matrix4x4<F32> Camera::GetProjectionMatrix() const noexcept
	{
		assert(viewport.Width > 0.0f && viewport.Height > 0.0f);

		const F32 aspectRatio = viewport.Width / viewport.Height;

		switch (projectionType)
		{
			case CameraProjectionType::ORTHOGRAPHIC:
			{
				const F32 halfHeight = orthoSize * 0.5f;
				const F32 halfWidth = halfHeight * aspectRatio;

				return Matrix4x4<F32>::Ortho(-halfWidth, halfWidth, -halfHeight, halfHeight, nearPlane, farPlane);
			}
			case CameraProjectionType::PERSPECTIVE:
			{
				return Matrix4x4<F32>::Perspective(fieldOfView, aspectRatio, nearPlane, farPlane);
			}
			default:
			{
				return Matrix4x4<F32>::GetIdentity();
			}
		}
	}
}
