/**
 * @file
 * @brief 메시와 색상을 렌더러 대기열에 등록해 그리는 컴포넌트를 정의합니다.
 */

#include "Precompiled.hpp"
#include "MeshRenderer.hpp"

#include "Camera.hpp"
#include "Collider.hpp"
#include "CollisionBox.hpp"
#include "CollisionFrustum.hpp"
#include "CollisionSphere.hpp"
#include "Mesh.hpp"
#include "Object.hpp"
#include "Renderer.hpp"
#include "Transform.hpp"

namespace TUK
{
	namespace
	{}

	Mesh* MeshRenderer::GetMesh() const
	{
		return mesh;
	}

	void MeshRenderer::SetMesh(Mesh* newMesh)
	{
		mesh = newMesh;
	}

	ColorRGBA MeshRenderer::GetColor() const
	{
		return color;
	}

	void MeshRenderer::SetColor(const ColorRGBA& newColor)
	{
		color = newColor;
	}

	void MeshRenderer::OnRender()
	{
		if (!mesh)
		{
			return;
		}

		const Camera*    camera = Renderer::GetCamera();
		const Transform* transform = GetTransform();
		if (!camera || !transform)
		{
			return;
		}

		const Object* cameraOwner = camera->GetOwner();
		const Object* owner = GetOwner();
		if (cameraOwner && owner)
		{
			const CollisionFrustum* frustum = cameraOwner->GetComponent<CollisionFrustum>();
			if (frustum)
			{
				const Collider* objectCollider = owner->GetComponent<CollisionSphere>();
				if (!objectCollider)
				{
					objectCollider = owner->GetComponent<CollisionBox>();
				}

				if (objectCollider && !frustum->Intersects(*objectCollider))
				{
					return;
				}
			}
		}

		const auto& vertices = mesh->GetVertices();
		if (vertices.empty())
		{
			return;
		}

		const int screenWidth = std::max(Renderer::GetWidth(), 1);
		const int screenHeight = std::max(Renderer::GetHeight(), 1);
		if (screenWidth <= 0 || screenHeight <= 0)
		{
			return;
		}

		Renderer::QueueMesh(mesh, color);
	}
}
