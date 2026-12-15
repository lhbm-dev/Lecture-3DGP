/**
 * @file
 * @brief 높이 표본과 설정을 읽어 지형 에셋과 렌더링 메시를 생성하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TerrainAssetImporter.hpp"

#include "../Core/BinaryReader.hpp"

#include "../Graphics/GPUDevice.hpp"
#include "../Graphics/GPUMesh.hpp"
#include "../Graphics/MeshVertex.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @struct TerrainImportSettings
		 * @brief 높이 데이터를 지형 좌표와 텍스처 좌표로 변환할 때 쓰는 설정을 정의합니다.
		 */
		struct TerrainImportSettings final
		{
			/**
			 * @brief 높이맵의 가로 방향 표본 수.
			 */
			U32 width = 0;

			/**
			 * @brief 높이맵의 세로 방향 표본 수.
			 */
			U32 height = 0;

			/**
			 * @brief 높이 표본 하나를 저장하는 비트 수.
			 */
			U32 bitDepth = 0;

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
		};

		/**
		 * @brief 지정한 경로의 확장자가 지형 에셋 형식인지 확인합니다.
		 * @param[in] path 확장자를 검사할 경로
		 * @return 지형 에셋 확장자 `.tukterrain` 또는 `.TUKTERRAIN` 일치 여부
		 */
		[[nodiscard]] bool HasTerrainExtension(const std::filesystem::path& path) noexcept
		{
			const std::string extension = path.extension().string();
			return extension == ".tukterrain" || extension == ".TUKTERRAIN";
		}

		/**
		 * @brief 높이맵에서 표본을 읽어 해당 형식의 최댓값으로 나눕니다.
		 * @tparam TSample 파일에 저장된 높이 표본의 정수 형식
		 * @param[in,out] file 높이 표본을 읽을 입력 파일
		 * @param[in] sampleCount 읽을 높이 표본 수
		 * @param[in] path 읽기 실패 메시지에 표시할 파일 경로
		 * @return 정규화한 높이 표본 목록 또는 입력 오류 메시지
		 */
		template <class TSample>
		[[nodiscard]] std::expected<std::vector<F32>, std::string> ReadAndNormalizeSamples(
			std::ifstream&               file,
			USize                        sampleCount,
			const std::filesystem::path& path)
		{
			std::vector<TSample> rawSamples(sampleCount, 0);
			if (!static_cast<bool>(file.read(
					reinterpret_cast<char*>(rawSamples.data()),
					static_cast<std::streamsize>(sampleCount * sizeof(TSample)))))
			{
				return std::unexpected("높이맵 데이터를 읽지 못했습니다: " + path.generic_string());
			}

			constexpr F32    MAX_SAMPLE_VALUE = static_cast<F32>(std::numeric_limits<TSample>::max());
			std::vector<F32> normalizedHeights(sampleCount, 0.0f);
			for (USize index = 0; index < sampleCount; ++index)
			{
				normalizedHeights[index] = static_cast<F32>(rawSamples[index]) / MAX_SAMPLE_VALUE;
			}

			return normalizedHeights;
		}

		/**
		 * @brief 높이 표본을 지형의 정점과 삼각형 인덱스로 변환합니다.
		 * @param[in] normalizedHeights 격자 순서대로 정렬된 정규화 높이
		 * @param[in] width 가로 방향 정점 수
		 * @param[in] height 세로 방향 정점 수
		 * @param[in] cellSize 인접 격자점 사이의 간격
		 * @param[in] heightScale 정규화 높이를 로컬 높이로 변환할 배율
		 * @param[in] uvTiling 텍스처 좌표의 가로·세로 반복 배율
		 * @param[in] sampleStep 인접 제어점 사이의 원본 격자 간격
		 * @param[out] outVertices 생성한 지형 정점을 저장할 목록
		 * @param[out] outIndices 생성한 삼각형 인덱스를 저장할 목록
		 */
		void BuildTerrainMeshData(
			std::span<const F32>     normalizedHeights,
			U32                      width,
			U32                      height,
			F32                      cellSize,
			F32                      heightScale,
			const Vector2D<F32>&     uvTiling,
			U32                      sampleStep,
			std::vector<MeshVertex>& outVertices,
			std::vector<U32>&        outIndices)
		{
			const U32   MESH_WIDTH = (width - 2) / sampleStep + 2;
			const U32   MESH_HEIGHT = (height - 2) / sampleStep + 2;
			const USize VERTEX_COUNT = static_cast<USize>(MESH_WIDTH) * MESH_HEIGHT;
			const USize INDEX_COUNT = static_cast<USize>(MESH_WIDTH - 1) * (MESH_HEIGHT - 1) * 6;

			outVertices.resize(VERTEX_COUNT);
			outIndices.clear();
			outIndices.reserve(INDEX_COUNT);

			const F32 halfWidth = static_cast<F32>(width - 1) * cellSize * 0.5f;
			const F32 halfDepth = static_cast<F32>(height - 1) * cellSize * 0.5f;
			const F32 invMaxX = 1.0f / static_cast<F32>(width - 1);
			const F32 invMaxZ = 1.0f / static_cast<F32>(height - 1);

			for (U32 meshZ = 0; meshZ < MESH_HEIGHT; ++meshZ)
			{
				const U32 Z = std::min(meshZ * sampleStep, height - 1);
				for (U32 meshX = 0; meshX < MESH_WIDTH; ++meshX)
				{
					const U32           X = std::min(meshX * sampleStep, width - 1);
					const USize         SAMPLE_INDEX = static_cast<USize>(Z) * width + X;
					const USize         VERTEX_INDEX = static_cast<USize>(meshZ) * MESH_WIDTH + meshX;
					const F32           posX = static_cast<F32>(X) * cellSize - halfWidth;
					const F32           posY = normalizedHeights[SAMPLE_INDEX] * heightScale;
					const F32           posZ = static_cast<F32>(Z) * cellSize - halfDepth;
					const Vector3D<F32> normal = TerrainAsset::CalculateGridNormal(
						normalizedHeights,
						width,
						height,
						X,
						Z,
						cellSize,
						heightScale);

					outVertices[VERTEX_INDEX] =
						MeshVertex{ .position = Vector3D<F32>{ posX, posY, posZ },
									.normal = normal,
									.color = ColorRGBA<F32>::GetWhite(),
									.textureCoordinate = Vector2D<F32>{
										static_cast<F32>(X) * invMaxX * uvTiling.GetX(),
										static_cast<F32>(Z) * invMaxZ * uvTiling.GetY() } };
				}
			}

			for (U32 z = 0; z < MESH_HEIGHT - 1; ++z)
			{
				for (U32 x = 0; x < MESH_WIDTH - 1; ++x)
				{
					const U32 TOP_LEFT = z * MESH_WIDTH + x;
					const U32 TOP_RIGHT = TOP_LEFT + 1;
					const U32 BOTTOM_LEFT = TOP_LEFT + MESH_WIDTH;
					const U32 BOTTOM_RIGHT = BOTTOM_LEFT + 1;

					outIndices.emplace_back(TOP_LEFT);
					outIndices.emplace_back(BOTTOM_LEFT);
					outIndices.emplace_back(TOP_RIGHT);

					outIndices.emplace_back(TOP_RIGHT);
					outIndices.emplace_back(BOTTOM_LEFT);
					outIndices.emplace_back(BOTTOM_RIGHT);
				}
			}
		}
	}

	std::expected<std::unique_ptr<TerrainAsset>, std::string> TerrainAssetImporter::Import(
		const std::filesystem::path& path) const
	{
		if (!HasTerrainExtension(path))
		{
			return std::unexpected("지형 로더에는 .tukterrain 높이맵 파일이 필요합니다.");
		}

		std::ifstream file(path, std::ios::binary | std::ios::ate);
		if (!file.is_open())
		{
			return std::unexpected("지형 높이맵 파일을 열 수 없습니다: " + path.generic_string());
		}

		const std::streamsize fileSize = file.tellg();
		if (fileSize <= 0)
		{
			return std::unexpected("지형 높이맵 파일이 비어 있습니다: " + path.generic_string());
		}

		file.seekg(0, std::ios::beg);

		constexpr U64         HEADER_SIZE = 3 * sizeof(U32) + 4 * sizeof(F32);
		BinaryReader          reader(file);
		TerrainImportSettings settings{};
		F32                   uvTilingX = 0.0f;
		F32                   uvTilingY = 0.0f;
		if (!reader.Read(
				settings.width,
				settings.height,
				settings.bitDepth,
				settings.cellSize,
				settings.heightScale,
				uvTilingX,
				uvTilingY))
		{
			return std::unexpected("지형 헤더를 읽지 못했습니다: " + path.generic_string());
		}

		const bool hasValidDimensions =
			settings.width >= 2 && settings.height >= 2 && (settings.bitDepth == 8 || settings.bitDepth == 16);
		const bool hasValidScaleAndTiling =
			settings.cellSize > 0.0f && settings.heightScale >= 0.0f && uvTilingX > 0.0f && uvTilingY > 0.0f;
		if (!hasValidDimensions || !hasValidScaleAndTiling)
		{
			return std::unexpected("지형 헤더의 설정값이 유효하지 않습니다: " + path.generic_string());
		}

		settings.uvTiling = Vector2D<F32>{ uvTilingX, uvTilingY };

		const U32  width = settings.width;
		const U32  height = settings.height;
		const bool is16Bit = settings.bitDepth == 16;
		const U64  sampleCount64 = static_cast<U64>(width) * height;
		const U64  sampleSize = is16Bit ? sizeof(U16) : sizeof(U8);
		if (sampleCount64 > BinaryReader::MAX_ELEMENTS ||
			static_cast<U64>(fileSize) != HEADER_SIZE + sampleCount64 * sampleSize)
		{
			return std::unexpected(
				"지형 높이 데이터 크기가 해상도 및 샘플 형식과 일치하지 않습니다: " + path.generic_string());
		}

		const USize sampleCount = static_cast<USize>(sampleCount64);
		auto        normalizedHeights = is16Bit ? ReadAndNormalizeSamples<U16>(file, sampleCount, path)
												: ReadAndNormalizeSamples<U8>(file, sampleCount, path);
		if (!normalizedHeights)
		{
			return std::unexpected(normalizedHeights.error());
		}

		std::vector<MeshVertex> vertices;
		std::vector<U32>        indices;
		BuildTerrainMeshData(
			*normalizedHeights,
			width,
			height,
			settings.cellSize,
			settings.heightScale,
			settings.uvTiling,
			1,
			vertices,
			indices);

		auto gpuMesh = device.CreateMesh(
			std::as_bytes(std::span<const MeshVertex>(vertices)),
			sizeof(MeshVertex),
			std::as_bytes(std::span<const U32>(indices)),
			DXGI_FORMAT_R32_UINT,
			D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		if (!gpuMesh)
		{
			return std::unexpected(gpuMesh.error());
		}

		constexpr U32 PATCH_STEP = 4;
		BuildTerrainMeshData(
			*normalizedHeights,
			width,
			height,
			settings.cellSize,
			settings.heightScale,
			settings.uvTiling,
			PATCH_STEP,
			vertices,
			indices);

		auto patchMesh = device.CreateMesh(
			std::as_bytes(std::span<const MeshVertex>(vertices)),
			sizeof(MeshVertex),
			std::as_bytes(std::span<const U32>(indices)),
			DXGI_FORMAT_R32_UINT,
			D3D_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST);
		if (!patchMesh)
		{
			return std::unexpected(patchMesh.error());
		}

		auto heightBuffer = device.CreateUploadBuffer(std::as_bytes(std::span<const F32>(*normalizedHeights)));
		if (!heightBuffer)
		{
			return std::unexpected(heightBuffer.error());
		}

		return std::make_unique<TerrainAsset>(
			path,
			width,
			height,
			is16Bit,
			settings.cellSize,
			settings.heightScale,
			settings.uvTiling,
			std::move(*normalizedHeights),
			std::move(*gpuMesh),
			std::move(*patchMesh),
			std::move(*heightBuffer));
	}
}
