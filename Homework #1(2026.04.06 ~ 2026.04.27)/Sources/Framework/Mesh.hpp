#pragma once

#include "ColorRGB.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	/**
	 * @class Mesh
	 * @brief 렌더링에 사용할 정점과 인덱스를 보관합니다.
	 */
	class Mesh
	{
	public:
		/**
		 * @struct Vertex
		 * @brief 메쉬의 정점 속성을 정의합니다.
		 */
		struct Vertex final
		{
			/**
			 * @brief 위치.
			 */
			Vector3D position;

			/**
			 * @brief 색상.
			 */
			ColorRGB color;
		};

		/**
		 * @brief 정점과 인덱스 데이터로 메시를 생성합니다.
		 * @param newVertices 정점 목록
		 * @param newIndices 정점을 연결하는 인덱스 목록
		 * @return 정점과 인덱스로 생성한 메시의 포인터
		 */
		static Mesh* CreateFromData(std::vector<Vertex> newVertices, std::vector<std::uint32_t> newIndices);

		/**
		 * @brief 지정한 파일에서 메시 데이터를 불러옵니다.
		 * @param[in] filePath 파일 경로
		 * @return 파일에서 불러온 메시의 포인터
		 * @retval 널 포인터 요청 조건에 맞는 유효한 결과가 없는 경우
		 */
		static Mesh* LoadFromFile(const std::string& filePath);

		// 테스트용
		/**
		 * @brief 지정한 크기와 색상으로 큐브 메시를 생성합니다.
		 * @param size 크기
		 * @param[in] newColor 색상
		 * @return 지정한 크기와 색상으로 생성한 큐브 메시의 포인터
		 */
		static Mesh* CreateCube(float size = 1.0f, const ColorRGB& newColor = ColorRGB::GetWhite());

		/**
		 * @brief 정점 목록을 반환합니다.
		 * @return 처리하거나 조회한 항목의 목록
		 */
		const std::vector<Vertex>& GetVertices() const;

		/**
		 * @brief 인덱스 목록을 반환합니다.
		 * @return 처리하거나 조회한 항목의 목록
		 */
		const std::vector<std::uint32_t>& GetIndices() const;

	private:
		/**
		 * @brief 이 객체가 소유하는 `loadedMeshes`.
		 */
		static std::unordered_map<std::string, std::unique_ptr<Mesh>> loadedMeshes;

		/**
		 * @brief generated 메쉬 식별자.
		 */
		static std::uint64_t generatedMeshId;

		/**
		 * @brief 정점 목록.
		 */
		std::vector<Vertex> vertices;

		/**
		 * @brief 정점을 연결하는 인덱스 목록.
		 */
		std::vector<std::uint32_t> indices;
	};
}
