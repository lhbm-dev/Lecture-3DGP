/**
 * @file
 * @brief 2차원 그래픽 장치 텍스처를 보관하는 텍스처 에셋 클래스를 선언합니다.
 */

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
		 * @brief 지정한 경로와 2차원 그래픽 장치 텍스처로 텍스처 에셋을 생성합니다.
		 * @param[in] path 텍스처 에셋의 원본 파일 경로
		 * @param[in,out] texture 소유권을 이전할 2차원 그래픽 장치 텍스처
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
