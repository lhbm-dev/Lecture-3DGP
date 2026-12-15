/**
 * @file
 * @brief 카메라의 뷰포트·클립 평면 설정과 뷰·투영 행렬 계산을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Camera.hpp"

#include "Object.hpp"
#include "Renderer.hpp"
#include "Scene.hpp"
#include "Transform.hpp"

namespace TUK
{
	Camera::Viewport Camera::GetViewport() const
	{
		return viewport;
	}

	void Camera::SetViewport(const Viewport& newViewport)
	{
		SetViewport(newViewport.x, newViewport.y, newViewport.width, newViewport.height);
	}

	void Camera::SetViewport(float newX, float newY, float newWidth, float newHeight)
	{
		viewport.x = newX;
		viewport.y = newY;
		viewport.width = std::max(newWidth, Mathf::EPSILON);
		viewport.height = std::max(newHeight, Mathf::EPSILON);
	}

	float Camera::GetNearClipPlane() const
	{
		return nearClipPlane;
	}

	void Camera::SetNearClipPlane(float newNearClipPlane)
	{
		nearClipPlane = std::max(newNearClipPlane, Mathf::EPSILON);
		if (farClipPlane <= nearClipPlane)
		{
			farClipPlane = nearClipPlane + 1.0f;
		}
	}

	float Camera::GetFarClipPlane() const
	{
		return farClipPlane;
	}

	void Camera::SetFarClipPlane(float newFarClipPlane)
	{
		farClipPlane = std::max(newFarClipPlane, nearClipPlane + Mathf::EPSILON);
	}

	Matrix4x4 Camera::GetViewMatrix() const
	{
		const Transform* transform = GetTransform();
		if (!transform)
		{
			return Matrix4x4::GetIdentity();
		}

		const Matrix4x4 worldMatrix = transform->GetWorldMatrix();
		Matrix4x4       viewMatrix;
		if (worldMatrix.TryGetInverse(viewMatrix))
		{
			return viewMatrix;
		}

		return Matrix4x4::GetIdentity();
	}

	Matrix4x4 Camera::GetViewProjectionMatrix(float aspectRatio) const
	{
		return GetViewMatrix() * GetProjectionMatrix(aspectRatio);
	}

	void Camera::OnAttach()
	{
		GetOwner()->GetCurrentScene()->AddCamera(this);
	}

	void Camera::OnDetach()
	{
		GetOwner()->GetCurrentScene()->RemoveCamera(this);
	}
}
