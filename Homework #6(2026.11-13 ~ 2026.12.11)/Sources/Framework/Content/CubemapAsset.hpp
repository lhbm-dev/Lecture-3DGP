/**
 * @file
 * @brief 스카이박스에서 샘플링할 큐브맵 텍스처 보관 및 조회 인터페이스를 선언합니다.
 */

#pragma once

#include "../Graphics/GPUTexture2D.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @class CubemapAsset
	 * @brief 스카이박스에서 샘플링할 큐브맵 텍스처 보관 및 조회 기능을 제공합니다.
	 */
	class CubemapAsset final : public Asset
	{
	public:
		/**
		 * @brief 지정한 파일 경로와 큐브맵 텍스처로 해당 에셋을 생성합니다.
		 * @param[in] path 큐브맵 에셋의 원본 파일 경로
		 * @param[in] cubeTexture 소유할 6면 큐브맵 GPU 텍스처
		 */
		explicit CubemapAsset(std::filesystem::path path, GPUTexture2D&& cubeTexture) noexcept;

		/**
		 * @brief 큐브맵의 여섯 면을 담은 GPU 텍스처를 반환합니다.
		 * @return 큐브맵 GPU 텍스처 참조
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
