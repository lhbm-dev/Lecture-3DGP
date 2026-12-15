/**
 * @file
 * @brief 높이 샘플과 수평 간격을 기준으로 지형의 크기와 표면 데이터를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Graphics/GPUBuffer.hpp"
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
		explicit TerrainAsset(
			std::filesystem::path path,
			U32                   gridWidth,
			U32                   gridHeight,
			bool                  uses16BitHeight,
			F32                   gridCellSize,
			F32                   elevationScale,
			const Vector2D<F32>&  textureTiling,
			std::vector<F32>&&    heightSamples,
			GPUMesh&&             mesh,
			GPUMesh&&             patchMesh,
			GPUBuffer&&           heightBuffer) noexcept;

		/**
		 * @brief 지형 높이 격자의 가로 방향 표본 수를 반환합니다.
		 * @return 높이 격자의 가로 방향 표본 수
		 */
		[[nodiscard]] U32 GetWidth() const noexcept;

		/**
		 * @brief 지형 높이 격자의 깊이 방향 표본 수를 반환합니다.
		 * @return 높이 격자의 깊이 방향 표본 수
		 */
		[[nodiscard]] U32 GetHeight() const noexcept;

		/**
		 * @brief 원본 높이맵 표본이 16비트 형식인지 확인합니다.
		 * @return 원본 높이 표본의 16비트 형식 여부
		 */
		[[nodiscard]] bool Is16Bit() const noexcept;

		/**
		 * @brief 지형 격자 한 칸의 수평 크기를 반환합니다.
		 * @return 격자 한 칸의 수평 크기
		 */
		[[nodiscard]] F32 GetCellSize() const noexcept;

		/**
		 * @brief 정규화 높이에 곱하는 최대 높이 배율을 반환합니다.
		 * @return 최대 높이 배율
		 */
		[[nodiscard]] F32 GetHeightScale() const noexcept;

		/**
		 * @brief 텍스처 좌표 반복 배율을 반환합니다.
		 * @return 텍스처 좌표 반복 배율 참조
		 */
		[[nodiscard]] const Vector2D<F32>& GetUVTiling() const noexcept;

		/**
		 * @brief 지형 로컬 공간의 전체 가로 길이를 반환합니다.
		 * @return 지형 로컬 공간의 가로 길이
		 */
		[[nodiscard]] F32 GetLocalWidth() const noexcept;

		/**
		 * @brief 지형 로컬 공간의 전체 깊이 길이를 반환합니다.
		 * @return 지형 로컬 공간의 깊이 길이
		 */
		[[nodiscard]] F32 GetLocalDepth() const noexcept;

		/**
		 * @brief 지형 격자에 저장된 정규화 높이 표본 목록을 반환합니다.
		 * @return 지형 격자에 저장된 정규화 높이 표본 목록
		 */
		[[nodiscard]] std::span<const F32> GetNormalizedHeights() const noexcept;

		/**
		 * @brief 지정한 격자 인덱스의 정규화 높이를 반환합니다.
		 * @param[in] x 높이를 읽을 가로 격자 인덱스
		 * @param[in] z 높이를 읽을 깊이 격자 인덱스
		 * @return 지정한 인덱스에 대응하는 정규화 높이, 범위 밖이면 가장자리 표본 사용
		 */
		[[nodiscard]] F32 GetNormalizedHeightAt(U32 x, U32 z) const noexcept;

		/**
		 * @brief 지정한 연속 격자 좌표에서 주변 표본을 보간한 정규화 높이를 계산합니다.
		 * @param[in] gridX 높이를 보간할 가로 격자 좌표
		 * @param[in] gridZ 높이를 보간할 깊이 격자 좌표
		 * @return 주변 표본을 보간한 정규화 높이, 보간할 격자가 없으면 0
		 */
		[[nodiscard]] F32 SampleNormalizedHeight(F32 gridX, F32 gridZ) const noexcept;

		/**
		 * @brief 지정한 격자 위치의 지형 표면 법선 벡터를 계산합니다.
		 * @param[in] x 법선을 계산할 가로 격자 인덱스
		 * @param[in] z 법선을 계산할 깊이 격자 인덱스
		 * @return 지정한 격자 위치에서 계산한 지형 법선 벡터
		 */
		[[nodiscard]] Vector3D<F32> CalculateGridNormal(U32 x, U32 z) const noexcept;

		/**
		 * @brief 전달한 높이 표본과 격자 설정으로 지정한 격자 위치의 표면 법선 벡터를 계산합니다.
		 * @param[in] normalizedHeights 정규화된 지형 높이 표본 목록
		 * @param[in] width 높이 격자의 가로 표본 수
		 * @param[in] height 높이 격자의 깊이 표본 수
		 * @param[in] x 법선을 계산할 가로 격자 인덱스
		 * @param[in] z 법선을 계산할 깊이 격자 인덱스
		 * @param[in] cellSize 격자 한 칸의 수평 크기
		 * @param[in] heightScale 정규화 높이에 곱할 최대 높이 배율
		 * @return 지정한 격자 위치에서 계산한 지형 법선 벡터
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
		 * @brief 지형 렌더링에 사용할 GPU 메시를 반환합니다.
		 * @return 지형 렌더링용 GPU 메시 참조
		 */
		[[nodiscard]] const GPUMesh& GetGPUMesh() const noexcept;

		/**
		 * @brief 지형 테셀레이션에 사용할 저밀도 패치 메시를 반환합니다.
		 * @return 지형의 패치 메시 참조
		 */
		[[nodiscard]] const GPUMesh& GetPatchMesh() const noexcept;

		/**
		 * @brief 도메인 셰이더에서 읽을 정규화 높이 버퍼를 반환합니다.
		 * @return 원본 지형 격자 순서로 배열된 높이 버퍼 참조
		 */
		[[nodiscard]] const GPUBuffer& GetHeightBuffer() const noexcept;

	private:
		/**
		 * @brief 해당 지형 높이 데이터의 가로 표본 수.
		 */
		U32 width = 0;

		/**
		 * @brief 해당 지형 높이 데이터의 깊이 표본 수.
		 */
		U32 height = 0;

		/**
		 * @brief 원본 높이맵 표본의 16비트 형식 여부.
		 */
		bool is16Bit = false;

		/**
		 * @brief 격자 한 칸의 수평 크기.
		 */
		F32 cellSize = 4.0f;

		/**
		 * @brief 정규화 높이에 곱할 최대 높이 배율.
		 */
		F32 heightScale = 120.0f;

		/**
		 * @brief 텍스처 좌표의 가로·세로 반복 배율.
		 */
		Vector2D<F32> uvTiling{ 1.0f, 1.0f };

		/**
		 * @brief 지형 격자의 정규화된 높이 표본 목록.
		 */
		std::vector<F32> normalizedHeights;

		/**
		 * @brief 지형 렌더링에 사용할 GPU 메시.
		 */
		GPUMesh gpuMesh;

		/**
		 * @brief 지형 테셀레이션의 제어점과 패치 인덱스.
		 */
		GPUMesh gpuPatchMesh;

		/**
		 * @brief 도메인 셰이더가 읽을 원본 높이 표본.
		 */
		GPUBuffer gpuHeightBuffer;
	};

	inline TerrainAsset::TerrainAsset(
		std::filesystem::path path,
		U32                   gridWidth,
		U32                   gridHeight,
		bool                  uses16BitHeight,
		F32                   gridCellSize,
		F32                   elevationScale,
		const Vector2D<F32>&  textureTiling,
		std::vector<F32>&&    heightSamples,
		GPUMesh&&             mesh,
		GPUMesh&&             patchMesh,
		GPUBuffer&&           heightBuffer) noexcept
		: Asset(std::move(path))
		, width(gridWidth)
		, height(gridHeight)
		, is16Bit(uses16BitHeight)
		, cellSize(gridCellSize)
		, heightScale(elevationScale)
		, uvTiling(textureTiling)
		, normalizedHeights(std::move(heightSamples))
		, gpuMesh(std::move(mesh))
		, gpuPatchMesh(std::move(patchMesh))
		, gpuHeightBuffer(std::move(heightBuffer))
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

	inline const GPUMesh& TerrainAsset::GetPatchMesh() const noexcept
	{
		return gpuPatchMesh;
	}

	inline const GPUBuffer& TerrainAsset::GetHeightBuffer() const noexcept
	{
		return gpuHeightBuffer;
	}
}
