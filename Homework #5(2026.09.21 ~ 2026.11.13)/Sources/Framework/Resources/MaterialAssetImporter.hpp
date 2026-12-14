/**
 * @file
 * @brief 머티리얼 파일을 읽고 파이프라인 상태를 구성하는 임포터 클래스를 선언합니다.
 */

#pragma once

#include <dxgi.h>

#include "../Core/Common.hpp"

#include "AssetImporter.hpp"
#include "MaterialAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class MaterialAssetImporter
	 * @brief 머티리얼의 셰이더와 텍스처 참조를 해석하고 그래픽 파이프라인을 준비합니다.
	 */
	class MaterialAssetImporter final : public AssetImporter<MaterialAsset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템 및 그래픽 장치와 연결된 머티리얼 임포터를 생성합니다.
		 * @param[in,out] owner 임포터를 관리하는 에셋 서브시스템
		 * @param[in] device 그래픽 파이프라인을 생성할 그래픽 장치
		 */
		explicit MaterialAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept;

		/**
		 * @brief 지정한 경로의 머티리얼 파일을 읽어 에셋을 생성합니다.
		 * @param[in] path 읽어올 머티리얼 파일 경로
		 * @return 생성된 머티리얼 에셋, 실패 시 오류 문자열
		 */
		[[nodiscard]] std::expected<std::unique_ptr<MaterialAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		/**
		 * @brief 장치.
		 */
		const GPUDevice& device;

		/**
		 * @brief 렌더 타깃 픽셀의 저장 형식.
		 */
		DXGI_FORMAT targetFormat;
	};

	inline MaterialAssetImporter::MaterialAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept
		: AssetImporter<MaterialAsset>(owner)
		, device(device)
		, targetFormat(DXGI_FORMAT_R8G8B8A8_UNORM)
	{
	}
}
