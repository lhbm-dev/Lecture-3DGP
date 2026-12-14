/**
 * @file
 * @brief 이미지 파일을 읽어 2차원 텍스처 에셋을 생성하는 임포터를 선언합니다.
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
	 * @brief 이미지 파일의 서브리소스를 읽고 2차원 그래픽 장치 텍스처를 생성합니다.
	 */
	class TextureAssetImporter final : public AssetImporter<TextureAsset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템 및 그래픽 장치와 연결된 텍스처 임포터를 생성합니다.
		 * @param[in,out] owner 임포터를 관리하는 에셋 서브시스템
		 * @param[in] device 2차원 텍스처를 생성할 그래픽 장치
		 */
		explicit TextureAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept;

		/**
		 * @brief 지정한 경로의 텍스처 이미지 파일을 읽어 에셋을 생성합니다.
		 * @param[in] path 읽어올 텍스처 파일 경로
		 * @return 생성된 텍스처 에셋, 실패 시 오류 문자열
		 */
		[[nodiscard]] std::expected<std::unique_ptr<TextureAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		/**
		 * @brief 장치.
		 */
		const GPUDevice& device;
	};

	inline TextureAssetImporter::TextureAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept
		: AssetImporter<TextureAsset>(owner)
		, device(device)
	{
	}
}
