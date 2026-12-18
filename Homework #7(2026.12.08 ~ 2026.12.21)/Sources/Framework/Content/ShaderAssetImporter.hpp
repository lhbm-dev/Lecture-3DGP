/**
 * @file
 * @brief 컴파일된 셰이더 파일 로드와 입력 레이아웃·렌더링 상태 메타데이터 복원 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "AssetImporter.hpp"
#include "ShaderAsset.hpp"

namespace TUK
{
	class GPUDevice;

	/**
	 * @class ShaderAssetImporter
	 * @brief 컴파일된 셰이더 파일 로드와 입력 레이아웃·렌더링 상태 메타데이터 복원 기능을 제공합니다.
	 */
	class ShaderAssetImporter final : public AssetImporter<ShaderAsset>
	{
	public:
		using AssetImporter<ShaderAsset>::AssetImporter;

		/**
		 * @brief 지정한 경로의 파일에서 셰이더 에셋을 읽어 구성합니다.
		 * @param[in] path 불러올 셰이더 파일 경로
		 * @return 지정한 파일에서 읽어 구성한 셰이더 에셋, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<std::unique_ptr<ShaderAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};
}
