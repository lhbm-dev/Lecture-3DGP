/**
 * @file
 * @brief 모델 에셋을 파일에서 읽고 GPU 파트를 구성하는 `ModelAssetLoader` 클래스를 선언합니다.
 */

#pragma once

#include <expected>
#include <filesystem>
#include <memory>
#include <span>
#include <string>

#include <directxtk12/VertexTypes.h>

#include "../Core/Common.hpp"

#include "../Graphics/GPUMesh.hpp"

#include "AssetLoader.hpp"
#include "ModelAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class ModelAssetLoader
	 * @brief 모델 파일을 읽어 노드 계층과 렌더링 구성을 구성합니다.
	 */
	class ModelAssetLoader final : public AssetLoader
	{
	public:
		/**
		 * @brief 해당 로더가 처리하는 대상 에셋 타입을 정의합니다.
		 */
		using AssetType = ModelAsset;

		/**
		 * @brief 그래픽 장치와 에셋 서브시스템 참조로 모델 로더를 초기화합니다.
		 * @param[in] device GPU 메시 생성에 사용할 그래픽 장치
		 * @param[in,out] assets 종속 머티리얼을 읽어들일 에셋 서브시스템
		 */
		ModelAssetLoader(const GPUDevice& device, AssetSubsystem& assets) noexcept;
		~ModelAssetLoader() noexcept override = default;

		/**
		 * @brief 지정한 모델 바이너리 파일을 읽어 `ModelAsset`을 생성합니다.
		 * @param[in] path 읽어들일 모델 파일 경로
		 * @return 성공 시 생성된 모델 에셋 소유 포인터, 실패 시 오류 메시지
		 */
		[[nodiscard]] std::expected<std::unique_ptr<Asset>, std::string> Load(
			const std::filesystem::path& path) const override;

	private:
		/**
		 * @brief GPU 버퍼 생성에 사용하는 그래픽 장치 참조.
		 */
		const GPUDevice& device;

		/**
		 * @brief 종속 에셋 로드에 사용하는 에셋 서브시스템 참조.
		 */
		AssetSubsystem& assets;
	};
}
