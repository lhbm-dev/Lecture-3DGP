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
		 * @brief `DEPTH_FORMAT`.
		 */
		static constexpr DXGI_FORMAT DEPTH_FORMAT = DXGI_FORMAT_D32_FLOAT;

		/**
		 * @brief `GPUTarget` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] texture 텍스처
		 * @param rtvHandle 렌더 타깃 뷰 핸들
		 * @param dsvHandle 깊이 스텐실 뷰 핸들
		 * @param format 형식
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
		 * @brief 텍스처를 반환합니다.
		 * @return 텍스처 참조
		 */
		[[nodiscard]] const GPUTexture& GetTexture() const noexcept;

		/**
		 * @brief 다이렉트3디 렌더 타깃 뷰 핸들을 반환합니다.
		 * @return 다이렉트3디 렌더 타깃 뷰 핸들
		 */
		[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE GetD3DRTVHandle() const noexcept;

		/**
		 * @brief 다이렉트3디 깊이·스텐실 뷰 핸들을 반환합니다.
		 * @return 다이렉트3디 깊이·스텐실 뷰 핸들
		 */
		[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE GetD3DDSVHandle() const noexcept;

		/**
		 * @brief 디엑스지아이 형식을 반환합니다.
		 * @return 디엑스지아이 형식
		 */
		[[nodiscard]] DXGI_FORMAT GetDXGIFormat() const noexcept;

	private:
		/**
		 * @brief 텍스처.
		 */
		const GPUTexture* texture;

		/**
		 * @brief 렌더 타깃 뷰 핸들.
		 */
		D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle;

		/**
		 * @brief 깊이 스텐실 뷰 핸들.
		 */
		D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle;

		/**
		 * @brief 형식.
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
