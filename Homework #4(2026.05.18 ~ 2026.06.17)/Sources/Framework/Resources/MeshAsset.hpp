/**
 * @file
 * @brief 메시 기하 정점 데이터와 인덱스 정보를 보관하는 `MeshAsset` 클래스를 선언합니다.
 */

#pragma once

#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <directxtk12/VertexTypes.h>

#include "../Math/ColorRGBA.hpp"
#include "../Math/Vector2D.hpp"
#include "../Math/Vector3D.hpp"

#include "Asset.hpp"

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class MeshAsset
	 * @brief 메시의 정점 속성, 경계 정보 및 인덱스 배열을 보관합니다.
	 */
	class MeshAsset final : public Asset
	{
	public:
		MeshAsset() noexcept = default;
		~MeshAsset() noexcept override = default;

		MeshAsset(const MeshAsset&) = delete;
		MeshAsset& operator=(const MeshAsset&) = delete;

		MeshAsset(MeshAsset&&) noexcept = default;
		MeshAsset& operator=(MeshAsset&&) noexcept = default;

		/**
		 * @brief 메시 기하 데이터를 바이너리 문자열로 직렬화합니다.
		 * @return 직렬화된 메시 데이터 문자열
		 */
		[[nodiscard]] std::string Serialize() const override;

		/**
		 * @brief 바이너리 문자열 뷰에서 메시 기하 데이터를 역직렬화합니다.
		 * @param[in] text 직렬화된 메시 데이터가 담긴 문자열 뷰
		 * @return 역직렬화 성공 여부
		 */
		[[nodiscard]] bool Deserialize(std::string_view text) override;

		/**
		 * @brief 해당 메시 에셋의 이름을 반환합니다.
		 * @return 해당 메시 에셋의 이름을 가리키는 문자열 뷰
		 */
		[[nodiscard]] std::string_view GetName() const noexcept;

		/**
		 * @brief 해당 메시 에셋의 이름을 설정합니다.
		 * @param[in] value 새로 설정할 메시 이름
		 */
		void SetName(std::string_view value) noexcept;

		/**
		 * @brief 경계 상자 중심 좌표를 반환합니다.
		 * @return 경계 상자 중심 좌표 참조
		 */
		[[nodiscard]] const Vector3D<F32>& GetBoundsCenter() const noexcept;

		/**
		 * @brief 경계 상자 반폭 벡터를 반환합니다.
		 * @return 경계 상자 반폭 벡터 참조
		 */
		[[nodiscard]] const Vector3D<F32>& GetBoundsExtents() const noexcept;

		/**
		 * @brief 정점 위치 배열 뷰를 반환합니다.
		 * @return 정점 위치 배열의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const Vector3D<F32>> GetPositions() const noexcept;

		/**
		 * @brief 정점 색상 배열 뷰를 반환합니다.
		 * @return 정점 색상 배열의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const ColorRGBA<F32>> GetColors() const noexcept;

		/**
		 * @brief 정점 법선 배열 뷰를 반환합니다.
		 * @return 정점 법선 배열의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const Vector3D<F32>> GetNormals() const noexcept;

		/**
		 * @brief 정점 텍스처 좌표 배열 뷰를 반환합니다.
		 * @return 텍스처 좌표 배열의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const Vector2D<F32>> GetTextureCoords() const noexcept;

		/**
		 * @brief DirectXTK12 정점 구조체 배열 뷰를 반환합니다.
		 * @return 통합 정점 배열의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const DirectX::VertexPositionNormalColor> GetVertices() const noexcept;

		/**
		 * @brief 삼각형 정점 인덱스 배열 뷰를 반환합니다.
		 * @return 인덱스 배열의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const U32> GetIndices() const noexcept;

	private:
		/**
		 * @brief 해당 메시 에셋의 이름.
		 */
		std::string name;

		/**
		 * @brief 경계 상자 중심 좌표.
		 */
		Vector3D<F32> boundsCenter{};

		/**
		 * @brief 경계 상자 반폭.
		 */
		Vector3D<F32> boundsExtents{};

		/**
		 * @brief 정점 위치 목록.
		 */
		std::vector<Vector3D<F32>> positions;

		/**
		 * @brief 정점 색상 목록.
		 */
		std::vector<ColorRGBA<F32>> colors;

		/**
		 * @brief 정점 법선 벡터 목록.
		 */
		std::vector<Vector3D<F32>> normals;

		/**
		 * @brief 텍스처 좌표 목록.
		 */
		std::vector<Vector2D<F32>> textureCoords;

		/**
		 * @brief 정점 목록.
		 */
		std::vector<DirectX::VertexPositionNormalColor> vertices;

		/**
		 * @brief 정점을 연결하는 인덱스 목록.
		 */
		std::vector<U32> indices;
	};

	inline std::string_view MeshAsset::GetName() const noexcept
	{
		return name;
	}

	inline void MeshAsset::SetName(std::string_view value) noexcept
	{
		name.assign(value);
	}

	inline const Vector3D<F32>& MeshAsset::GetBoundsCenter() const noexcept
	{
		return boundsCenter;
	}

	inline const Vector3D<F32>& MeshAsset::GetBoundsExtents() const noexcept
	{
		return boundsExtents;
	}

	inline std::span<const Vector3D<F32>> MeshAsset::GetPositions() const noexcept
	{
		return positions;
	}

	inline std::span<const ColorRGBA<F32>> MeshAsset::GetColors() const noexcept
	{
		return colors;
	}

	inline std::span<const Vector3D<F32>> MeshAsset::GetNormals() const noexcept
	{
		return normals;
	}

	inline std::span<const Vector2D<F32>> MeshAsset::GetTextureCoords() const noexcept
	{
		return textureCoords;
	}

	inline std::span<const DirectX::VertexPositionNormalColor> MeshAsset::GetVertices() const noexcept
	{
		return vertices;
	}

	inline std::span<const U32> MeshAsset::GetIndices() const noexcept
	{
		return indices;
	}
}
