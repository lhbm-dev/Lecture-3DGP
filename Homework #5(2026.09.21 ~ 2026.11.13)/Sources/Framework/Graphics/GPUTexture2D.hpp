/**
 * @file
 * @brief 2차원 그래픽 장치 텍스처 리소스 보관 래퍼를 선언합니다.
 */

#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class GPUTexture2D
	 * @brief 2차원 텍스처를 그래픽 장치 리소스로 보관합니다.
	 */
	class GPUTexture2D
	{
	public:
		/**
		 * @brief 지정한 Direct3D 12 리소스를 감싸는 2차원 텍스처 객체를 생성합니다.
		 * @param[in] d3dResource 그래픽 장치 메모리 자원을 나타내는 Direct3D 12 리소스
		 */
		explicit GPUTexture2D(Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource) noexcept;

		GPUTexture2D(const GPUTexture2D&) = delete;
		GPUTexture2D& operator=(const GPUTexture2D&) = delete;

		GPUTexture2D(GPUTexture2D&&) noexcept = default;
		GPUTexture2D& operator=(GPUTexture2D&&) noexcept = default;

		/**
		 * @brief Direct3D 12 리소스를 반환합니다.
		 * @return Direct3D 12 리소스 참조
		 */
		[[nodiscard]] ID3D12Resource& GetD3DResource() const noexcept;

	private:
		/**
		 * @brief 그래픽 장치 메모리 자원을 나타내는 Direct3D 12 리소스.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource;
	};

	inline GPUTexture2D::GPUTexture2D(Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource) noexcept
		: d3dResource(std::move(d3dResource))
	{
		ASSERT_FMT(this->d3dResource.Get(), "d3dResource가 nullptr입니다.");
	}

	inline ID3D12Resource& GPUTexture2D::GetD3DResource() const noexcept
	{
		ASSERT_FMT(d3dResource.Get(), "d3dResource가 nullptr입니다.");

		return *d3dResource.Get();
	}
}
