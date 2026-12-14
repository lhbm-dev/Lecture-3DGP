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
		explicit CubemapAsset(std::filesystem::path path, GPUTexture2D&& cubeTexture) noexcept;

		/**
		 * @brief 큐브맵의 여섯 면을 담은 텍스처를 반환합니다.
		 * @return 텍스처 참조
		 */
		[[nodiscard]] const GPUTexture2D& GetGPUTexture2D() const noexcept;

	private:
		/**
		 * @brief 큐브맵의 여섯 면을 담은 텍스처.
		 */
		GPUTexture2D texture;
	};

	inline CubemapAsset::CubemapAsset(std::filesystem::path path, GPUTexture2D&& cubeTexture) noexcept
		: Asset(std::move(path))
		, texture(std::move(cubeTexture))
	{
	}

	inline const GPUTexture2D& CubemapAsset::GetGPUTexture2D() const noexcept
	{
		return texture;
	}
}
