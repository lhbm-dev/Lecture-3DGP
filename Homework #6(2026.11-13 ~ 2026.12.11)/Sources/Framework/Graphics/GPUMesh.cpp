/**
 * @file
 * @brief GPU 메시 래퍼의 생성과 정점 및 인덱스 버퍼 조회를 정의합니다.
 */

#include "Precompiled.hpp"
#include "GPUMesh.hpp"

namespace TUK
{
	const GPUBuffer& GPUMesh::GetGPUVertexBuffer() const noexcept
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

	const GPUBuffer& GPUMesh::GetGPUIndexBuffer() const noexcept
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
