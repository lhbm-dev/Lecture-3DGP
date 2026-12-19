/**
 * @file
 * @brief 카메라의 뷰·투영 행렬 계산과 화면 영역 설정을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Camera.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "../Actors/Actor.hpp"
#include "../Actors/Transform.hpp"
#include "../Actors/WorldBase.hpp"

#include "GPUCommandBuffer.hpp"
#include "GPUDevice.hpp"
#include "GPUTarget.hpp"

namespace TUK
{
	void Camera::OnEnable([[maybe_unused]] SystemContext& context)
	{
		GetWorld()->AddCamera(this);
	}

	void Camera::OnDisable([[maybe_unused]] SystemContext& context)
	{
		GetWorld()->RemoveCamera(this);
	}

	Matrix4x4<F32> Camera::GetViewMatrix() const noexcept
	{
		const Transform*      transform = GetTransform();
		const Vector3D<F32>   position = transform->GetWorldPosition();
		const Quaternion<F32> rotation = transform->GetWorldRotation();

		const Matrix4x4<F32> translationMatrix = Matrix4x4<F32>::Translate(-position);
		const Matrix4x4<F32> rotationMatrix = Matrix4x4<F32>::Rotate(Quaternion<F32>::Inverse(rotation));

		return translationMatrix * rotationMatrix;
	}

	bool Camera::IsDirectionalShadowsEnabled() const noexcept
	{
		return directionalShadowsEnabled;
	}

	void Camera::SetDirectionalShadowsEnabled(bool value) noexcept
	{
		directionalShadowsEnabled = value;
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

	BoundingFrustum Camera::GetFrustum() const noexcept
	{
		return CreateFrustum(GetViewMatrix(), GetProjectionMatrix());
	}

	BoundingFrustum Camera::CreateFrustum(const Matrix4x4<F32>& view, const Matrix4x4<F32>& projection) noexcept
	{
		return BoundingFrustum(view * projection);
	}
}
