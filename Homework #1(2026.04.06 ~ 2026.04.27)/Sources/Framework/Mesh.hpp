/**
 * @file
 * @brief 렌더링에 사용할 정점과 인덱스 데이터를 관리하는 메시 클래스를 선언합니다.
 */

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
		 * @brief 메시의 정점 속성을 정의합니다.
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
		 * @param[in] filePath 불러올 메시 파일 경로
		 * @return 파일에서 불러온 메시의 포인터
		 * @retval nullptr 파일을 열 수 없거나 읽기에 실패한 경우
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
		 * @return 정점 목록 참조
		 */
		const std::vector<Vertex>& GetVertices() const;

		/**
		 * @brief 인덱스 목록을 반환합니다.
		 * @return 인덱스 목록 참조
		 */
		const std::vector<std::uint32_t>& GetIndices() const;

	private:
		/**
		 * @brief 경로별로 로드해 캐시한 메시 목록.
		 */
		static std::unordered_map<std::string, std::unique_ptr<Mesh>> loadedMeshes;

		/**
		 * @brief 절차적으로 생성한 메시에 부여할 고유 식별자.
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
