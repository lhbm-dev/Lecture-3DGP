/**
 * @file
 * @brief 지형 높이맵 파싱과 격자 정점·인덱스 버퍼 생성 기능을 정의합니다.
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
		 * @brief 지형 에셋을 가져오는 데 필요한 입력 설정을 정의합니다.
		 */
		struct TerrainImportSettings final
		{
			/**
			 * @brief 너비.
			 */
			U32 width = 0;

			/**
			 * @brief 높이.
			 */
			U32 height = 0;

			/**
			 * @brief 표본당 비트 깊이.
			 */
			U32 bitDepth = 0;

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
		};

		/**
		 * @brief 파일 경로가 지형 높이맵 확장자를 가지는지 확인합니다.
		 * @param[in] path 확인할 파일 경로
		 * @return 지형 에셋 파일 확장자 일치 여부
		 */
		[[nodiscard]] bool HasTerrainExtension(const std::filesystem::path& path) noexcept
		{
			const std::string extension = path.extension().string();
			return extension == ".tukterrain" || extension == ".TUKTERRAIN";
		}

		/**
		 * @brief 파일 스트림에서 원시 높이 표본을 읽어 0~1 범위의 부동 소수점 배열로 정규화합니다.
		 * @tparam TSample 높이맵 파일에 저장된 정수 표본 타입
		 * @param[in,out] file 높이 표본을 읽을 바이너리 파일 스트림
		 * @param[in] sampleCount 읽어올 전체 표본 개수
		 * @param[in] path 오류 보고에 사용할 파일 경로
		 * @return 정규화된 높이 배열, 읽기 실패 시 오류 문자열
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
		 * @brief 정규화된 높이 배열에서 지형 격자 정점과 삼각형 인덱스 목록을 생성합니다.
		 * @param[in] normalizedHeights 0~1 범위로 정규화된 높이 배열
		 * @param[in] width 지형 격자의 가로 표본 수
		 * @param[in] height 지형 격자의 세로 표본 수
		 * @param[in] cellSize 인접 표본 사이의 월드 단위 간격
		 * @param[in] heightScale 정규화된 높이에 곱할 월드 단위 높이 배율
		 * @param[in] uvTiling 텍스처 좌표 반복 배율
		 * @param[out] outVertices 생성된 정점 데이터를 저장할 출력 벡터
		 * @param[out] outIndices 생성된 삼각형 인덱스를 저장할 출력 벡터
		 */
		void BuildTerrainMeshData(
			std::span<const F32>     normalizedHeights,
			U32                      width,
			U32                      height,
			F32                      cellSize,
			F32                      heightScale,
			const Vector2D<F32>&     uvTiling,
			std::vector<MeshVertex>& outVertices,
			std::vector<U32>&        outIndices)
		{
			const USize vertexCount = static_cast<USize>(width) * height;
			const USize indexCount = static_cast<USize>(width - 1) * (height - 1) * 6;

			outVertices.resize(vertexCount);
			outIndices.clear();
			outIndices.reserve(indexCount);

			const F32 halfWidth = static_cast<F32>(width - 1) * cellSize * 0.5f;
			const F32 halfDepth = static_cast<F32>(height - 1) * cellSize * 0.5f;
			const F32 invMaxX = 1.0f / static_cast<F32>(width - 1);
			const F32 invMaxZ = 1.0f / static_cast<F32>(height - 1);

			for (U32 z = 0; z < height; ++z)
			{
				for (U32 x = 0; x < width; ++x)
				{
					const USize         index = static_cast<USize>(z) * width + x;
					const F32           posX = static_cast<F32>(x) * cellSize - halfWidth;
					const F32           posY = normalizedHeights[index] * heightScale;
					const F32           posZ = static_cast<F32>(z) * cellSize - halfDepth;
					const Vector3D<F32> normal = TerrainAsset::CalculateGridNormal(
						normalizedHeights,
						width,
						height,
						x,
						z,
						cellSize,
						heightScale);

					outVertices[index] = MeshVertex{ .position = Vector3D<F32>{ posX, posY, posZ },
													 .normal = normal,
													 .color = ColorRGBA<F32>::GetWhite(),
													 .textureCoordinate = Vector2D<F32>{
														 static_cast<F32>(x) * invMaxX * uvTiling.GetX(),
														 static_cast<F32>(z) * invMaxZ * uvTiling.GetY() } };
				}
			}

			for (U32 z = 0; z < height - 1; ++z)
			{
				for (U32 x = 0; x < width - 1; ++x)
				{
					const U32 topLeft = z * width + x;
					const U32 topRight = topLeft + 1;
					const U32 bottomLeft = (z + 1) * width + x;
					const U32 bottomRight = bottomLeft + 1;

					outIndices.emplace_back(topLeft);
					outIndices.emplace_back(bottomLeft);
					outIndices.emplace_back(topRight);

					outIndices.emplace_back(topRight);
					outIndices.emplace_back(bottomLeft);
					outIndices.emplace_back(bottomRight);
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

		return std::make_unique<TerrainAsset>(
			path,
			width,
			height,
			is16Bit,
			settings.cellSize,
			settings.heightScale,
			settings.uvTiling,
			std::move(*normalizedHeights),
			std::move(*gpuMesh));
	}
}
