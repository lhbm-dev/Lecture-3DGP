/**
 * @file
 * @brief 머티리얼 에셋을 파일에서 읽고 GPU 파이프라인을 구성하는 `MaterialAssetLoader` 클래스를 선언합니다.
 */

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
	 * @brief 머티리얼 파일을 읽고 연결된 그래픽 파이프라인 자원을 구성합니다.
	 */
	class MaterialAssetLoader final : public AssetLoader
	{
	public:
		/**
		 * @brief 해당 로더가 처리하는 대상 에셋 타입을 정의합니다.
		 */
		using AssetType = MaterialAsset;

		/**
		 * @brief 그래픽 장치, 에셋 서브시스템과 대상 픽셀 형식으로 로더를 초기화합니다.
		 * @param[in] device 파이프라인 상태 생성에 사용할 그래픽 장치
		 * @param[in,out] assets 종속 셰이더를 읽어들일 에셋 서브시스템
		 * @param[in] targetFormat 렌더 타깃 픽셀의 DXGI 형식
		 */
		MaterialAssetLoader(
			const GPUDevice& device,
			AssetSubsystem&  assets,
			DXGI_FORMAT      targetFormat = DXGI_FORMAT_R8G8B8A8_UNORM) noexcept;
		~MaterialAssetLoader() noexcept override = default;

		/**
		 * @brief 지정한 머티리얼 바이너리 파일을 읽어 `MaterialAsset`을 생성합니다.
		 * @param[in] path 읽어들일 머티리얼 파일 경로
		 * @return 성공 시 생성된 머티리얼 에셋 소유 포인터, 실패 시 오류 메시지
		 */
		[[nodiscard]] std::expected<std::unique_ptr<Asset>, std::string> Load(
			const std::filesystem::path& path) const override;

	private:
		/**
		 * @brief 파이프라인 상태 생성에 사용하는 그래픽 장치 참조.
		 */
		const GPUDevice& device;

		/**
		 * @brief 셰이더 에셋 로드에 사용하는 에셋 서브시스템 참조.
		 */
		AssetSubsystem& assets;

		/**
		 * @brief 렌더 타깃 픽셀의 DXGI 형식.
		 */
		DXGI_FORMAT targetFormat;
	};
}
