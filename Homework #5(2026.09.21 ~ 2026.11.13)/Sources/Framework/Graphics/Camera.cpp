/**
 * @file
 * @brief 카메라의 활성 등록과 뷰·투영 행렬 계산 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Camera.hpp"

#include "../Core/Common.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "../Objects/GameObject.hpp"
#include "../Objects/Scene.hpp"
#include "../Objects/Transform.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUDevice.hpp"
#include "GPUTarget.hpp"

namespace TUK
{
	void Camera::OnEnable()
	{
		GetOwner()->GetScene()->AddCamera(this);
	}

	void Camera::OnDisable()
	{
		GetOwner()->GetScene()->RemoveCamera(this);
	}

	Matrix4x4<F32> Camera::GetViewMatrix() const noexcept
	{
		const Transform* transform = GetOwner()->GetComponent<Transform>();
		if (!transform)
		{
			return Matrix4x4<F32>::GetIdentity();
		}

		const Vector3D<F32>   position = transform->GetWorldPosition();
		const Quaternion<F32> rotation = transform->GetWorldRotation();

		const Matrix4x4<F32> translationMatrix = Matrix4x4<F32>::Translate(-position);
		const Matrix4x4<F32> rotationMatrix = Matrix4x4<F32>::Rotate(Quaternion<F32>::Inverse(rotation));

		return translationMatrix * rotationMatrix;
	}

	Matrix4x4<F32> Camera::GetProjectionMatrix() const noexcept
	{
		ASSERT_FMT(viewport.Width > 0.0f, "viewport.Width가 0보다 커야 합니다.");
		ASSERT_FMT(viewport.Height > 0.0f, "viewport.Height가 0보다 커야 합니다.");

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
