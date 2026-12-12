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
		 * @brief `ModelAssetLoader` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] device 장치
		 * @param assets 에셋 목록
		 */
		ModelAssetLoader(const GPUDevice& device, AssetSubsystem& assets) noexcept;
		~ModelAssetLoader() noexcept override = default;

		/**
		 * @brief `ModelAssetLoader`를 로드합니다.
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
	};
}
