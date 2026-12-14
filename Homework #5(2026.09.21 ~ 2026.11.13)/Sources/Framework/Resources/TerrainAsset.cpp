/**
 * @file
 * @brief 지형 높이 표본의 이중선형 보간과 격자 법선 계산 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TerrainAsset.hpp"

namespace TUK
{
	F32 TerrainAsset::GetNormalizedHeightAt(U32 x, U32 z) const noexcept
	{
		if (width == 0 || height == 0 || normalizedHeights.empty())
		{
			return 0.0f;
		}

		const U32   clampedX = std::min(x, width - 1);
		const U32   clampedZ = std::min(z, height - 1);
		const USize index = static_cast<USize>(clampedZ) * width + clampedX;
		if (index >= normalizedHeights.size())
		{
			return 0.0f;
		}

		return normalizedHeights[index];
	}

	F32 TerrainAsset::SampleNormalizedHeight(F32 gridX, F32 gridZ) const noexcept
	{
		if (width < 2 || height < 2 || normalizedHeights.empty())
		{
			return 0.0f;
		}

		const F32 clampedX = std::clamp(gridX, 0.0f, static_cast<F32>(width - 1));
		const F32 clampedZ = std::clamp(gridZ, 0.0f, static_cast<F32>(height - 1));

		const U32 x0 = static_cast<U32>(std::floor(clampedX));
		const U32 z0 = static_cast<U32>(std::floor(clampedZ));
		const U32 x1 = std::min(x0 + 1, width - 1);
		const U32 z1 = std::min(z0 + 1, height - 1);

		const F32 tx = clampedX - static_cast<F32>(x0);
		const F32 tz = clampedZ - static_cast<F32>(z0);

		const F32 h00 = GetNormalizedHeightAt(x0, z0);
		const F32 h10 = GetNormalizedHeightAt(x1, z0);
		const F32 h01 = GetNormalizedHeightAt(x0, z1);
		const F32 h11 = GetNormalizedHeightAt(x1, z1);

		const F32 h0 = h00 + (h10 - h00) * tx;
		const F32 h1 = h01 + (h11 - h01) * tx;
		return h0 + (h1 - h0) * tz;
	}

	Vector3D<F32> TerrainAsset::CalculateGridNormal(U32 x, U32 z) const noexcept
	{
		return CalculateGridNormal(normalizedHeights, width, height, x, z, cellSize, heightScale);
	}

	Vector3D<F32> TerrainAsset::CalculateGridNormal(
		std::span<const F32> normalizedHeights,
		U32                  width,
		U32                  height,
		U32                  x,
		U32                  z,
		F32                  cellSize,
		F32                  heightScale) noexcept
	{
		if (width < 2 || height < 2 || cellSize <= 0.0f ||
			normalizedHeights.size() < static_cast<USize>(width) * height)
		{
			return Vector3D<F32>::GetUp();
		}

		const auto sampleHeight = [&](U32 sampleX, U32 sampleZ) noexcept -> F32
		{
			const U32 clampedX = std::min(sampleX, width - 1);
			const U32 clampedZ = std::min(sampleZ, height - 1);
			return normalizedHeights[static_cast<USize>(clampedZ) * width + clampedX] * heightScale;
		};

		const U32 left = (x > 0) ? (x - 1) : x;
		const U32 right = (x + 1 < width) ? (x + 1) : x;
		const U32 down = (z > 0) ? (z - 1) : z;
		const U32 up = (z + 1 < height) ? (z + 1) : z;

		const F32 heightL = sampleHeight(left, z);
		const F32 heightR = sampleHeight(right, z);
		const F32 heightD = sampleHeight(x, down);
		const F32 heightU = sampleHeight(x, up);

		const F32 spanX = static_cast<F32>(right - left) * cellSize;
		const F32 spanZ = static_cast<F32>(up - down) * cellSize;

		const Vector3D<F32> tangentX{ spanX, heightR - heightL, 0.0f };
		const Vector3D<F32> tangentZ{ 0.0f, heightU - heightD, spanZ };
		Vector3D<F32>       normal = Vector3D<F32>::Cross(tangentZ, tangentX);
		normal.Normalize();
		return normal;
	}
}
