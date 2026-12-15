/**
 * @file
 * @brief 카메라의 뷰·투영 행렬 계산과 화면 좌표 광선 생성 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Camera.hpp"

#include "CubeCollider.hpp"
#include "GameObject.hpp"
#include "Matrix4x4.hpp"
#include "RenderSystem.hpp"
#include "Scene.hpp"
#include "SphereCollider.hpp"
#include "Transform.hpp"
#include "Vector2D.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	float Camera::GetNearClipPlane() const
	{
		return nearPlane;
	}

	void Camera::SetNearClipPlane(float nearClipPlane)
	{
		nearPlane = nearClipPlane;
	}

	float Camera::GetFarClipPlane() const
	{
		return farPlane;
	}

	void Camera::SetFarClipPlane(float farClipPlane)
	{
		farPlane = farClipPlane;
	}

	const Vector4D& Camera::GetViewport() const
	{
		return viewportRect;
	}

	void Camera::SetViewport(const Vector4D& newViewport)
	{
		viewportRect = newViewport;
	}

	Camera::ProjectionType Camera::GetProjectionType() const
	{
		return projectionType;
	}

	void Camera::SetProjectionType(ProjectionType newProjectionType)
	{
		projectionType = newProjectionType;
	}

	float Camera::GetFOV() const
	{
		return fov;
	}

	void Camera::SetFOV(float newFov)
	{
		fov = newFov;
	}

	float Camera::GetOrthographicSize() const
	{
		return orthographicSize;
	}

	void Camera::SetOrthographicSize(float newOrthographicSize)
	{
		orthographicSize = newOrthographicSize;
	}

	Camera::ClearType Camera::GetClearMode() const
	{
		return clearType;
	}

	void Camera::SetClearMode(ClearType clearMode)
	{
		clearType = clearMode;
	}

	const ColorRGBA& Camera::GetClearColor() const
	{
		return clearColor;
	}

	void Camera::SetClearColor(const ColorRGBA& newClearColor)
	{
		clearColor = newClearColor;
	}

	Matrix4x4 Camera::GetViewMatrix() const
	{
		const Transform* transform{ GetOwner()->GetComponent<Transform>() };

		if (transform == nullptr)
		{
			return Matrix4x4::GetIdentity();
		}

		return transform->GetWorldMatrix().GetInverse();
	}

	Matrix4x4 Camera::GetProjectionMatrix() const
	{
		const Vector4D viewport{ GetViewportPixelRect() };

		float aspectRatio{ 1.0f };
		if (viewport.w > 0.0f)
		{
			aspectRatio = viewport.z / viewport.w;
		}

		switch (projectionType)
		{
			case ProjectionType::PERSPECTIVE:
			{
				return Matrix4x4::Perspective(fov, aspectRatio, nearPlane, farPlane);
			}
			case ProjectionType::ORTHOGRAPHIC:
			{
				const float halfHeight{ orthographicSize };
				const float halfWidth{ halfHeight * aspectRatio };

				return Matrix4x4::Ortho(
					-halfWidth,
					halfWidth,
					-halfHeight,
					halfHeight,
					GetNearClipPlane(),
					GetFarClipPlane());
			}
		}

		std::unreachable();
	}

	Matrix4x4 Camera::GetViewProjectionMatrix() const
	{
		return GetViewMatrix() * GetProjectionMatrix();
	}

	Vector4D Camera::GetViewportPixelRect() const
	{
		const RenderSystem&   rs{ RenderSystem::GetInstance() };
		const D3D12_VIEWPORT& rsViewport{ rs.GetViewport() };

		const float screenWidth{ rsViewport.Width };
		const float screenHeight{ rsViewport.Height };

		return Vector4D(
			viewportRect.x * screenWidth,
			viewportRect.y * screenHeight,
			viewportRect.z * screenWidth,
			viewportRect.w * screenHeight);
	}

	const DirectX::BoundingFrustum& Camera::GetFrustum() const
	{
		return frustum;
	}

	void Camera::OnEnable()
	{
		GetOwner()->GetScene()->AddCamera(this);
	}

	void Camera::OnDisable()
	{
		GetOwner()->GetScene()->RemoveCamera(this);
	}

	void Camera::UpdateFrustum()
	{
		const Transform* transform{ GetOwner() != nullptr ? GetOwner()->GetComponent<Transform>() : nullptr };
		if (transform == nullptr)
		{
			return;
		}

		DirectX::BoundingFrustum::CreateFromMatrix(frustum, Matrix4x4::Load(GetProjectionMatrix()));
		frustum.Transform(frustum, Matrix4x4::Load(transform->GetWorldMatrix()));
	}

	bool Camera::IsInFrustum(const SphereCollider* collider) const
	{
		if (collider == nullptr)
		{
			return true;
		}

		return collider->IsIntersects(frustum);
	}

	bool Camera::IsInFrustum(const CubeCollider* collider) const
	{
		if (collider == nullptr)
		{
			return true;
		}

		return collider->IsIntersects(frustum);
	}

	bool Camera::IsInFrustum(const DirectX::BoundingBox& bounds, const Matrix4x4& worldMatrix) const
	{
		DirectX::BoundingOrientedBox orientedBounds{};
		DirectX::BoundingOrientedBox::CreateFromBoundingBox(orientedBounds, bounds);
		orientedBounds.Transform(orientedBounds, Matrix4x4::Load(worldMatrix));
		return frustum.Intersects(orientedBounds);
	}

	void Camera::ScreenPointToRay(const Vector2D& screenPoint, Vector3D& rayOrigin, Vector3D& rayDir) const
	{
		const Vector4D viewport{ GetViewportPixelRect() };

		const float x{ (((screenPoint.x - viewport.x) / viewport.z) * 2.0f) - 1.0f };
		const float y{ -((((screenPoint.y - viewport.y) / viewport.w) * 2.0f) - 1.0f) };

		const Matrix4x4 invVP{ GetViewProjectionMatrix().GetInverse() };

		DirectX::XMVECTOR rayNear{ DirectX::XMVectorSet(x, y, 0.0f, 1.0f) };
		DirectX::XMVECTOR rayFar{ DirectX::XMVectorSet(x, y, 1.0f, 1.0f) };

		DirectX::XMVECTOR worldNear{ DirectX::XMVector3TransformCoord(rayNear, Matrix4x4::Load(invVP)) };
		DirectX::XMVECTOR worldFar{ DirectX::XMVector3TransformCoord(rayFar, Matrix4x4::Load(invVP)) };

		DirectX::XMVECTOR dir{ DirectX::XMVector3Normalize(DirectX::XMVectorSubtract(worldFar, worldNear)) };

		rayOrigin = Vector3D(worldNear);
		rayDir = Vector3D(dir);
	}
}
