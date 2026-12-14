/**
 * @file
 * @brief 메시 파일을 읽어 그래픽 장치 메시를 생성하는 임포터 클래스를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "AssetImporter.hpp"
#include "MeshAsset.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;

	/**
	 * @class MeshAssetImporter
	 * @brief 메시 파일의 정점과 인덱스를 읽어 그래픽 장치 메시를 생성합니다.
	 */
	class MeshAssetImporter final : public AssetImporter<MeshAsset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템 및 그래픽 장치와 연결된 메시 임포터를 생성합니다.
		 * @param[in,out] owner 임포터를 관리하는 에셋 서브시스템
		 * @param[in] device 정점·인덱스 버퍼를 생성할 그래픽 장치
		 */
		explicit MeshAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept;

		/**
		 * @brief 지정한 경로의 메시 파일을 읽어 에셋을 생성합니다.
		 * @param[in] path 읽어올 메시 파일 경로
		 * @return 생성된 메시 에셋, 실패 시 오류 문자열
		 */
		[[nodiscard]] std::expected<std::unique_ptr<MeshAsset>, std::string> Import(
			const std::filesystem::path& path) const override;

	private:
		/**
		 * @brief 장치.
		 */
		const GPUDevice& device;
	};

	inline MeshAssetImporter::MeshAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept
		: AssetImporter<MeshAsset>(owner)
		, device(device)
	{
	}
}
