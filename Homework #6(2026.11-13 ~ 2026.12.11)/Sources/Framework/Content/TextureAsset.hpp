/**
 * @file
 * @brief 셰이더에서 샘플링할 2차원 GPU 텍스처 보관 및 조회 인터페이스를 선언합니다.
 */

#pragma once

#include "../Graphics/GPUTexture2D.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @class TextureAsset
	 * @brief 셰이더에서 샘플링할 2차원 GPU 텍스처 보관 및 조회 기능을 제공합니다.
	 */
	class TextureAsset final : public Asset
	{
	public:
		/**
		 * @brief 지정한 원본 파일 경로와 2차원 GPU 텍스처로 해당 에셋을 생성합니다.
		 * @param[in] path 텍스처 에셋의 원본 파일 경로
		 * @param[in] gpuTexture 소유할 2차원 GPU 텍스처
		 */
		explicit TextureAsset(std::filesystem::path path, GPUTexture2D&& gpuTexture) noexcept;

		/**
		 * @brief 셰이더에서 샘플링할 2차원 GPU 텍스처를 반환합니다.
		 * @return 2차원 GPU 텍스처 참조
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
