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
		 * @brief `AnimationAssetImporter` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param owner 소유자
		 */
		explicit AnimationAssetImporter(AssetSubsystem* owner) noexcept;

		/**
		 * @brief `AnimationAssetImporter`를 가져옵니다.
		 * @param[in] path 경로
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<std::unique_ptr<AnimationAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};

	inline AnimationAssetImporter::AnimationAssetImporter(AssetSubsystem* owner) noexcept
		: AssetImporter<AnimationAsset>(owner)
	{
	}
}
