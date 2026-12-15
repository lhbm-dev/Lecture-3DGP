/**
 * @file
 * @brief 높이 데이터로 지형 표면 정보를 구성하는 지형 리소스를 선언합니다.
 */

#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include "Resource.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	class Mesh;

	/**
	 * @class Terrain
	 * @brief 높이 데이터로부터 지형의 표면 정보를 제공합니다.
	 */
	class Terrain final : public Resource
	{
	public:
		Terrain() = default;
		~Terrain() override = default;

		/**
		 * @brief 높이맵 파일을 읽어 지형 메시와 표면 데이터를 구성합니다.
		 * @return 입력에서 지형 데이터를 읽어 초기화했는지 여부
		 */
		bool Load() override;

		/**
		 * @brief 로드한 지형 표본과 메시 데이터를 해제합니다.
		 */
		void Unload() override;

		/**
		 * @brief 메시를 반환합니다.
		 * @return 메시 포인터
		 */
		[[nodiscard]] Mesh* GetMesh() const noexcept;

		/**
		 * @brief 너비를 반환합니다.
		 * @return 너비
		 */
		[[nodiscard]] uint32_t GetWidth() const noexcept;

		/**
		 * @brief 높이를 반환합니다.
		 * @return 높이
		 */
		[[nodiscard]] uint32_t GetHeight() const noexcept;

		/**
		 * @brief 셀 크기를 반환합니다.
		 * @return 셀 크기
		 */
		[[nodiscard]] float GetCellSize() const noexcept;

		/**
		 * @brief 높이 스케일을 반환합니다.
		 * @return 높이 스케일
		 */
		[[nodiscard]] float GetHeightScale() const noexcept;

		/**
		 * @brief 지정한 격자 위치의 지형 높이를 반환합니다.
		 * @param newX 높이를 읽을 가로 격자 인덱스
		 * @param newZ 높이를 읽을 깊이 격자 인덱스
		 * @return 지정한 격자 위치의 지형 높이
		 */
		[[nodiscard]] float GetHeightAt(uint32_t newX, uint32_t newZ) const noexcept;

		/**
		 * @brief 지정한 로컬 위치가 지형의 수평 범위 안에 있는지 확인합니다.
		 * @param localX 지형 기준의 가로 좌표
		 * @param localZ 지형 기준의 깊이 좌표
		 * @return 지정한 수평 위치의 지형 범위 포함 여부
		 */
		[[nodiscard]] bool ContainsLocalPosition(float localX, float localZ) const noexcept;

		/**
		 * @brief 지정한 로컬 위치의 지형 높이를 주변 표본에서 보간합니다.
		 * @param localX 높이를 구할 지형 로컬 가로 좌표
		 * @param localZ 높이를 구할 지형 로컬 깊이 좌표
		 * @return 지정한 수평 위치에서 보간한 지형 높이
		 */
		[[nodiscard]] float SampleHeightAtLocalPosition(float localX, float localZ) const noexcept;

	private:
		/**
		 * @brief 높이 데이터를 바탕으로 지형 메시를 구성합니다.
		 * @return 높이 데이터로 지형 메시를 생성했는지 여부
		 */
		[[nodiscard]] bool BuildMesh();

		/**
		 * @brief 지정한 격자 지점의 지형 높이를 반환합니다.
		 * @param newX 표본을 읽을 가로 격자 인덱스
		 * @param newZ 표본을 읽을 깊이 격자 인덱스
		 * @return 지정한 격자 지점의 지형 높이
		 */
		[[nodiscard]] float SampleHeight(uint32_t newX, uint32_t newZ) const noexcept;

		/**
		 * @brief 지정한 격자 위치에서 지형 표면의 법선을 계산합니다.
		 * @param newX 법선을 계산할 가로 격자 인덱스
		 * @param newZ 법선을 계산할 깊이 격자 인덱스
		 * @return 지정한 격자 위치에서 계산한 표면의 법선 벡터
		 */
		[[nodiscard]] Vector3D CalculateNormal(uint32_t newX, uint32_t newZ) const noexcept;

	private:
		/**
		 * @brief 해당 지형 높이 데이터의 가로 표본 수.
		 */
		uint32_t width{ 0 };

		/**
		 * @brief 해당 지형 높이 데이터의 세로 표본 수.
		 */
		uint32_t height{ 0 };

		/**
		 * @brief 셀 크기.
		 */
		float cellSize{ 4.0f };

		/**
		 * @brief 높이 스케일.
		 */
		float heightScale{ 120.0f };

		/**
		 * @brief 높이맵 표본이 16비트 정수 형식인지 여부.
		 */
		bool is16Bit{ false };

		/**
		 * @brief 격자 순서로 저장된 지형 높이 표본 목록.
		 */
		std::vector<uint16_t> samples;

		/**
		 * @brief 해당 지형이 소유하는 지형 메시.
		 */
		std::unique_ptr<Mesh> mesh;
	};
}
