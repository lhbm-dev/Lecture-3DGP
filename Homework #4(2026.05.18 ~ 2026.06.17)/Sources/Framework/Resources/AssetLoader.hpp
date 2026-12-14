/**
 * @file
 * @brief 파일에서 에셋을 읽어들이는 `AssetLoader` 추상 인터페이스를 선언합니다.
 */

#pragma once

#include <expected>
#include <filesystem>
#include <memory>
#include <string>

#include "Asset.hpp"

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class AssetLoader
	 * @brief 파일을 런타임 에셋으로 읽는 로더의 공통 계약을 제공합니다.
	 */
	class AssetLoader
	{
	public:
		virtual ~AssetLoader() noexcept = default;

		AssetLoader(const AssetLoader&) noexcept = delete;
		AssetLoader& operator=(const AssetLoader&) noexcept = delete;

		AssetLoader(AssetLoader&&) noexcept = delete;
		AssetLoader& operator=(AssetLoader&&) noexcept = delete;

		/**
		 * @brief 지정한 파일 경로에서 에셋을 읽어 생성합니다.
		 * @param[in] path 읽어들일 에셋 파일 경로
		 * @return 성공 시 생성된 에셋 소유 포인터, 실패 시 오류 메시지
		 */
		[[nodiscard]] virtual std::expected<std::unique_ptr<Asset>, std::string> Load(
			const std::filesystem::path& path) const = 0;

	protected:
		AssetLoader() noexcept = default;
	};
}
