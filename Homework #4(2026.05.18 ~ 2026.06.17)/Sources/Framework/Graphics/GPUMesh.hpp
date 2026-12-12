#pragma once

#include <expected>
#include <string>
#include <utility>

#include <directx/d3d12.h>

#include "../Core/Common.hpp"

#include "GPUBuffer.hpp"

namespace TUK
{
	/**
	 * @class GPUMesh
	 * @brief 그리기에서 재사용하는 정점·인덱스 버퍼와 토폴로지를 보관합니다.
	 */
	class GPUMesh
	{
	public:
		~GPUMesh() noexcept = default;

		GPUMesh(const GPUMesh&) = delete;
		GPUMesh& operator=(const GPUMesh&) = delete;

		GPUMesh(GPUMesh&&) noexcept = default;
		GPUMesh& operator=(GPUMesh&&) noexcept = default;

		/**
		 * @brief 정점 버퍼를 반환합니다.
		 * @return 정점 버퍼 참조
		 */
		[[nodiscard]] const GPUBuffer& GetVertexBuffer() const noexcept;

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
		[[nodiscard]] const GPUBuffer& GetIndexBuffer() const noexcept;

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

		/**
		 * @brief `GPUMesh`를 생성합니다.
		 * @param vertexBuffer 정점 버퍼
		 * @param vertexStride 정점 간격
		 * @param indexBuffer 인덱스 버퍼
		 * @param indexFormat 인덱스 형식
		 * @param topology 토폴로지
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] static std::expected<GPUMesh, std::string> Create(
			GPUBuffer                vertexBuffer,
			U32                      vertexStride,
			GPUBuffer                indexBuffer,
			DXGI_FORMAT              indexFormat,
			D3D12_PRIMITIVE_TOPOLOGY topology);

	private:
		/**
		 * @brief `GPUMesh` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param vertexBuffer 정점 버퍼
		 * @param[in] vertexBufferView 정점 버퍼 뷰
		 * @param indexBuffer 인덱스 버퍼
		 * @param[in] indexBufferView 인덱스 버퍼 뷰
		 * @param topology 토폴로지
		 */
		explicit GPUMesh(
			GPUBuffer&&                     vertexBuffer,
			const D3D12_VERTEX_BUFFER_VIEW& vertexBufferView,
			GPUBuffer&&                     indexBuffer,
			const D3D12_INDEX_BUFFER_VIEW&  indexBufferView,
			D3D12_PRIMITIVE_TOPOLOGY        topology) noexcept;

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
		 * @brief 토폴로지.
		 */
		D3D12_PRIMITIVE_TOPOLOGY topology;
	};

	inline GPUMesh::GPUMesh(
		GPUBuffer&&                     vertexBuffer,
		const D3D12_VERTEX_BUFFER_VIEW& vertexBufferView,
		GPUBuffer&&                     indexBuffer,
		const D3D12_INDEX_BUFFER_VIEW&  indexBufferView,
		D3D12_PRIMITIVE_TOPOLOGY        topology) noexcept
		: vertexBuffer(std::move(vertexBuffer))
		, vertexBufferView(vertexBufferView)
		, indexBuffer(std::move(indexBuffer))
		, indexBufferView(indexBufferView)
		, topology(topology)
	{
	}
}
