/**
 * @file
 * @brief 메시 파일의 정점과 인덱스를 읽어 GPU 메시 에셋을 생성하는 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "AssetImporter.hpp"
#include "MeshAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class MeshAssetImporter
	 * @brief 메시 파일의 정점과 인덱스를 읽어 GPU 메시 에셋을 생성하는 기능을 제공합니다.
	 */
	class MeshAssetImporter final : public AssetImporter<MeshAsset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템과 GPU 장치에 연결된 메시 임포터를 생성합니다.
		 * @param[in] owner 해당 임포터를 관리하는 에셋 서브시스템
		 * @param[in] gpuDevice 정점·인덱스 GPU 버퍼를 생성할 GPU 장치
		 */
		explicit MeshAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept;

		/**
		 * @brief 지정한 경로의 파일에서 메시 에셋을 읽어 구성합니다.
		 * @param[in] path 불러올 메시 파일 경로
		 * @return 지정한 파일에서 읽어 구성한 메시 에셋, 실패하면 오류 메시지
		 */
		[[nodiscard]] std::expected<std::unique_ptr<MeshAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		/**
		 * @brief 에셋에 필요한 그래픽 리소스를 만드는 장치.
		 */
		const GPUDevice& device;
	};

	inline MeshAssetImporter::MeshAssetImporter(AssetSubsystem* owner, const GPUDevice& gpuDevice) noexcept
		: AssetImporter<MeshAsset>(owner)
		, device(gpuDevice)
	{
	}
}
