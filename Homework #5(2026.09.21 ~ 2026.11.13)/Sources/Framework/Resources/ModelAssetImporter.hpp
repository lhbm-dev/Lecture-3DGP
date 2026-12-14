/**
 * @file
 * @brief 모델 파일을 읽어 계층과 하위 에셋을 복원하는 임포터 클래스를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "AssetImporter.hpp"
#include "ModelAsset.hpp"

namespace TUK
{
	/**
	 * @class ModelAssetImporter
	 * @brief 모델 계층을 복원하고 각 노드의 메시 및 머티리얼 경로를 해석합니다.
	 */
	class ModelAssetImporter final : public AssetImporter<ModelAsset>
	{
	public:
		using AssetImporter<ModelAsset>::AssetImporter;

		/**
		 * @brief 지정한 경로의 모델 파일을 읽어 에셋을 생성합니다.
		 * @param[in] path 읽어올 모델 파일 경로
		 * @return 생성된 모델 에셋, 실패 시 오류 문자열
		 */
		[[nodiscard]] std::expected<std::unique_ptr<ModelAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};
}
