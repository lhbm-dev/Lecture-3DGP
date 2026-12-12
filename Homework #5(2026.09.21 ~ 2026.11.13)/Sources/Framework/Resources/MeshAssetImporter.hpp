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
		 * @brief `MeshAssetImporter` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param owner 소유자
		 * @param[in] device 장치
		 */
		explicit MeshAssetImporter(AssetSubsystem* owner, const GPUDevice& device) noexcept;

		/**
		 * @brief `MeshAssetImporter`를 가져옵니다.
		 * @param[in] path 경로
		 * @return 성공 시 결과, 실패 시 오류 값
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
