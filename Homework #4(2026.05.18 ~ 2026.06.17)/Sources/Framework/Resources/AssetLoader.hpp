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
		 * @brief `AssetLoader`를 로드합니다.
		 * @param[in] path 경로
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] virtual std::expected<std::unique_ptr<Asset>, std::string> Load(
			const std::filesystem::path& path) const = 0;

	protected:
		AssetLoader() noexcept = default;
	};
}
