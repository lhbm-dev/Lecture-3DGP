#pragma once

#include "AssetImporter.hpp"
#include "BitmapFontAsset.hpp"

namespace TUK
{
	/**
	 * @class BitmapFontAssetImporter
	 * @brief 파일에 저장된 비트맵 글꼴 메트릭과 글리프를 읽습니다.
	 */
	class BitmapFontAssetImporter final : public AssetImporter<BitmapFontAsset>
	{
	public:
		/**
		 * @brief `BitmapFontAssetImporter` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param owner 소유자
		 */
		explicit BitmapFontAssetImporter(AssetSubsystem* owner) noexcept;

		/**
		 * @brief `BitmapFontAssetImporter`를 가져옵니다.
		 * @param[in] path 경로
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<std::unique_ptr<BitmapFontAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};

	inline BitmapFontAssetImporter::BitmapFontAssetImporter(AssetSubsystem* owner) noexcept
		: AssetImporter<BitmapFontAsset>(owner)
	{
	}
}
