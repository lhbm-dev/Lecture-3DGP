/**
 * @file
 * @brief 렌더 타깃 텍스처와 뷰 핸들을 묶는 `GPUTarget` 클래스를 선언합니다.
 */

#pragma once

#include <directx/d3d12.h>

namespace TUK
{
	class GPUTexture;

	/**
	 * @class GPUTarget
	 * @brief 명령 버퍼가 바인딩할 렌더 타깃 및 깊이 뷰를 제공합니다.
	 */
	class GPUTarget
	{
	public:
		/**
		 * @brief 기본 깊이·스텐실 버퍼 DXGI 형식.
		 */
		static constexpr DXGI_FORMAT DEPTH_FORMAT = DXGI_FORMAT_D32_FLOAT;

		/**
		 * @brief 대상 텍스처와 렌더 타깃·깊이 뷰 핸들로 인스턴스를 초기화합니다.
		 * @param[in] texture 출력 대상 텍스처
		 * @param[in] rtvHandle 렌더 타깃 뷰 CPU 서술자 핸들
		 * @param[in] dsvHandle 깊이·스텐실 뷰 CPU 서술자 핸들
		 * @param[in] format 렌더 타깃의 DXGI 픽셀 형식
		 */
		GPUTarget(
			const GPUTexture&           texture,
			D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle,
			D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle,
			DXGI_FORMAT                 format) noexcept;
		~GPUTarget() noexcept = default;

		GPUTarget(const GPUTarget&) = delete;
		GPUTarget& operator=(const GPUTarget&) = delete;

		GPUTarget(GPUTarget&&) = delete;
		GPUTarget& operator=(GPUTarget&&) = delete;

		/**
		 * @brief 대상 텍스처 참조를 반환합니다.
		 * @return 텍스처 참조
		 */
		[[nodiscard]] const GPUTexture& GetTexture() const noexcept;

		/**
		 * @brief Direct3D 12 렌더 타깃 뷰 핸들을 반환합니다.
		 * @return Direct3D 12 렌더 타깃 뷰 핸들
		 */
		[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE GetD3DRTVHandle() const noexcept;

		/**
		 * @brief Direct3D 12 깊이·스텐실 뷰 핸들을 반환합니다.
		 * @return Direct3D 12 깊이·스텐실 뷰 핸들
		 */
		[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE GetD3DDSVHandle() const noexcept;

		/**
		 * @brief 렌더 타깃의 DXGI 픽셀 형식을 반환합니다.
		 * @return DXGI 픽셀 형식
		 */
		[[nodiscard]] DXGI_FORMAT GetDXGIFormat() const noexcept;

	private:
		/**
		 * @brief 출력 대상 텍스처 포인터.
		 */
		const GPUTexture* texture;

		/**
		 * @brief 렌더 타깃 뷰 CPU 서술자 핸들.
		 */
		D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle;

		/**
		 * @brief 깊이·스텐실 뷰 CPU 서술자 핸들.
		 */
		D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle;

		/**
		 * @brief 렌더 타깃의 DXGI 픽셀 형식.
		 */
		DXGI_FORMAT format;
	};

	inline GPUTarget::GPUTarget(
		const GPUTexture&           texture,
		D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle,
		D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle,
		DXGI_FORMAT                 format) noexcept
		: texture(&texture)
		, rtvHandle(rtvHandle)
		, dsvHandle(dsvHandle)
		, format(format)
	{
	}

	inline const GPUTexture& GPUTarget::GetTexture() const noexcept
	{
		return *texture;
	}

	inline D3D12_CPU_DESCRIPTOR_HANDLE GPUTarget::GetD3DRTVHandle() const noexcept
	{
		return rtvHandle;
	}

	inline D3D12_CPU_DESCRIPTOR_HANDLE GPUTarget::GetD3DDSVHandle() const noexcept
	{
		return dsvHandle;
	}

	inline DXGI_FORMAT GPUTarget::GetDXGIFormat() const noexcept
	{
		return format;
	}
}
