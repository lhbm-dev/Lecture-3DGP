/**
 * @file
 * @brief 정점·인덱스 버퍼와 프리미티브 토폴로지를 묶는 `GPUMesh` 클래스를 선언합니다.
 */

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
		 * @brief Direct3D 12 정점 버퍼 뷰를 반환합니다.
		 * @return Direct3D 12 정점 버퍼 뷰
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
		 * @brief Direct3D 12 인덱스 버퍼 뷰를 반환합니다.
		 * @return Direct3D 12 인덱스 버퍼 뷰
		 */
		[[nodiscard]] D3D12_INDEX_BUFFER_VIEW GetD3DIndexBufferView() const noexcept;

		/**
		 * @brief Direct3D 12 프리미티브 토폴로지를 반환합니다.
		 * @return Direct3D 12 프리미티브 토폴로지
		 */
		[[nodiscard]] D3D12_PRIMITIVE_TOPOLOGY GetD3DTopology() const noexcept;

		/**
		 * @brief 정점 버퍼, 인덱스 버퍼와 토폴로지로 GPU 메시를 생성합니다.
		 * @param[in,out] vertexBuffer 소유권을 이전할 정점 GPU 버퍼
		 * @param[in] vertexStride 정점 하나가 차지하는 바이트 간격
		 * @param[in,out] indexBuffer 소유권을 이전할 인덱스 GPU 버퍼
		 * @param[in] indexFormat 인덱스 원소의 DXGI 형식
		 * @param[in] topology 그리기 시 적용할 프리미티브 토폴로지
		 * @return 성공 시 생성된 GPU 메시, 실패 시 오류 메시지
		 */
		[[nodiscard]] static std::expected<GPUMesh, std::string> Create(
			GPUBuffer                vertexBuffer,
			U32                      vertexStride,
			GPUBuffer                indexBuffer,
			DXGI_FORMAT              indexFormat,
			D3D12_PRIMITIVE_TOPOLOGY topology);

	private:
		/**
		 * @brief 정점·인덱스 버퍼와 뷰 정보로 GPU 메시 인스턴스를 초기화합니다.
		 * @param[in,out] vertexBuffer 정점 GPU 버퍼
		 * @param[in] vertexBufferView Direct3D 12 정점 버퍼 뷰
		 * @param[in,out] indexBuffer 인덱스 GPU 버퍼
		 * @param[in] indexBufferView Direct3D 12 인덱스 버퍼 뷰
		 * @param[in] topology 프리미티브 토폴로지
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
