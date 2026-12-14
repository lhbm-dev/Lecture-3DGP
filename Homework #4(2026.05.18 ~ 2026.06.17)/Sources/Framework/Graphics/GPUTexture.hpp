/**
 * @file
 * @brief 그래픽 장치 텍스처 자원을 래핑하는 `GPUTexture` 클래스를 선언합니다.
 */

#pragma once

#include <utility>

#include <wrl/client.h>

#include <directx/d3d12.h>

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class GPUTexture
	 * @brief 그래픽 장치 텍스처 자원과 접근 정보를 보관합니다.
	 */
	class GPUTexture
	{
	public:
		/**
		 * @brief Direct3D 12 리소스 포인터로 텍스처 인스턴스를 초기화합니다.
		 * @param[in] d3dResource 그래픽 장치 텍스처 자원을 나타내는 Direct3D 12 리소스
		 */
		explicit GPUTexture(ComPtr<ID3D12Resource> d3dResource) noexcept;
		~GPUTexture() noexcept = default;

		GPUTexture(const GPUTexture&) = delete;
		GPUTexture& operator=(const GPUTexture&) = delete;

		GPUTexture(GPUTexture&&) noexcept = default;
		GPUTexture& operator=(GPUTexture&&) noexcept = default;

		/**
		 * @brief Direct3D 12 리소스 참조를 반환합니다.
		 * @return Direct3D 12 리소스 참조
		 */
		[[nodiscard]] ID3D12Resource& GetD3DResource() const noexcept;

	private:
		/**
		 * @brief 그래픽 장치 메모리 자원을 나타내는 Direct3D 12 리소스.
		 */
		ComPtr<ID3D12Resource> d3dResource;
	};

	inline GPUTexture::GPUTexture(ComPtr<ID3D12Resource> d3dResource) noexcept
		: d3dResource(std::move(d3dResource))
	{
	}

	inline ID3D12Resource& GPUTexture::GetD3DResource() const noexcept
	{
		return *d3dResource.Get();
	}
}
