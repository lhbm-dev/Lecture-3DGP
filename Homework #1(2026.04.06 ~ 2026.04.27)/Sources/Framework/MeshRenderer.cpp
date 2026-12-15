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
	{
		/**
		 * @brief 카메라 절두체에 의해 대상 오브젝트가 컬링되는지 확인합니다.
		 * @param[in] cameraOwner 카메라를 소유한 오브젝트
		 * @param[in] owner 렌더링 대상 오브젝트
		 * @return 절두체 바깥에 있어 그리기를 건너뛰어야 하면 참
		 */
		[[nodiscard]] bool IsCulledByCameraFrustum(const Object* cameraOwner, const Object* owner) noexcept
		{
			if (!cameraOwner || !owner)
			{
				return false;
			}

			const CollisionFrustum* frustum = cameraOwner->GetComponent<CollisionFrustum>();
			if (!frustum)
			{
				return false;
			}

			const Collider* objectCollider = owner->GetComponent<CollisionSphere>();
			if (!objectCollider)
			{
				objectCollider = owner->GetComponent<CollisionBox>();
			}

			return objectCollider && !frustum->Intersects(*objectCollider);
		}
	}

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
		if (IsCulledByCameraFrustum(cameraOwner, owner))
		{
			return;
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
