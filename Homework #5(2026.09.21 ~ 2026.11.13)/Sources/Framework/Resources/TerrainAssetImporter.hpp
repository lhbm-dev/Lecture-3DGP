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
		 * @brief `TerrainAssetImporter` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param owner 소유자
		 * @param[in] device 장치
		 */
		explicit TerrainAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept;

		/**
		 * @brief `TerrainAssetImporter`를 가져옵니다.
		 * @param[in] path 경로
		 * @return 성공 시 결과, 실패 시 오류 값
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
