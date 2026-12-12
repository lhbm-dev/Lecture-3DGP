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
		/**
		 * @brief `TextureAsset` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param path 경로
		 * @param texture 텍스처
		 */
		explicit TextureAsset(std::filesystem::path path, GPUTexture2D&& texture) noexcept;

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

	inline TextureAsset::TextureAsset(std::filesystem::path path, GPUTexture2D&& texture) noexcept
		: Asset(std::move(path))
		, texture(std::move(texture))
	{
	}

	inline const GPUTexture2D& TextureAsset::GetTexture() const noexcept
	{
		return texture;
	}
}
