/**
 * @file
 * @brief 이미지 파일의 서브리소스를 읽어 2차원 GPU 텍스처 에셋을 생성하는 인터페이스를 선언합니다.
 */

#pragma once

#include "AssetImporter.hpp"
#include "TextureAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class TextureAssetImporter
	 * @brief 이미지 파일의 서브리소스를 읽어 2차원 GPU 텍스처 에셋을 생성하는 기능을 제공합니다.
	 */
	class TextureAssetImporter final : public AssetImporter<TextureAsset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템과 GPU 장치에 연결된 텍스처 임포터를 생성합니다.
		 * @param[in] owner 해당 임포터를 관리하는 에셋 서브시스템
		 * @param[in] gpuDevice 2차원 GPU 텍스처 리소스를 생성할 GPU 장치
		 */
		explicit TextureAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept;

		/**
		 * @brief 지정한 경로의 파일에서 텍스처 에셋을 읽어 구성합니다.
		 * @param[in] path 불러올 텍스처 파일 경로
		 * @return 지정한 파일에서 읽어 구성한 텍스처 에셋, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<std::unique_ptr<TextureAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		/**
		 * @brief 에셋에 필요한 그래픽 리소스를 만드는 장치.
		 */
		const GPUDevice& device;
	};

	inline TextureAssetImporter::TextureAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept
		: AssetImporter<TextureAsset>(owner)
		, device(gpuDevice)
	{
	}
}
