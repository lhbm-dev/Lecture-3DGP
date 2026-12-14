/**
 * @file
 * @brief 바이너리 애니메이션 파일에서 변환 클립을 읽어들이는 인터페이스를 선언합니다.
 */

#pragma once

#include "AnimationClip.hpp"
#include "AssetImporter.hpp"

namespace TUK
{
	/**
	 * @class AnimationClipImporter
	 * @brief 바이너리 애니메이션 파일에서 변환 클립을 읽어들이는 기능을 제공합니다.
	 */
	class AnimationClipImporter final : public AssetImporter<AnimationClip>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템과 연결된 애니메이션 클립 임포터를 생성합니다.
		 * @param[in] owner 해당 임포터를 관리하는 에셋 서브시스템
		 */
		explicit AnimationClipImporter(AssetSubsystem* owner) noexcept;

		/**
		 * @brief 지정한 `.tukanim` 파일에서 애니메이션 클립 에셋을 읽어 구성합니다.
		 * @param[in] path 불러올 `.tukanim` 애니메이션 파일 경로
		 * @return 지정한 파일에서 읽어 구성한 애니메이션 클립 에셋, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<std::unique_ptr<AnimationClip>, std::string> Import(
			const std::filesystem::path& path) const override;
	};

	inline AnimationClipImporter::AnimationClipImporter(AssetSubsystem* owner) noexcept
		: AssetImporter<AnimationClip>(owner)
	{
	}
}
