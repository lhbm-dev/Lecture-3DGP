/**
 * @file
 * @brief 큐브맵 이미지 파일을 읽어오는 임포터 클래스를 선언합니다.
 */

#pragma once

#include "AssetImporter.hpp"
#include "CubemapAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class CubemapAssetImporter
	 * @brief 큐브맵 이미지를 읽어 각 면과 밉 레벨을 그래픽 장치에 올리는 기능을 제공합니다.
	 */
	class CubemapAssetImporter final : public AssetImporter<CubemapAsset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템 및 그래픽 장치와 연결된 큐브맵 임포터를 생성합니다.
		 * @param[in,out] owner 임포터를 관리하는 에셋 서브시스템
		 * @param[in] device 큐브맵 텍스처를 생성할 그래픽 장치
		 */
		explicit CubemapAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept;

		/**
		 * @brief 지정한 경로의 큐브맵 이미지 파일을 읽어 에셋을 생성합니다.
		 * @param[in] path 읽어올 큐브맵 파일 경로
		 * @return 생성된 큐브맵 에셋, 실패 시 오류 문자열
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
