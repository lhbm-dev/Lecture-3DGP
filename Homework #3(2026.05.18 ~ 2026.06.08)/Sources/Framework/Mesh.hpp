#pragma once

#include <cstdint>
#include <vector>

#include <wrl.h>

#include <d3d12.h>

#include "ColorRGBA.hpp"
#include "Resource.hpp"
#include "Vector2D.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	/**
	 * @struct Vertex
	 * @brief 메쉬의 정점 속성을 정의합니다.
	 */
	struct Vertex
	{
		/**
		 * @brief 위치.
		 */
		Vector3D position;

		/**
		 * @brief 표면의 법선 벡터.
		 */
		Vector3D normal;
	};

	/**
	 * @class Mesh
	 * @brief 렌더링에 사용할 정점과 인덱스를 보관합니다.
	 */
	class Mesh final : public Resource
	{
	public:
		Mesh() = default;
		~Mesh() override;

		/**
		 * @brief `Mesh`를 로드합니다.
		 * @return 입력에서 메시 데이터를 읽어 초기화했는지 여부
		 */
		bool Load() override;

		/**
		 * @brief `Mesh`를 언로드합니다.
		 */
		void Unload() override;

		/**
		 * @brief 정점 목록을 지정합니다.
		 * @param newVertices 정점 목록
		 */
		void SetVertices(std::vector<Vertex>&& newVertices);

		/**
		 * @brief 인덱스 목록을 지정합니다.
		 * @param newIndices 정점을 연결하는 인덱스 목록
		 */
		void SetIndices(std::vector<uint32_t>&& newIndices);

		/**
		 * @brief 정점 목록을 반환합니다.
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] const std::vector<Vertex>& GetVertices() const noexcept;

		/**
		 * @brief 인덱스 목록을 반환합니다.
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] const std::vector<uint32_t>& GetIndices() const noexcept;

		/**
		 * @brief `Colors`를 반환합니다.
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] const std::vector<ColorRGBA>& GetColors() const noexcept;

		/**
		 * @brief 텍스처 좌표를 반환합니다.
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] const std::vector<Vector2D>& GetTextureCoordinates() const noexcept;

		/**
		 * @brief `SubMeshes`를 반환합니다.
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] const std::vector<std::vector<uint32_t>>& GetSubMeshes() const noexcept;

		/**
		 * @brief 메쉬 이름을 반환합니다.
		 * @return 메쉬 이름 참조
		 */
		[[nodiscard]] const std::wstring& GetMeshName() const noexcept;

		/**
		 * @brief 원본 정점 개수를 반환합니다.
		 * @return 원본 정점 개수
		 */
		[[nodiscard]] uint32_t GetSourceVertexCount() const noexcept;

		/**
		 * @brief 경계 중심을 반환합니다.
		 * @return 경계 중심 참조
		 */
		[[nodiscard]] const Vector3D& GetBoundsCenter() const noexcept;

		/**
		 * @brief 경계 반폭을 반환합니다.
		 * @return 경계 반폭 참조
		 */
		[[nodiscard]] const Vector3D& GetBoundsExtents() const noexcept;

		/**
		 * @brief 경계 최솟값을 반환합니다.
		 * @return 경계 최솟값 참조
		 */
		[[nodiscard]] const Vector3D& GetBoundsMin() const noexcept;

		/**
		 * @brief 경계 최댓값을 반환합니다.
		 * @return 경계 최댓값 참조
		 */
		[[nodiscard]] const Vector3D& GetBoundsMax() const noexcept;

		/**
		 * @brief 정점 버퍼를 반환합니다.
		 * @return 정점 버퍼 포인터
		 */
		[[nodiscard]] ID3D12Resource* GetVertexBuffer() const noexcept;

		/**
		 * @brief 정점 버퍼 뷰를 반환합니다.
		 * @return 정점 버퍼 뷰 참조
		 */
		[[nodiscard]] const D3D12_VERTEX_BUFFER_VIEW& GetVertexBufferView() const noexcept;

		/**
		 * @brief 인덱스 버퍼를 반환합니다.
		 * @return 인덱스 버퍼 포인터
		 */
		[[nodiscard]] ID3D12Resource* GetIndexBuffer() const noexcept;

		/**
		 * @brief 인덱스 버퍼 뷰를 반환합니다.
		 * @return 인덱스 버퍼 뷰 참조
		 */
		[[nodiscard]] const D3D12_INDEX_BUFFER_VIEW& GetIndexBufferView() const noexcept;

		/**
		 * @brief 해당 메시의 인덱스 수를 반환합니다.
		 * @return 해당 메시의 인덱스 수
		 */
		[[nodiscard]] uint32_t GetIndexCount() const noexcept;

		/**
		 * @brief 그래픽 장치 버퍼 포함 여부를 확인합니다.
		 * @return 해당 메시의 그래픽 버퍼 준비 여부
		 */
		[[nodiscard]] bool HasGpuBuffers() const noexcept;

		/**
		 * @brief `Buffers`를 생성합니다.
		 * @param newDevice 장치
		 * @return 해당 메시의 그래픽 버퍼 생성 성공 여부
		 */
		bool CreateBuffers(ID3D12Device* newDevice);

	private:
		/**
		 * @brief 벡터 2를 읽습니다.
		 * @param newFile 파일
		 * @param newVector 벡터
		 */
		void ReadVector2(std::ifstream& newFile, Vector2D& newVector);

		/**
		 * @brief 벡터 3를 읽습니다.
		 * @param newFile 파일
		 * @param newVector 벡터
		 */
		void ReadVector3(std::ifstream& newFile, Vector3D& newVector);

		/**
		 * @brief 색상을 읽습니다.
		 * @param newFile 파일
		 * @param newColor 색상
		 */
		void ReadColor(std::ifstream& newFile, ColorRGBA& newColor);

		/**
		 * @brief 경계 from 중심 반폭을 갱신합니다.
		 */
		void UpdateBoundsFromCenterExtents() noexcept;

		/**
		 * @brief 최솟값과 최댓값을 사용해 경계를 갱신합니다.
		 */
		void UpdateBoundsFromMinMax() noexcept;

		/**
		 * @brief rebuild 정점 목록을 처리합니다.
		 */
		void RebuildVertices();

		/**
		 * @brief rebuild 평탄화한 인덱스 목록을 처리합니다.
		 */
		void RebuildFlattenedIndices();

		/**
		 * @brief 메쉬 이름.
		 */
		std::wstring meshName;

		/**
		 * @brief 원본 정점 개수.
		 */
		uint32_t sourceVertexCount{ 0 };

		/**
		 * @brief 정점 목록.
		 */
		std::vector<Vertex> vertices;

		/**
		 * @brief 정점을 연결하는 인덱스 목록.
		 */
		std::vector<uint32_t> indices;

		/**
		 * @brief `positions` 목록.
		 */
		std::vector<Vector3D> positions;

		/**
		 * @brief `normals` 목록.
		 */
		std::vector<Vector3D> normals;

		/**
		 * @brief 텍스처 좌표 목록.
		 */
		std::vector<Vector2D> textureCoordinates;

		/**
		 * @brief `colors` 목록.
		 */
		std::vector<ColorRGBA> colors;

		/**
		 * @brief `subMeshes` 목록.
		 */
		std::vector<std::vector<uint32_t>> subMeshes;

		/**
		 * @brief 정점 버퍼.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> vertexBuffer;

		/**
		 * @brief 정점 버퍼 뷰.
		 */
		D3D12_VERTEX_BUFFER_VIEW vertexBufferView{};

		/**
		 * @brief 인덱스 버퍼.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> indexBuffer;

		/**
		 * @brief 인덱스 버퍼 뷰.
		 */
		D3D12_INDEX_BUFFER_VIEW indexBufferView{};

		/**
		 * @brief 경계 중심.
		 */
		Vector3D boundsCenter;

		/**
		 * @brief 경계 반폭.
		 */
		Vector3D boundsExtents;

		/**
		 * @brief 경계 최솟값.
		 */
		Vector3D boundsMin;

		/**
		 * @brief 경계 최댓값.
		 */
		Vector3D boundsMax;
	};
}
