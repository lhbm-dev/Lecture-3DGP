#pragma once

#include "../Core/Types.hpp"

#include "GPUBuffer.hpp"

namespace TUK
{
	/**
	 * @struct GPUMeshCreateInfo
	 * @brief 메시의 그래픽 장치 버퍼와 정점 간격, 인덱스 형식 및 토폴로지를 정의합니다.
	 */
	struct GPUMeshCreateInfo final
	{
		/**
		 * @brief 정점 버퍼.
		 */
		GPUBuffer vertexBuffer;

		/**
		 * @brief 정점 버퍼 뷰.
		 */
		D3D12_VERTEX_BUFFER_VIEW vertexBufferView{};

		/**
		 * @brief 인덱스 버퍼.
		 */
		GPUBuffer indexBuffer;

		/**
		 * @brief 인덱스 버퍼 뷰.
		 */
		D3D12_INDEX_BUFFER_VIEW indexBufferView{};

		/**
		 * @brief 프리미티브.
		 */
		D3D12_PRIMITIVE_TOPOLOGY primitive = D3D_PRIMITIVE_TOPOLOGY_UNDEFINED;
	};

	/**
	 * @class GPUMesh
	 * @brief 그리기에서 재사용하는 정점·인덱스 버퍼와 토폴로지를 보관합니다.
	 */
	class GPUMesh
	{
	public:
		/**
		 * @brief 지정한 생성 정보로 렌더링에 사용할 정점과 인덱스 버퍼을 구성합니다.
		 * @param createInfo 렌더링에 사용할 정점과 인덱스 버퍼을 정할 생성 정보
		 */
		explicit GPUMesh(GPUMeshCreateInfo&& createInfo) noexcept;

		GPUMesh(const GPUMesh&) = delete;
		GPUMesh& operator=(const GPUMesh&) = delete;

		GPUMesh(GPUMesh&&) noexcept = default;
		GPUMesh& operator=(GPUMesh&&) noexcept = default;

		/**
		 * @brief 정점 버퍼를 반환합니다.
		 * @return 정점 버퍼 참조
		 */
		[[nodiscard]] const GPUBuffer& GetGPUVertexBuffer() const noexcept;

		/**
		 * @brief 해당 메시의 정점 수를 반환합니다.
		 * @return 해당 메시의 정점 수
		 */
		[[nodiscard]] U32 GetVertexCount() const noexcept;

		/**
		 * @brief 다이렉트3디 정점 버퍼 뷰를 반환합니다.
		 * @return 다이렉트3디 정점 버퍼 뷰
		 */
		[[nodiscard]] D3D12_VERTEX_BUFFER_VIEW GetD3DVertexBufferView() const noexcept;

		/**
		 * @brief 인덱스 버퍼를 반환합니다.
		 * @return 인덱스 버퍼 참조
		 */
		[[nodiscard]] const GPUBuffer& GetGPUIndexBuffer() const noexcept;

		/**
		 * @brief 해당 메시의 인덱스 수를 반환합니다.
		 * @return 해당 메시의 인덱스 수
		 */
		[[nodiscard]] U32 GetIndexCount() const noexcept;

		/**
		 * @brief 다이렉트3디 인덱스 버퍼 뷰를 반환합니다.
		 * @return 다이렉트3디 인덱스 버퍼 뷰
		 */
		[[nodiscard]] D3D12_INDEX_BUFFER_VIEW GetD3DIndexBufferView() const noexcept;

		/**
		 * @brief 다이렉트3디 토폴로지를 반환합니다.
		 * @return 다이렉트3디 토폴로지
		 */
		[[nodiscard]] D3D12_PRIMITIVE_TOPOLOGY GetD3DTopology() const noexcept;

	private:
		/**
		 * @brief 정점 버퍼.
		 */
		GPUBuffer vertexBuffer;

		/**
		 * @brief 정점 버퍼 뷰.
		 */
		D3D12_VERTEX_BUFFER_VIEW vertexBufferView;

		/**
		 * @brief 인덱스 버퍼.
		 */
		GPUBuffer indexBuffer;

		/**
		 * @brief 인덱스 버퍼 뷰.
		 */
		D3D12_INDEX_BUFFER_VIEW indexBufferView;

		/**
		 * @brief 프리미티브.
		 */
		D3D12_PRIMITIVE_TOPOLOGY primitive;
	};

	inline GPUMesh::GPUMesh(GPUMeshCreateInfo&& createInfo) noexcept
		: vertexBuffer(std::move(createInfo.vertexBuffer))
		, vertexBufferView(createInfo.vertexBufferView)
		, indexBuffer(std::move(createInfo.indexBuffer))
		, indexBufferView(createInfo.indexBufferView)
		, primitive(createInfo.primitive)
	{
	}
}
