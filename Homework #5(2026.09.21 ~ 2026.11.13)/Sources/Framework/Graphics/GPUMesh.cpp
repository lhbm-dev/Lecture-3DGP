/**
 * @file
 * @brief 그래픽 장치 메시의 정점 수와 인덱스 수 조회 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "GPUMesh.hpp"

namespace TUK
{
	const GPUBuffer& GPUMesh::GetVertexBuffer() const noexcept
	{
		return vertexBuffer;
	}

	U32 GPUMesh::GetVertexCount() const noexcept
	{
		return static_cast<U32>(vertexBufferView.SizeInBytes / vertexBufferView.StrideInBytes);
	}

	D3D12_VERTEX_BUFFER_VIEW GPUMesh::GetD3DVertexBufferView() const noexcept
	{
		return vertexBufferView;
	}

	const GPUBuffer& GPUMesh::GetIndexBuffer() const noexcept
	{
		return indexBuffer;
	}

	U32 GPUMesh::GetIndexCount() const noexcept
	{
		const U32 indexSize = indexBufferView.Format == DXGI_FORMAT_R16_UINT ? 2 : 4;
		return static_cast<U32>(indexBufferView.SizeInBytes / indexSize);
	}

	D3D12_INDEX_BUFFER_VIEW GPUMesh::GetD3DIndexBufferView() const noexcept
	{
		return indexBufferView;
	}

	D3D12_PRIMITIVE_TOPOLOGY GPUMesh::GetD3DTopology() const noexcept
	{
		return primitive;
	}
}
