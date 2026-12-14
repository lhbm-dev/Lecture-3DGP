/**
 * @file
 * @brief 2차원 텍스처용 Direct3D 12 리소스 보관 인터페이스를 선언합니다.
 */

#pragma once

#include "GPUResource.hpp"

namespace TUK
{
	/**
	 * @class GPUTexture2D
	 * @brief 2차원 텍스처용 Direct3D 12 리소스 보관 기능을 제공합니다.
	 */
	class GPUTexture2D : public GPUResource
	{
	public:
		explicit GPUTexture2D(Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource) noexcept;

		GPUTexture2D(const GPUTexture2D&) = delete;
		GPUTexture2D& operator=(const GPUTexture2D&) = delete;

		GPUTexture2D(GPUTexture2D&&) noexcept = default;
		GPUTexture2D& operator=(GPUTexture2D&&) noexcept = default;
	};

	inline GPUTexture2D::GPUTexture2D(Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource) noexcept
		: GPUResource(std::move(d3dResource))
	{
	}
}
