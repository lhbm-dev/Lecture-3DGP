#pragma once

#include "../Graphics/GPUTexture2D.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @class CubemapAsset
	 * @brief 스카이박스에서 샘플링할 큐브맵 텍스처를 보관합니다.
	 */
	class CubemapAsset final : public Asset
	{
	public:
		/**
		 * @brief `CubemapAsset` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param path 경로
		 * @param texture 텍스처
		 */
		explicit CubemapAsset(std::filesystem::path path, GPUTexture2D&& texture) noexcept;

		/**
		 * @brief 텍스처를 반환합니다.
		 * @return 텍스처 참조
		 */
		[[nodiscard]] const GPUTexture2D& GetTexture() const noexcept;

	private:
		/**
		 * @brief 텍스처.
		 */
		GPUTexture2D texture;
	};

	inline CubemapAsset::CubemapAsset(std::filesystem::path path, GPUTexture2D&& texture) noexcept
		: Asset(std::move(path))
		, texture(std::move(texture))
	{
	}

	inline const GPUTexture2D& CubemapAsset::GetTexture() const noexcept
	{
		return texture;
	}
}
