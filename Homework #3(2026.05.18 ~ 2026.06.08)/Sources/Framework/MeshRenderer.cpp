/**
 * @file
 * @brief 메시와 머티리얼을 렌더 시스템에 제출해 그리는 렌더러 컴포넌트를 정의합니다.
 */

#include "Precompiled.hpp"
#include "MeshRenderer.hpp"

#include "Camera.hpp"
#include "GameObject.hpp"
#include "Logger.hpp"
#include "Material.hpp"
#include "Mesh.hpp"
#include "RenderSystem.hpp"
#include "Scene.hpp"
#include "Transform.hpp"

namespace TUK
{
	void MeshRenderer::OnRender()
	{
		if (mesh == nullptr || material == nullptr)
		{
			return;
		}

		const Transform* const transform{ GetOwner()->GetComponent<Transform>() };
		if (transform == nullptr)
		{
			return;
		}

		const Matrix4x4& worldMatrix{ transform->GetWorldMatrix() };
		Scene* const     scene{ GetOwner()->GetScene() };
		if (scene != nullptr)
		{
			const std::span<Camera* const> cameras{ scene->GetCameras() };
			Camera* const                  camera{ cameras.empty() ? nullptr : cameras.front() };
			if (camera != nullptr)
			{
				DirectX::BoundingBox bounds{};
				bounds.Center = mesh->GetBoundsCenter();
				bounds.Extents = mesh->GetBoundsExtents();

				if (!camera->IsInFrustum(bounds, worldMatrix))
				{
					return;
				}
			}

			RenderSystem::GetInstance().SubmitRenderRequest(mesh, material, worldMatrix);
		}
	}

	Mesh* MeshRenderer::GetMesh() const noexcept
	{
		return mesh;
	}

	void MeshRenderer::SetMesh(Mesh* newMesh) noexcept
	{
		mesh = newMesh;
	}

	Material* MeshRenderer::GetMaterial() const noexcept
	{
		assert(material != nullptr && "MeshRenderer must have a material!");

		return material;
	}

	void MeshRenderer::SetMaterial(Material* newMaterial) noexcept
	{
		if (newMaterial == nullptr)
		{
			Logger::Critical(L"Material is null.");
		}

		material = newMaterial;
	}
}
