/**
 * @file
 * @brief 지형 에셋과 월드 좌표를 연결해 표면 높이와 법선 조회 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Math/Vector2D.hpp"
#include "../Math/Vector3D.hpp"

#include "ComponentBase.hpp"

namespace TUK
{
	template <Scalarable TScalar>
	class Matrix4x4;

	class TerrainAsset;

	/**
	 * @class Terrain
	 * @brief 지형 에셋과 월드 좌표를 연결해 표면 높이와 법선 조회 기능을 제공합니다.
	 */
	class Terrain final : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 해당 컴포넌트가 참조하는 지형 에셋을 반환합니다.
		 * @return 연결된 지형 에셋 포인터, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const TerrainAsset* GetTerrain() const noexcept;

		/**
		 * @brief 해당 컴포넌트가 참조할 지형 에셋을 설정합니다.
		 * @param[in] value 새로 연결할 지형 에셋 포인터
		 */
		void SetTerrain(const TerrainAsset* value) noexcept;

		/**
		 * @brief 지형 격자 한 칸의 로컬 간격을 반환합니다.
		 * @return 격자 셀 한 변의 로컬 크기
		 */
		[[nodiscard]] F32 GetCellSize() const noexcept;

		/**
		 * @brief 지형 높이맵 표본에 적용하는 수직 스케일 배율을 반환합니다.
		 * @return 높이 표본에 곱하는 수직 스케일 값
		 */
		[[nodiscard]] F32 GetHeightScale() const noexcept;

		/**
		 * @brief 지형 표면에 적용할 텍스처 좌표 반복 배율을 반환합니다.
		 * @return 텍스처 좌표 반복 배율 참조
		 */
		[[nodiscard]] const Vector2D<F32>& GetUVTiling() const noexcept;

		/**
		 * @brief 해당 지형이 유효한 지형 에셋을 참조하고 있는지 확인합니다.
		 * @return 해당 지형의 사용 가능 여부
		 */
		[[nodiscard]] bool IsValid() const noexcept;

		/**
		 * @brief 지형 로컬 공간 기준 가로 전체 너비를 반환합니다.
		 * @return 지형 로컬 공간의 X 축 전체 길이
		 */
		[[nodiscard]] F32 GetLocalWidth() const noexcept;

		/**
		 * @brief 지형 로컬 공간 기준 세로 전체 깊이를 반환합니다.
		 * @return 지형 로컬 공간의 Z 축 전체 길이
		 */
		[[nodiscard]] F32 GetLocalDepth() const noexcept;

		/**
		 * @brief 지정한 로컬 위치가 지형의 수평 범위 안에 있는지 확인합니다.
		 * @param[in] localX 지형 기준의 가로 좌표
		 * @param[in] localZ 지형 기준의 깊이 좌표
		 * @return 지정한 수평 위치의 지형 범위 포함 여부
		 */
		[[nodiscard]] bool ContainsLocalPosition(F32 localX, F32 localZ) const noexcept;

		/**
		 * @brief 지정한 로컬 위치의 지형 높이를 주변 표본에서 보간합니다.
		 * @param[in] localX 높이를 구할 지형 로컬 가로 좌표
		 * @param[in] localZ 높이를 구할 지형 로컬 깊이 좌표
		 * @return 지정한 수평 위치에서 보간한 지형 높이
		 */
		[[nodiscard]] F32 SampleHeightAtLocalPosition(F32 localX, F32 localZ) const noexcept;

		/**
		 * @brief 지정한 로컬 위치의 지형 표면 법선을 표본에서 계산합니다.
		 * @param[in] localX 법선을 구할 지형 로컬 가로 좌표
		 * @param[in] localZ 법선을 구할 지형 로컬 깊이 좌표
		 * @return 지정한 로컬 위치의 지형 표면 법선
		 */
		[[nodiscard]] Vector3D<F32> SampleNormalAtLocalPosition(F32 localX, F32 localZ) const noexcept;

		/**
		 * @brief 지정한 월드 위치가 지형의 수평 범위 안에 있는지 확인합니다.
		 * @param[in] worldPosition 월드 공간의 위치
		 * @return 지정한 월드 위치의 지형 범위 포함 여부
		 */
		[[nodiscard]] bool ContainsWorldPosition(const Vector3D<F32>& worldPosition) const noexcept;

		/**
		 * @brief 지정한 월드 위치의 지형 높이를 주변 표본에서 보간합니다.
		 * @param[in] worldPosition 월드 공간의 위치
		 * @return 지정한 월드 위치에서의 지형 높이
		 */
		[[nodiscard]] F32 SampleHeightAtWorldPosition(const Vector3D<F32>& worldPosition) const noexcept;

		/**
		 * @brief 지정한 월드 위치의 지형 표면 법선을 표본에서 계산합니다.
		 * @param[in] worldPosition 월드 공간의 위치
		 * @return 지정한 월드 위치에서의 지형 표면 법선
		 */
		[[nodiscard]] Vector3D<F32> SampleNormalAtWorldPosition(const Vector3D<F32>& worldPosition) const noexcept;

	private:
		/**
		 * @brief 지형의 월드 행렬과 역월드 행렬을 계산합니다.
		 * @param[out] outWorld 월드 변환 행렬을 받을 변수
		 * @param[out] outInverseWorld 역월드 변환 행렬을 받을 변수
		 * @return 지형의 월드 변환과 역변환을 구했는지 여부
		 */
		[[nodiscard]] bool TryGetWorldMatrices(Matrix4x4<F32>& outWorld, Matrix4x4<F32>& outInverseWorld)
			const noexcept;

		/**
		 * @brief 해당 지형이 참조하는 지형 에셋.
		 */
		const TerrainAsset* asset = nullptr;
	};

	inline const TerrainAsset* Terrain::GetTerrain() const noexcept
	{
		return asset;
	}

	inline void Terrain::SetTerrain(const TerrainAsset* value) noexcept
	{
		asset = value;
	}
}
