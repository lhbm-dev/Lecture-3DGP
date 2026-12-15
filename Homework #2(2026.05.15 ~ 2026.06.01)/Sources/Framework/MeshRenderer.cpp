/**
 * @file
 * @brief 메시와 머티리얼을 렌더 시스템에 전달해 그리는 렌더러 컴포넌트를 정의합니다.
 */

#include "Precompiled.hpp"
#include "MeshRenderer.hpp"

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

		RenderSystem&       rs{ RenderSystem::GetInstance() };
		ID3D12Device* const device{ rs.GetDevice() };
		if (device == nullptr)
		{
			return;
		}

		if (!mesh->HasGpuBuffers())
		{
			if (!mesh->CreateBuffers(device))
			{
				return;
			}
		}

		const Transform* const transform{ GetOwner()->GetComponent<Transform>() };
		if (transform == nullptr)
		{
			return;
		}

		const Matrix4x4& worldMatrix{ transform->GetWorldMatrix() };

		RenderSystem::ObjectConstants objectData{};
		objectData.worldMatrix = worldMatrix;
		rs.SetObjectConstants(objectData);

		RenderSystem::MaterialConstants materialData{};
		materialData.color = material->GetColor();
		rs.SetMaterialConstants(materialData);

		if (rs.GetCommandList() == nullptr)
		{
			return;
		}

		rs.GetCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		rs.SetVertexBuffer(mesh->GetVertexBufferView());

		if (mesh->GetIndexCount() > 0)
		{
			rs.SetIndexBuffer(mesh->GetIndexBufferView());
			rs.DrawIndexedInstanced(mesh->GetIndexCount(), 1, 0, 0, 0);
		}
		else
		{
			rs.DrawInstanced(static_cast<UINT>(mesh->GetVertices().size()), 1, 0, 0);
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
		return material;
	}

	void MeshRenderer::SetMaterial(Material* newMaterial) noexcept
	{
		material = newMaterial;
	}
}
