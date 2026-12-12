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
		 * @brief `TextureAssetImporter` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param owner 소유자
		 * @param[in] device 장치
		 */
		explicit TextureAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept;

		/**
		 * @brief `TextureAssetImporter`를 가져옵니다.
		 * @param[in] path 경로
		 * @return 성공 시 결과, 실패 시 오류 값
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
