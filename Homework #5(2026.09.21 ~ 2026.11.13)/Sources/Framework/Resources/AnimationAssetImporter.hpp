/**
 * @file
 * @brief 바이너리 애니메이션 파일을 읽어오는 임포터 클래스를 선언합니다.
 */

#pragma once

#include "AnimationAsset.hpp"
#include "AssetImporter.hpp"

namespace TUK
{
	/**
	 * @class AnimationAssetImporter
	 * @brief 바이너리 애니메이션 파일에서 재생에 필요한 프레임과 변환 데이터를 읽습니다.
	 */
	class AnimationAssetImporter final : public AssetImporter<AnimationAsset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템과 연결된 애니메이션 임포터를 생성합니다.
		 * @param[in,out] owner 임포터를 관리하는 에셋 서브시스템
		 */
		explicit AnimationAssetImporter(AssetSubsystem* owner) noexcept;

		/**
		 * @brief 지정한 경로의 바이너리 애니메이션 파일을 읽어 에셋을 생성합니다.
		 * @param[in] path 읽어올 애니메이션 파일 경로
		 * @return 생성된 애니메이션 에셋, 실패 시 오류 문자열
		 */
		[[nodiscard]] std::expected<std::unique_ptr<AnimationAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};

	inline AnimationAssetImporter::AnimationAssetImporter(AssetSubsystem* owner) noexcept
		: AssetImporter<AnimationAsset>(owner)
	{
	}
}
