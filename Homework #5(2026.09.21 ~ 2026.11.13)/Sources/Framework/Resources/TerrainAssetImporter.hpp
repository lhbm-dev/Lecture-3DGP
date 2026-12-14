/**
 * @file
 * @brief 지형 높이맵 파일을 읽어오는 임포터 클래스를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "AssetImporter.hpp"
#include "TerrainAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class TerrainAssetImporter
	 * @brief 높이 샘플과 설정을 읽어 지형 에셋 및 렌더링 메시를 생성합니다.
	 */
	class TerrainAssetImporter final : public AssetImporter<TerrainAsset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템 및 그래픽 장치와 연결된 지형 임포터를 생성합니다.
		 * @param[in,out] owner 임포터를 관리하는 에셋 서브시스템
		 * @param[in] device 지형 메시 버퍼를 생성할 그래픽 장치
		 */
		explicit TerrainAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept;

		/**
		 * @brief 지정한 경로의 지형 높이맵 파일을 읽어 에셋을 생성합니다.
		 * @param[in] path 읽어올 지형 높이맵 파일 경로
		 * @return 생성된 지형 에셋, 실패 시 오류 문자열
		 */
		[[nodiscard]] std::expected<std::unique_ptr<TerrainAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		/**
		 * @brief 장치.
		 */
		const GPUDevice& device;
	};

	inline TerrainAssetImporter::TerrainAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept
		: AssetImporter<TerrainAsset>(owner)
		, device(device)
	{
	}
}
