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
	 * @brief 그리기에 사용하는 그래픽 장치 메시를 에셋의 수명에 맞춰 보관합니다.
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
		 * @brief `Serialize`를 처리합니다.
		 * @return 해당 애셋의 내용을 직렬화한 문자열
		 */
		[[nodiscard]] std::string Serialize() const override;

		/**
		 * @brief `Deserialize`를 처리합니다.
		 * @param text 텍스트
		 * @return 입력 데이터에서 해당 에셋을 역직렬화했는지 여부
		 */
		[[nodiscard]] bool Deserialize(std::string_view text) override;

		/**
		 * @brief 해당 메시 에셋의 이름을 반환합니다.
		 * @return 해당 메시 에셋의 이름을 가리키는 문자열 뷰
		 */
		[[nodiscard]] std::string_view GetName() const noexcept;

		/**
		 * @brief 이름을 지정합니다.
		 * @param value 새로 설정할 이름
		 */
		void SetName(std::string_view value) noexcept;

		/**
		 * @brief 경계 중심을 반환합니다.
		 * @return 경계 중심 참조
		 */
		[[nodiscard]] const Vector3D<F32>& GetBoundsCenter() const noexcept;

		/**
		 * @brief 경계 반폭을 반환합니다.
		 * @return 경계 반폭 참조
		 */
		[[nodiscard]] const Vector3D<F32>& GetBoundsExtents() const noexcept;

		/**
		 * @brief `Positions`를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const Vector3D<F32>> GetPositions() const noexcept;

		/**
		 * @brief `Colors`를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const ColorRGBA<F32>> GetColors() const noexcept;

		/**
		 * @brief `Normals`를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const Vector3D<F32>> GetNormals() const noexcept;

		/**
		 * @brief 텍스처 좌표를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const Vector2D<F32>> GetTextureCoords() const noexcept;

		/**
		 * @brief 정점 목록을 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const DirectX::VertexPositionNormalColor> GetVertices() const noexcept;

		/**
		 * @brief 인덱스 목록을 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const U32> GetIndices() const noexcept;

	private:
		/**
		 * @brief 해당 메시 에셋의 이름.
		 */
		std::string name;

		/**
		 * @brief 경계 중심.
		 */
		Vector3D<F32> boundsCenter{};

		/**
		 * @brief 경계 반폭.
		 */
		Vector3D<F32> boundsExtents{};

		/**
		 * @brief `positions` 목록.
		 */
		std::vector<Vector3D<F32>> positions;

		/**
		 * @brief `colors` 목록.
		 */
		std::vector<ColorRGBA<F32>> colors;

		/**
		 * @brief `normals` 목록.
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
