/**
 * @file
 * @brief HLSL 셰이더 파일을 읽어 `ShaderAsset`을 생성하는 `ShaderAssetLoader` 클래스를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "AssetLoader.hpp"
#include "ShaderAsset.hpp"

namespace TUK
{
	class GPUDevice;

	/**
	 * @class ShaderAssetLoader
	 * @brief 셰이더 에셋을 읽어 그래픽 파이프라인에서 사용할 데이터를 구성합니다.
	 */
	class ShaderAssetLoader final : public AssetLoader
	{
	public:
		/**
		 * @brief 해당 로더가 처리하는 대상 에셋 타입을 정의합니다.
		 */
		using AssetType = ShaderAsset;

		/**
		 * @brief 지정한 HLSL 파일 경로에서 셰이더를 컴파일해 `ShaderAsset`을 생성합니다.
		 * @param[in] path 읽어들일 셰이더 파일 경로
		 * @return 성공 시 생성된 셰이더 에셋 소유 포인터, 실패 시 오류 메시지
		 */
		[[nodiscard]] std::expected<std::unique_ptr<Asset>, std::string> Load(
			const std::filesystem::path& path) const override;
	};
}
