/**
 * @file
 * @brief 지형 메시를 렌더 시스템에 제출해 그리는 렌더러 컴포넌트를 정의합니다.
 */

#include "Precompiled.hpp"
#include "TerrainRenderer.hpp"

#include "Camera.hpp"
#include "GameObject.hpp"
#include "Logger.hpp"
#include "Material.hpp"
#include "Mesh.hpp"
#include "RenderSystem.hpp"
#include "Scene.hpp"
#include "Terrain.hpp"
#include "Transform.hpp"

namespace TUK
{
	void TerrainRenderer::OnRender()
	{
		if (terrain == nullptr || material == nullptr)
		{
			return;
		}

		Mesh* const mesh{ terrain->GetMesh() };
		if (mesh == nullptr)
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

	Terrain* TerrainRenderer::GetTerrain() const noexcept
	{
		return terrain;
	}

	void TerrainRenderer::SetTerrain(Terrain* newTerrain) noexcept
	{
		terrain = newTerrain;
	}

	Material* TerrainRenderer::GetMaterial() const noexcept
	{
		assert(material != nullptr && "TerrainRenderer must have a material!");

		return material;
	}

	void TerrainRenderer::SetMaterial(Material* newMaterial) noexcept
	{
		if (newMaterial == nullptr)
		{
			Logger::Critical(L"TerrainRenderer material is null.");
		}

		material = newMaterial;
	}
}
