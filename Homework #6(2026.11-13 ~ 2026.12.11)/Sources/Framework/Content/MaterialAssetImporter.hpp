/**
 * @file
 * @brief 머티리얼의 셰이더와 텍스처 참조를 해석하고 그래픽 파이프라인을 구성하는 인터페이스를 선언합니다.
 */

#pragma once

#include <dxgi.h>

#include "../Core/Types.hpp"

#include "AssetImporter.hpp"
#include "MaterialAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class MaterialAssetImporter
	 * @brief 머티리얼의 셰이더와 텍스처 참조를 해석하고 그래픽 파이프라인을 구성하는 기능을 제공합니다.
	 */
	class MaterialAssetImporter final : public AssetImporter<MaterialAsset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템과 GPU 장치에 연결된 머티리얼 임포터를 생성합니다.
		 * @param[in] owner 해당 임포터를 관리하는 에셋 서브시스템
		 * @param[in] gpuDevice 그래픽 파이프라인을 생성할 GPU 장치
		 */
		explicit MaterialAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept;

		/**
		 * @brief 지정한 경로의 파일에서 머티리얼 에셋을 읽어 구성합니다.
		 * @param[in] path 불러올 머티리얼 파일 경로
		 * @return 지정한 파일에서 읽어 구성한 머티리얼 에셋, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<std::unique_ptr<MaterialAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		/**
		 * @brief 에셋에 필요한 그래픽 리소스를 만드는 장치.
		 */
		const GPUDevice& device;

		/**
		 * @brief 렌더 타깃 픽셀의 저장 형식.
		 */
		DXGI_FORMAT targetFormat;
	};

	inline MaterialAssetImporter::MaterialAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept
		: AssetImporter<MaterialAsset>(owner)
		, device(gpuDevice)
		, targetFormat(DXGI_FORMAT_R8G8B8A8_UNORM)
	{
	}
}
