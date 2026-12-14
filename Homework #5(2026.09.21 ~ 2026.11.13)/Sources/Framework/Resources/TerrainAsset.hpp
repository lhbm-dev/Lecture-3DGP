/**
 * @file
 * @brief 지형 높이 표본과 렌더링 메시를 보관하는 지형 에셋 클래스를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "../Graphics/GPUMesh.hpp"

#include "../Math/Vector2D.hpp"
#include "../Math/Vector3D.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @class TerrainAsset
	 * @brief 높이 샘플과 수평 간격을 기준으로 지형의 크기와 표면 데이터를 제공합니다.
	 */
	class TerrainAsset final : public Asset
	{
	public:
		/**
		 * @brief 지정한 지형 정보와 높이 데이터, 그래픽 장치 메시로 지형 에셋을 생성합니다.
		 * @param[in] path 지형 에셋의 원본 파일 경로
		 * @param[in] width 지형 높이맵의 가로 표본 개수
		 * @param[in] height 지형 높이맵의 세로 표본 개수
		 * @param[in] is16Bit 높이 표본의 16비트 정수 사용 여부
		 * @param[in] cellSize 인접 표본 사이의 월드 단위 간격
		 * @param[in] heightScale 정규화된 높이에 곱할 월드 단위 높이 배율
		 * @param[in] uvTiling 텍스처 좌표 반복 배율
		 * @param[in,out] normalizedHeights 이동할 0~1 정규화 높이 배열
		 * @param[in,out] gpuMesh 소유권을 이전할 그래픽 장치 메시
		 */
		explicit TerrainAsset(
			std::filesystem::path path,
			U32                   width,
			U32                   height,
			bool                  is16Bit,
			F32                   cellSize,
			F32                   heightScale,
			const Vector2D<F32>&  uvTiling,
			std::vector<F32>&&    normalizedHeights,
			GPUMesh&&             gpuMesh) noexcept;

		/**
		 * @brief 너비를 반환합니다.
		 * @return 너비
		 */
		[[nodiscard]] U32 GetWidth() const noexcept;

		/**
		 * @brief 높이를 반환합니다.
		 * @return 높이
		 */
		[[nodiscard]] U32 GetHeight() const noexcept;

		/**
		 * @brief 높이맵 표본이 16비트 정수 형식인지 확인합니다.
		 * @return 높이맵 표본의 16비트 저장 여부
		 */
		[[nodiscard]] bool Is16Bit() const noexcept;

		/**
		 * @brief 셀 크기를 반환합니다.
		 * @return 셀 크기
		 */
		[[nodiscard]] F32 GetCellSize() const noexcept;

		/**
		 * @brief 높이 스케일을 반환합니다.
		 * @return 높이 스케일
		 */
		[[nodiscard]] F32 GetHeightScale() const noexcept;

		/**
		 * @brief 텍스처 좌표 반복 배율을 반환합니다.
		 * @return 텍스처 좌표 반복 배율 참조
		 */
		[[nodiscard]] const Vector2D<F32>& GetUVTiling() const noexcept;

		/**
		 * @brief 로컬 너비를 반환합니다.
		 * @return 로컬 너비
		 */
		[[nodiscard]] F32 GetLocalWidth() const noexcept;

		/**
		 * @brief 로컬 깊이를 반환합니다.
		 * @return 로컬 깊이
		 */
		[[nodiscard]] F32 GetLocalDepth() const noexcept;

		/**
		 * @brief 정규화된 높이를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const F32> GetNormalizedHeights() const noexcept;

		/**
		 * @brief 정규화된 지정한 위치의 높이를 반환합니다.
		 * @param[in] x 지형 격자의 가로 인덱스
		 * @param[in] z 지형 격자의 세로 인덱스
		 * @return 지정한 격자 정점의 정규화된 높이
		 */
		[[nodiscard]] F32 GetNormalizedHeightAt(U32 x, U32 z) const noexcept;

		/**
		 * @brief 지정한 격자 실수 좌표에서 정규화된 지형 높이를 이중선형 보간합니다.
		 * @param[in] gridX 보간할 격자 가로 좌표
		 * @param[in] gridZ 보간할 격자 세로 좌표
		 * @return 지정한 격자 위치의 정규화된 높이
		 */
		[[nodiscard]] F32 SampleNormalizedHeight(F32 gridX, F32 gridZ) const noexcept;

		/**
		 * @brief 격자 법선을 계산합니다.
		 * @param[in] x 법선을 계산할 격자의 가로 인덱스
		 * @param[in] z 법선을 계산할 격자의 세로 인덱스
		 * @return 지정한 격자 위치에서 계산한 지형 법선
		 */
		[[nodiscard]] Vector3D<F32> CalculateGridNormal(U32 x, U32 z) const noexcept;

		/**
		 * @brief 격자 법선을 계산합니다.
		 * @param[in] normalizedHeights 정규화된 높이 배열
		 * @param[in] width 지형 격자의 가로 표본 수
		 * @param[in] height 지형 격자의 세로 표본 수
		 * @param[in] x 법선을 계산할 격자의 가로 인덱스
		 * @param[in] z 법선을 계산할 격자의 세로 인덱스
		 * @param[in] cellSize 인접 표본 사이의 월드 단위 간격
		 * @param[in] heightScale 정규화된 높이에 곱할 높이 배율
		 * @return 지정한 격자 위치에서 계산한 지형 법선
		 */
		[[nodiscard]] static Vector3D<F32> CalculateGridNormal(
			std::span<const F32> normalizedHeights,
			U32                  width,
			U32                  height,
			U32                  x,
			U32                  z,
			F32                  cellSize,
			F32                  heightScale) noexcept;

		/**
		 * @brief 그래픽 장치 메시를 반환합니다.
		 * @return 그래픽 장치 메시 참조
		 */
		[[nodiscard]] const GPUMesh& GetGPUMesh() const noexcept;

	private:
		/**
		 * @brief 해당 지형 높이 데이터의 가로 표본 수.
		 */
		U32 width = 0;

		/**
		 * @brief 해당 지형 높이 데이터의 세로 표본 수.
		 */
		U32 height = 0;

		/**
		 * @brief 16비트 높이 표본 사용 여부.
		 */
		bool is16Bit = false;

		/**
		 * @brief 셀 크기.
		 */
		F32 cellSize = 4.0f;

		/**
		 * @brief 높이 스케일.
		 */
		F32 heightScale = 120.0f;

		/**
		 * @brief 텍스처 좌표 반복 배율.
		 */
		Vector2D<F32> uvTiling{ 1.0f, 1.0f };

		/**
		 * @brief 정규화된 높이 목록.
		 */
		std::vector<F32> normalizedHeights;

		/**
		 * @brief 그래픽 장치 메시.
		 */
		GPUMesh gpuMesh;
	};

	inline TerrainAsset::TerrainAsset(
		std::filesystem::path path,
		U32                   width,
		U32                   height,
		bool                  is16Bit,
		F32                   cellSize,
		F32                   heightScale,
		const Vector2D<F32>&  uvTiling,
		std::vector<F32>&&    normalizedHeights,
		GPUMesh&&             gpuMesh) noexcept
		: Asset(std::move(path))
		, width(width)
		, height(height)
		, is16Bit(is16Bit)
		, cellSize(cellSize)
		, heightScale(heightScale)
		, uvTiling(uvTiling)
		, normalizedHeights(std::move(normalizedHeights))
		, gpuMesh(std::move(gpuMesh))
	{
	}

	inline U32 TerrainAsset::GetWidth() const noexcept
	{
		return width;
	}

	inline U32 TerrainAsset::GetHeight() const noexcept
	{
		return height;
	}

	inline bool TerrainAsset::Is16Bit() const noexcept
	{
		return is16Bit;
	}

	inline F32 TerrainAsset::GetCellSize() const noexcept
	{
		return cellSize;
	}

	inline F32 TerrainAsset::GetHeightScale() const noexcept
	{
		return heightScale;
	}

	inline const Vector2D<F32>& TerrainAsset::GetUVTiling() const noexcept
	{
		return uvTiling;
	}

	inline F32 TerrainAsset::GetLocalWidth() const noexcept
	{
		if (width < 2 || cellSize <= 0.0f)
		{
			return 0.0f;
		}

		return static_cast<F32>(width - 1) * cellSize;
	}

	inline F32 TerrainAsset::GetLocalDepth() const noexcept
	{
		if (height < 2 || cellSize <= 0.0f)
		{
			return 0.0f;
		}

		return static_cast<F32>(height - 1) * cellSize;
	}

	inline std::span<const F32> TerrainAsset::GetNormalizedHeights() const noexcept
	{
		return normalizedHeights;
	}

	inline const GPUMesh& TerrainAsset::GetGPUMesh() const noexcept
	{
		return gpuMesh;
	}
}
