/**
 * @file
 * @brief 큐브맵 이미지를 읽어 각 면과 밉 레벨을 GPU 텍스처로 올리는 인터페이스를 선언합니다.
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
	 * @brief 큐브맵 이미지를 읽어 각 면과 밉 레벨을 GPU 텍스처로 올리는 기능을 제공합니다.
	 */
	class CubemapAssetImporter final : public AssetImporter<CubemapAsset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템과 GPU 장치에 연결된 큐브맵 임포터를 생성합니다.
		 * @param[in] owner 해당 임포터를 관리하는 에셋 서브시스템
		 * @param[in] gpuDevice 큐브맵 텍스처 리소스를 생성할 GPU 장치
		 */
		explicit CubemapAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept;

		/**
		 * @brief 지정한 경로의 파일에서 큐브맵 에셋을 읽어 구성합니다.
		 * @param[in] path 불러올 큐브맵 파일 경로
		 * @return 지정한 파일에서 읽어 구성한 큐브맵 에셋, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<std::unique_ptr<CubemapAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		/**
		 * @brief 에셋에 필요한 그래픽 리소스를 만드는 장치.
		 */
		const GPUDevice& device;
	};

	inline CubemapAssetImporter::CubemapAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept
		: AssetImporter<CubemapAsset>(owner)
		, device(gpuDevice)
	{
	}
}
