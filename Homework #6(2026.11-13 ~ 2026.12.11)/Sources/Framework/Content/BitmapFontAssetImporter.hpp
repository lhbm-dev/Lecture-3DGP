/**
 * @file
 * @brief 파일에 저장된 비트맵 글꼴 메트릭과 글리프를 읽어들이는 인터페이스를 선언합니다.
 */

#pragma once

#include "AssetImporter.hpp"
#include "BitmapFontAsset.hpp"

namespace TUK
{
	/**
	 * @class BitmapFontAssetImporter
	 * @brief 파일에 저장된 비트맵 글꼴 메트릭과 글리프를 읽어들이는 기능을 제공합니다.
	 */
	class BitmapFontAssetImporter final : public AssetImporter<BitmapFontAsset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템과 연결된 비트맵 글꼴 임포터를 생성합니다.
		 * @param[in] owner 해당 임포터를 관리하는 에셋 서브시스템
		 */
		explicit BitmapFontAssetImporter(AssetSubsystem* owner) noexcept;

		/**
		 * @brief 지정한 경로의 파일에서 비트맵 글꼴 에셋을 읽어 구성합니다.
		 * @param[in] path 불러올 비트맵 글꼴 파일 경로
		 * @return 지정한 파일에서 읽어 구성한 비트맵 글꼴 에셋, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<std::unique_ptr<BitmapFontAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};

	inline BitmapFontAssetImporter::BitmapFontAssetImporter(AssetSubsystem* owner) noexcept
		: AssetImporter<BitmapFontAsset>(owner)
	{
	}
}
