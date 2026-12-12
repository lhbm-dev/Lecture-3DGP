#pragma once

#include "AssetImporter.hpp"
#include "CubemapAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class CubemapAssetImporter
	 * @brief 큐브맵 이미지를 읽고 각 면과 밉 레벨을 그래픽 장치로 올립니다.
	 */
	class CubemapAssetImporter final : public AssetImporter<CubemapAsset>
	{
	public:
		/**
		 * @brief `CubemapAssetImporter` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param owner 소유자
		 * @param[in] device 장치
		 */
		explicit CubemapAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept;

		/**
		 * @brief `CubemapAssetImporter`를 가져옵니다.
		 * @param[in] path 경로
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<std::unique_ptr<CubemapAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		/**
		 * @brief 장치.
		 */
		const GPUDevice& device;
	};

	inline CubemapAssetImporter::CubemapAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept
		: AssetImporter<CubemapAsset>(owner)
		, device(device)
	{
	}
}
