/**
 * @file
 * @brief 정점·인덱스 데이터와 DirectX 12 GPU 버퍼를 관리하는 메시 클래스를 선언합니다.
 */

#pragma once

#include <cstdint>
#include <vector>

#include <wrl.h>

#include <d3d12.h>

#include "Resource.hpp"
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
		 * @brief 메시 리소스 파일을 읽어 정점·인덱스 데이터와 GPU 버퍼를 준비합니다.
		 * @return 입력에서 메시 데이터를 읽어 초기화했는지 여부
		 */
		bool Load() override;

		/**
		 * @brief 로드한 메시의 정점·인덱스 데이터와 GPU 버퍼를 해제합니다.
		 */
		void Unload() override;

		/**
		 * @brief 정점 목록을 지정합니다.
		 * @param[in] newVertices 정점 목록
		 */
		void SetVertices(std::vector<Vertex>&& newVertices);

		/**
		 * @brief 인덱스 목록을 지정합니다.
		 * @param[in] newIndices 정점을 연결하는 인덱스 목록
		 */
		void SetIndices(std::vector<uint32_t>&& newIndices);

		/**
		 * @brief 정점 목록을 반환합니다.
		 * @return 정점 목록 참조
		 */
		[[nodiscard]] const std::vector<Vertex>& GetVertices() const noexcept;

		/**
		 * @brief 인덱스 목록을 반환합니다.
		 * @return 인덱스 목록 참조
		 */
		[[nodiscard]] const std::vector<uint32_t>& GetIndices() const noexcept;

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
		 * @brief 정점 버퍼와 인덱스 버퍼 GPU 리소스를 생성합니다.
		 * @param[in] newDevice GPU 버퍼를 생성할 그래픽 장치
		 * @return 해당 메시의 그래픽 버퍼 생성 성공 여부
		 */
		bool CreateBuffers(ID3D12Device* newDevice);

	private:
		/**
		 * @brief 파일 스트림의 다음 토큰이 예상 태그와 일치하는지 확인합니다.
		 * @param[in,out] newFile 읽을 입력 파일 스트림
		 * @param[in] expectedTag 기대하는 태그 문자열
		 * @return 파일에서 읽은 태그와 지정한 태그의 일치 여부
		 */
		bool ReadTag(std::ifstream& newFile, const std::string& expectedTag);

		/**
		 * @brief 파일 스트림에서 3차원 벡터 값을 읽습니다.
		 * @param[in,out] newFile 읽을 입력 파일 스트림
		 * @param[out] newVector 읽은 값을 저장할 3차원 벡터
		 */
		void ReadVector3(std::ifstream& newFile, Vector3D& newVector);

		/**
		 * @brief 정점 목록.
		 */
		std::vector<Vertex> vertices;

		/**
		 * @brief 정점을 연결하는 인덱스 목록.
		 */
		std::vector<uint32_t> indices;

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
		 * @brief 경계 최솟값.
		 */
		Vector3D boundsMin;

		/**
		 * @brief 경계 최댓값.
		 */
		Vector3D boundsMax;
	};
}
