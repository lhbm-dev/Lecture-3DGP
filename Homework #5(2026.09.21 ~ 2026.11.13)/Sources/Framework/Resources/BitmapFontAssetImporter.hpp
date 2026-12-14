/**
 * @file
 * @brief 비트맵 글꼴 파일을 읽어오는 임포터 클래스를 선언합니다.
 */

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
		 * @brief 지정한 에셋 서브시스템과 연결된 비트맵 글꼴 임포터를 생성합니다.
		 * @param[in,out] owner 임포터를 관리하는 에셋 서브시스템
		 */
		explicit BitmapFontAssetImporter(AssetSubsystem* owner) noexcept;

		/**
		 * @brief 지정한 경로의 비트맵 글꼴 파일을 읽어 에셋을 생성합니다.
		 * @param[in] path 읽어올 비트맵 글꼴 파일 경로
		 * @return 생성된 비트맵 글꼴 에셋, 실패 시 오류 문자열
		 */
		[[nodiscard]] std::expected<std::unique_ptr<BitmapFontAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};

	inline BitmapFontAssetImporter::BitmapFontAssetImporter(AssetSubsystem* owner) noexcept
		: AssetImporter<BitmapFontAsset>(owner)
	{
	}
}
