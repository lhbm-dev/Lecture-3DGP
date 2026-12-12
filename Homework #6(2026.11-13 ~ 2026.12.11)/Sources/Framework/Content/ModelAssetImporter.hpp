#pragma once

#include "../Core/Types.hpp"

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
		 * @brief 지정한 경로의 파일에서 모델 에셋을 읽어 구성합니다.
		 * @param[in] path 불러올 모델 파일 경로
		 * @return 지정한 파일에서 읽어 구성한 모델 에셋, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<std::unique_ptr<ModelAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};
}
