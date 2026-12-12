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
		 * @brief `MaterialAssetImporter` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param owner 소유자
		 * @param[in] device 장치
		 */
		explicit MaterialAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept;

		/**
		 * @brief `MaterialAssetImporter`를 가져옵니다.
		 * @param[in] path 경로
		 * @return 성공 시 결과, 실패 시 오류 값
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
