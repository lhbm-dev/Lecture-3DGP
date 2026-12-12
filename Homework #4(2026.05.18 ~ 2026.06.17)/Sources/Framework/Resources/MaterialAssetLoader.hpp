#pragma once

#include <directx/d3d12.h>

#include "AssetLoader.hpp"
#include "MaterialAsset.hpp"

#include "../Core/Common.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class MaterialAssetLoader
	 * @brief 머터리얼 파일을 읽고 연결된 렌더링 자원을 구성합니다.
	 */
	class MaterialAssetLoader final : public AssetLoader
	{
	public:
		/**
		 * @brief 해당 로더가 처리하는 대상 에셋 타입을 정의합니다.
		 */
		using AssetType = MaterialAsset;

		/**
		 * @brief `MaterialAssetLoader` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] device 장치
		 * @param assets 에셋 목록
		 * @param targetFormat 렌더 타깃 픽셀의 저장 형식
		 */
		MaterialAssetLoader(
			const GPUDevice& device,
			AssetSubsystem&  assets,
			DXGI_FORMAT      targetFormat = DXGI_FORMAT_R8G8B8A8_UNORM) noexcept;
		~MaterialAssetLoader() noexcept override = default;

		/**
		 * @brief `MaterialAssetLoader`를 로드합니다.
		 * @param[in] path 경로
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] std::expected<std::unique_ptr<Asset>, std::string> Load(
			const std::filesystem::path& path) const override;

	private:
		/**
		 * @brief 장치.
		 */
		const GPUDevice& device;

		/**
		 * @brief 에셋 목록.
		 */
		AssetSubsystem& assets;

		/**
		 * @brief 렌더 타깃 픽셀의 저장 형식.
		 */
		DXGI_FORMAT targetFormat;
	};
}
