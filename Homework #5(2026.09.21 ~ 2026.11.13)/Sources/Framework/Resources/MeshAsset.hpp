#pragma once

#include "../Core/Common.hpp"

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
		/**
		 * @brief `MeshAsset` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param path 경로
		 * @param gpuMesh 그래픽 장치 메쉬
		 */
		explicit MeshAsset(std::filesystem::path path, GPUMesh&& gpuMesh) noexcept;

		/**
		 * @brief 경계 중심을 반환합니다.
		 * @return 경계 중심 참조
		 */
		[[nodiscard]] const Vector3D<F32>& GetBoundsCenter() const noexcept;

		/**
		 * @brief 경계 중심을 지정합니다.
		 * @param[in] value 새로 설정할 경계 중심
		 */
		void SetBoundsCenter(const Vector3D<F32>& value) noexcept;

		/**
		 * @brief 경계 반폭을 반환합니다.
		 * @return 경계 반폭 참조
		 */
		[[nodiscard]] const Vector3D<F32>& GetBoundsExtents() const noexcept;

		/**
		 * @brief 경계 반폭을 지정합니다.
		 * @param[in] value 새로 설정할 경계 반폭
		 */
		void SetBoundsExtents(const Vector3D<F32>& value) noexcept;

		/**
		 * @brief `Positions`를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const Vector3D<F32>> GetPositions() const noexcept;

		/**
		 * @brief `Positions`를 지정합니다.
		 * @param value 새로 설정할 `Positions`
		 */
		void SetPositions(std::vector<Vector3D<F32>>&& value) noexcept;

		/**
		 * @brief `Colors`를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const ColorRGBA<F32>> GetColors() const noexcept;

		/**
		 * @brief `Colors`를 지정합니다.
		 * @param value 새로 설정할 `Colors`
		 */
		void SetColors(std::vector<ColorRGBA<F32>>&& value) noexcept;

		/**
		 * @brief `Normals`를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const Vector3D<F32>> GetNormals() const noexcept;

		/**
		 * @brief `Normals`를 지정합니다.
		 * @param value 새로 설정할 `Normals`
		 */
		void SetNormals(std::vector<Vector3D<F32>>&& value) noexcept;

		/**
		 * @brief 텍스처 좌표를 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const Vector2D<F32>> GetTextureCoords() const noexcept;

		/**
		 * @brief 텍스처 좌표를 지정합니다.
		 * @param value 새로 설정할 텍스처 좌표
		 */
		void SetTextureCoords(std::vector<Vector2D<F32>>&& value) noexcept;

		/**
		 * @brief 정점 목록을 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const MeshVertex> GetVertices() const noexcept;

		/**
		 * @brief 정점 목록을 지정합니다.
		 * @param value 새로 설정할 정점 목록
		 */
		void SetVertices(std::vector<MeshVertex>&& value) noexcept;

		/**
		 * @brief 인덱스 목록을 반환합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const U32> GetIndices() const noexcept;

		/**
		 * @brief 인덱스 목록을 지정합니다.
		 * @param value 새로 설정할 인덱스 목록
		 */
		void SetIndices(std::vector<U32>&& value) noexcept;

		/**
		 * @brief 그래픽 장치 메쉬를 반환합니다.
		 * @return 그래픽 장치 메쉬 참조
		 */
		[[nodiscard]] const GPUMesh& GetGPUMesh() const noexcept;

	private:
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

	inline MeshAsset::MeshAsset(std::filesystem::path path, GPUMesh&& gpuMesh) noexcept
		: Asset(std::move(path))
		, gpuMesh(std::move(gpuMesh))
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
