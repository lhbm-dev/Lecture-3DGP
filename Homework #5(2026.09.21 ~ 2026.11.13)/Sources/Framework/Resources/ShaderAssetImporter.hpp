/**
 * @file
 * @brief 컴파일된 셰이더 파일을 읽어오는 임포터 클래스를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "AssetImporter.hpp"
#include "ShaderAsset.hpp"

namespace TUK
{
	class GPUDevice;

	/**
	 * @class ShaderAssetImporter
	 * @brief 컴파일된 셰이더를 읽고 입력 레이아웃 및 렌더링 상태 메타데이터를 복원합니다.
	 */
	class ShaderAssetImporter final : public AssetImporter<ShaderAsset>
	{
	public:
		using AssetImporter<ShaderAsset>::AssetImporter;

		/**
		 * @brief 지정한 경로의 컴파일된 셰이더 파일을 읽어 에셋을 생성합니다.
		 * @param[in] path 읽어올 셰이더 파일 경로
		 * @return 생성된 셰이더 에셋, 실패 시 오류 문자열
		 */
		[[nodiscard]] std::expected<std::unique_ptr<ShaderAsset>, std::string> Import(
			const std::filesystem::path& path) const override;
	};
}
