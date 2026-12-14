/**
 * @file
 * @brief 스카이박스 렌더링에 사용하는 큐브맵 에셋 클래스를 선언합니다.
 */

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
		 * @brief 지정한 경로와 그래픽 장치 큐브맵 텍스처로 큐브맵 에셋을 생성합니다.
		 * @param[in] path 큐브맵 에셋의 원본 파일 경로
		 * @param[in,out] texture 소유권을 이전할 6면 큐브맵 그래픽 장치 텍스처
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
