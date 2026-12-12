#pragma once

#include <utility>

#include <wrl/client.h>

#include <d3d12.h>

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

namespace TUK
{
	/**
	 * @class GPUResource
	 * @brief 버퍼와 텍스처가 사용하는 다이렉트3디 12 리소스의 수명을 관리합니다.
	 */
	class GPUResource
	{
	public:
		/**
		 * @brief 해당 그래픽 자원이 사용하는 다이렉트3디 리소스를 반환합니다.
		 * @return 해당 자원의 저장 공간을 나타내는 다이렉트3디 리소스
		 */
		[[nodiscard]] ID3D12Resource& GetD3DResource() const noexcept;

	protected:
		/**
		 * @brief 지정한 다이렉트3디 리소스를 관리할 그래픽 자원을 만듭니다.
		 * @param resource 해당 그래픽 자원이 관리할 다이렉트3디 리소스
		 */
		explicit GPUResource(Microsoft::WRL::ComPtr<ID3D12Resource>&& resource) noexcept;
		~GPUResource() noexcept = default;

		GPUResource(const GPUResource&) = delete;
		GPUResource& operator=(const GPUResource&) = delete;

		GPUResource(GPUResource&&) noexcept = default;
		GPUResource& operator=(GPUResource&&) noexcept = default;

		/**
		 * @brief 다이렉트3디 리소스 포함 여부를 확인합니다.
		 * @return 다이렉트3디 리소스 연결 여부
		 */
		[[nodiscard]] bool HasD3DResource() const noexcept;

	private:
		/**
		 * @brief 그래픽 장치 메모리 자원을 나타내는 다이렉트3디 리소스.
		 */
		Microsoft::WRL::ComPtr<ID3D12Resource> d3dResource;
	};

	inline ID3D12Resource& GPUResource::GetD3DResource() const noexcept
	{
		ASSERT_FMT(d3dResource.Get(), "d3dResource가 nullptr입니다.");
		return *d3dResource.Get();
	}

	inline GPUResource::GPUResource(Microsoft::WRL::ComPtr<ID3D12Resource>&& resource) noexcept
		: d3dResource(std::move(resource))
	{
		ASSERT_FMT(this->d3dResource.Get(), "d3dResource가 nullptr입니다.");
	}

	inline bool GPUResource::HasD3DResource() const noexcept
	{
		return d3dResource.Get() != nullptr;
	}
}
