#pragma once

#include "../Graphics/GPUTexture2D.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @class TextureAsset
	 * @brief 셰이더에서 샘플링할 2차원 그래픽 장치 텍스처를 보관합니다.
	 */
	class TextureAsset final : public Asset
	{
	public:
		explicit TextureAsset(std::filesystem::path path, GPUTexture2D&& gpuTexture) noexcept;

		/**
		 * @brief 텍스처를 반환합니다.
		 * @return 텍스처 참조
		 */
		[[nodiscard]] const GPUTexture2D& GetGPUTexture2D() const noexcept;

	private:
		/**
		 * @brief 셰이더에서 샘플링할 그래픽 텍스처.
		 */
		GPUTexture2D texture;
	};

	inline TextureAsset::TextureAsset(std::filesystem::path path, GPUTexture2D&& gpuTexture) noexcept
		: Asset(std::move(path))
		, texture(std::move(gpuTexture))
	{
	}

	inline const GPUTexture2D& TextureAsset::GetGPUTexture2D() const noexcept
	{
		return texture;
	}
}
