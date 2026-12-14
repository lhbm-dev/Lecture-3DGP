/**
 * @file
 * @brief 정점·인덱스 데이터와 Direct3D 12 GPU 버퍼를 관리하는 `Mesh` 클래스를 선언합니다.
 */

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
	 * @brief 메시의 정점 속성을 정의합니다.
	 */
	struct Vertex
	{
		/**
		 * @brief 정점의 로컬 공간 위치 좌표.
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
		 * @brief 파일 경로에서 메시 기하 데이터를 읽어 초기화합니다.
		 * @return 메시 데이터 로드 성공 여부
		 */
		bool Load() override;

		/**
		 * @brief 보관 중인 CPU 정점·인덱스 데이터와 GPU 버퍼를 해제합니다.
		 */
		void Unload() override;

		/**
		 * @brief 정점 목록의 소유권을 이전받아 설정합니다.
		 * @param[in,out] newVertices 설정할 정점 배열
		 */
		void SetVertices(std::vector<Vertex>&& newVertices);

		/**
		 * @brief 인덱스 목록의 소유권을 이전받아 설정합니다.
		 * @param[in,out] newIndices 정점을 연결하는 인덱스 배열
		 */
		void SetIndices(std::vector<uint32_t>&& newIndices);

		/**
		 * @brief 통합 정점 목록을 반환합니다.
		 * @return 정점 배열 상수 참조
		 */
		[[nodiscard]] const std::vector<Vertex>& GetVertices() const noexcept;

		/**
		 * @brief 평탄화된 삼각형 인덱스 목록을 반환합니다.
		 * @return 인덱스 배열 상수 참조
		 */
		[[nodiscard]] const std::vector<uint32_t>& GetIndices() const noexcept;

		/**
		 * @brief 정점 색상 목록을 반환합니다.
		 * @return 정점 색상 배열 상수 참조
		 */
		[[nodiscard]] const std::vector<ColorRGBA>& GetColors() const noexcept;

		/**
		 * @brief 정점 텍스처 좌표 목록을 반환합니다.
		 * @return 텍스처 좌표 배열 상수 참조
		 */
		[[nodiscard]] const std::vector<Vector2D>& GetTextureCoordinates() const noexcept;

		/**
		 * @brief 하위 메시별 인덱스 배열 목록을 반환합니다.
		 * @return 하위 메시 인덱스 배열 목록 상수 참조
		 */
		[[nodiscard]] const std::vector<std::vector<uint32_t>>& GetSubMeshes() const noexcept;

		/**
		 * @brief 메시 이름을 반환합니다.
		 * @return 메시 이름 상수 참조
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
		 * @brief 지정한 그래픽 장치에 정점·인덱스 GPU 버퍼를 생성해 업로드합니다.
		 * @param[in,out] newDevice 버퍼 생성에 사용할 Direct3D 12 장치 포인터
		 * @return GPU 버퍼 생성 성공 여부
		 */
		bool CreateBuffers(ID3D12Device* newDevice);

	private:
		/**
		 * @brief 바이너리 파일 스트림에서 2차원 실수 벡터를 읽습니다.
		 * @param[in,out] newFile 입력 바이너리 파일 스트림
		 * @param[out] newVector 읽은 값을 저장할 2차원 벡터
		 */
		void ReadVector2(std::ifstream& newFile, Vector2D& newVector);

		/**
		 * @brief 바이너리 파일 스트림에서 3차원 실수 벡터를 읽습니다.
		 * @param[in,out] newFile 입력 바이너리 파일 스트림
		 * @param[out] newVector 읽은 값을 저장할 3차원 벡터
		 */
		void ReadVector3(std::ifstream& newFile, Vector3D& newVector);

		/**
		 * @brief 바이너리 파일 스트림에서 4채널 RGBA 색상을 읽습니다.
		 * @param[in,out] newFile 입력 바이너리 파일 스트림
		 * @param[out] newColor 읽은 값을 저장할 RGBA 색상
		 */
		void ReadColor(std::ifstream& newFile, ColorRGBA& newColor);

		/**
		 * @brief 중심과 반폭 값을 기준으로 경계 최솟값·최댓값을 계산해 갱신합니다.
		 */
		void UpdateBoundsFromCenterExtents() noexcept;

		/**
		 * @brief 최솟값과 최댓값을 사용해 경계를 갱신합니다.
		 */
		void UpdateBoundsFromMinMax() noexcept;

		/**
		 * @brief 분리된 정점 속성 배열을 GPU 정점 구조체 배열로 다시 조립합니다.
		 */
		void RebuildVertices();

		/**
		 * @brief 하위 메시별 인덱스 배열을 단일 평탄 인덱스 배열로 합칩니다.
		 */
		void RebuildFlattenedIndices();

		/**
		 * @brief 메시 이름.
		 */
		std::wstring meshName;

		/**
		 * @brief 원본 정점 개수.
		 */
		uint32_t sourceVertexCount{ 0 };

		/**
		 * @brief 통합 정점 목록.
		 */
		std::vector<Vertex> vertices;

		/**
		 * @brief 평탄화된 삼각형 정점 인덱스 목록.
		 */
		std::vector<uint32_t> indices;

		/**
		 * @brief 정점 위치 속성 목록.
		 */
		std::vector<Vector3D> positions;

		/**
		 * @brief 정점 법선 벡터 속성 목록.
		 */
		std::vector<Vector3D> normals;

		/**
		 * @brief 정점 텍스처 좌표 속성 목록.
		 */
		std::vector<Vector2D> textureCoordinates;

		/**
		 * @brief 정점 색상 속성 목록.
		 */
		std::vector<ColorRGBA> colors;

		/**
		 * @brief 하위 메시별 삼각형 인덱스 배열 목록.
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
