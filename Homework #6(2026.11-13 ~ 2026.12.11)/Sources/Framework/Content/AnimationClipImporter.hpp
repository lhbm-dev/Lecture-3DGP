#pragma once

#include "AnimationClip.hpp"
#include "AssetImporter.hpp"

namespace TUK
{
	/**
	 * @class AnimationClipImporter
	 * @brief 바이너리 애니메이션 파일에서 재생에 필요한 프레임과 변환 데이터를 읽습니다.
	 */
	class AnimationClipImporter final : public AssetImporter<AnimationClip>
	{
	public:
		explicit AnimationClipImporter(AssetSubsystem* owner) noexcept;

		/**
		 * @brief 기존 .tukanim 파일에서 변환 클립을 읽습니다.
		 * @param[in] path 경로
		 * @return 지정한 파일에서 읽어 구성한 애니메이션 에셋, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<std::unique_ptr<AnimationClip>, std::string> Import(
			const std::filesystem::path& path) const override;
	};

	inline AnimationClipImporter::AnimationClipImporter(AssetSubsystem* owner) noexcept
		: AssetImporter<AnimationClip>(owner)
	{
	}
}
