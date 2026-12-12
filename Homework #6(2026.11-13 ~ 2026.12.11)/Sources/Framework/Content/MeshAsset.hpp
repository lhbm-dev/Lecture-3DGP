#pragma once

#include "../Core/Types.hpp"

#include "../Graphics/GPUMesh.hpp"
#include "../Graphics/MeshVertex.hpp"

#include "../Math/ColorRGBA.hpp"
#include "../Math/Vector2D.hpp"
#include "../Math/Vector3D.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @class MeshAsset
	 * @brief 그리기에 사용하는 그래픽 장치 메시를 에셋의 수명에 맞춰 보관합니다.
	 */
	class MeshAsset final : public Asset
	{
	public:
		explicit MeshAsset(std::filesystem::path path, GPUMesh&& mesh) noexcept;

		/**
		 * @brief 경계 중심을 반환합니다.
		 * @return 메시를 감싸는 경계 상자의 중심
		 */
		[[nodiscard]] const Vector3D<F32>& GetBoundsCenter() const noexcept;

		/**
		 * @brief 경계 중심을 지정합니다.
		 * @param[in] value 새로 설정할 경계 중심
		 */
		void SetBoundsCenter(const Vector3D<F32>& value) noexcept;

		/**
		 * @brief 경계 반폭을 반환합니다.
		 * @return 메시 경계 상자의 축별 반길이
		 */
		[[nodiscard]] const Vector3D<F32>& GetBoundsExtents() const noexcept;

		/**
		 * @brief 경계 반폭을 지정합니다.
		 * @param[in] value 새로 설정할 경계 반폭
		 */
		void SetBoundsExtents(const Vector3D<F32>& value) noexcept;

		/**
		 * @brief 메시 정점의 위치 목록을 반환합니다.
		 * @return 메시 정점의 위치 목록
		 */
		[[nodiscard]] std::span<const Vector3D<F32>> GetPositions() const noexcept;

		/**
		 * @brief 지정한 위치 목록으로 메시 정점의 위치 데이터를 교체합니다.
		 * @param value 메시에 적용할 정점별 위치 목록
		 */
		void SetPositions(std::vector<Vector3D<F32>>&& value) noexcept;

		/**
		 * @brief 메시 정점의 색상 목록을 반환합니다.
		 * @return 메시 정점의 색상 목록
		 */
		[[nodiscard]] std::span<const ColorRGBA<F32>> GetColors() const noexcept;

		/**
		 * @brief 지정한 색상 목록으로 메시 정점의 색상 데이터를 교체합니다.
		 * @param value 메시에 적용할 정점별 색상 목록
		 */
		void SetColors(std::vector<ColorRGBA<F32>>&& value) noexcept;

		/**
		 * @brief 메시 정점의 법선 목록을 반환합니다.
		 * @return 메시 정점의 법선 목록
		 */
		[[nodiscard]] std::span<const Vector3D<F32>> GetNormals() const noexcept;

		/**
		 * @brief 지정한 법선 목록으로 메시 정점의 법선 데이터를 교체합니다.
		 * @param value 메시에 적용할 정점별 법선 목록
		 */
		void SetNormals(std::vector<Vector3D<F32>>&& value) noexcept;

		/**
		 * @brief 텍스처 좌표를 반환합니다.
		 * @return 메시 정점에 대응하는 텍스처 좌표 목록
		 */
		[[nodiscard]] std::span<const Vector2D<F32>> GetTextureCoords() const noexcept;

		/**
		 * @brief 지정한 좌표 목록으로 메시 정점의 텍스처 좌표 데이터를 교체합니다.
		 * @param value 메시 정점에 대응시킬 텍스처 좌표 목록
		 */
		void SetTextureCoords(std::vector<Vector2D<F32>>&& value) noexcept;

		/**
		 * @brief 정점 목록을 반환합니다.
		 * @return 메시를 구성하는 정점 목록
		 */
		[[nodiscard]] std::span<const MeshVertex> GetVertices() const noexcept;

		/**
		 * @brief 정점 목록을 지정합니다.
		 * @param value 새로 설정할 정점 목록
		 */
		void SetVertices(std::vector<MeshVertex>&& value) noexcept;

		/**
		 * @brief 인덱스 목록을 반환합니다.
		 * @return 메시의 정점을 연결하는 인덱스 목록
		 */
		[[nodiscard]] std::span<const U32> GetIndices() const noexcept;

		/**
		 * @brief 인덱스 목록을 지정합니다.
		 * @param value 새로 설정할 인덱스 목록
		 */
		void SetIndices(std::vector<U32>&& value) noexcept;

		/**
		 * @brief 그래픽 장치 메쉬를 반환합니다.
		 * @return 해당 메시를 렌더링하는 데 사용할 그래픽 장치 메시
		 */
		[[nodiscard]] const GPUMesh& GetGPUMesh() const noexcept;

	private:
		/**
		 * @brief 메시를 감싸는 경계 상자의 중심.
		 */
		Vector3D<F32> boundsCenter{};

		/**
		 * @brief 메시 경계 상자의 축별 반길이.
		 */
		Vector3D<F32> boundsExtents{};

		/**
		 * @brief 메시 정점의 위치 목록.
		 */
		std::vector<Vector3D<F32>> positions;

		/**
		 * @brief 메시 정점에 적용할 색상 목록.
		 */
		std::vector<ColorRGBA<F32>> colors;

		/**
		 * @brief 메시 정점의 법선 목록.
		 */
		std::vector<Vector3D<F32>> normals;

		/**
		 * @brief 메시 정점에 대응하는 텍스처 좌표 목록.
		 */
		std::vector<Vector2D<F32>> textureCoords;

		/**
		 * @brief 정점 목록.
		 */
		std::vector<MeshVertex> vertices;

		/**
		 * @brief 정점을 연결하는 인덱스 목록.
		 */
		std::vector<U32> indices;

		/**
		 * @brief 그래픽 장치 메쉬.
		 */
		GPUMesh gpuMesh;
	};

	inline MeshAsset::MeshAsset(std::filesystem::path path, GPUMesh&& mesh) noexcept
		: Asset(std::move(path))
		, gpuMesh(std::move(mesh))
	{
	}

	inline const Vector3D<F32>& MeshAsset::GetBoundsCenter() const noexcept
	{
		return boundsCenter;
	}

	inline void MeshAsset::SetBoundsCenter(const Vector3D<F32>& value) noexcept
	{
		boundsCenter = value;
	}

	inline const Vector3D<F32>& MeshAsset::GetBoundsExtents() const noexcept
	{
		return boundsExtents;
	}

	inline void MeshAsset::SetBoundsExtents(const Vector3D<F32>& value) noexcept
	{
		boundsExtents = value;
	}

	inline std::span<const Vector3D<F32>> MeshAsset::GetPositions() const noexcept
	{
		return positions;
	}

	inline void MeshAsset::SetPositions(std::vector<Vector3D<F32>>&& value) noexcept
	{
		positions = std::move(value);
	}

	inline std::span<const ColorRGBA<F32>> MeshAsset::GetColors() const noexcept
	{
		return colors;
	}

	inline void MeshAsset::SetColors(std::vector<ColorRGBA<F32>>&& value) noexcept
	{
		colors = std::move(value);
	}

	inline std::span<const Vector3D<F32>> MeshAsset::GetNormals() const noexcept
	{
		return normals;
	}

	inline void MeshAsset::SetNormals(std::vector<Vector3D<F32>>&& value) noexcept
	{
		normals = std::move(value);
	}

	inline std::span<const Vector2D<F32>> MeshAsset::GetTextureCoords() const noexcept
	{
		return textureCoords;
	}

	inline void MeshAsset::SetTextureCoords(std::vector<Vector2D<F32>>&& value) noexcept
	{
		textureCoords = std::move(value);
	}

	inline std::span<const MeshVertex> MeshAsset::GetVertices() const noexcept
	{
		return vertices;
	}

	inline void MeshAsset::SetVertices(std::vector<MeshVertex>&& value) noexcept
	{
		vertices = std::move(value);
	}

	inline std::span<const U32> MeshAsset::GetIndices() const noexcept
	{
		return indices;
	}

	inline void MeshAsset::SetIndices(std::vector<U32>&& value) noexcept
	{
		indices = std::move(value);
	}

	inline const GPUMesh& MeshAsset::GetGPUMesh() const noexcept
	{
		return gpuMesh;
	}
}
