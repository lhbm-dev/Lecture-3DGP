/**
 * @file
 * @brief 렌더 타깃에 연결되는 텍스처, 디스크립터 핸들 및 포맷의 형식을 선언합니다.
 */

#pragma once

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

namespace TUK
{
	class GPUTexture2D;

	/**
	 * @struct GPUTargetCreateInfo
	 * @brief 렌더 타깃에 연결되는 텍스처와 디스크립터 핸들 및 포맷을 정의합니다.
	 */
	struct GPUTargetCreateInfo final
	{
		/**
		 * @brief 해당 뷰의 렌더링 대상 텍스처.
		 */
		const GPUTexture2D* texture = nullptr;

		/**
		 * @brief 렌더 타깃 뷰 핸들.
		 */
		D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle{};

		/**
		 * @brief 깊이 스텐실 뷰 핸들.
		 */
		D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle{};

		/**
		 * @brief 렌더 타깃의 DXGI 픽셀 형식.
		 */
		DXGI_FORMAT format = DXGI_FORMAT_UNKNOWN;
	};

	/**
	 * @class GPUTarget
	 * @brief 명령 버퍼가 바인딩할 렌더 타깃 및 깊이 뷰를 제공합니다.
	 */
	class GPUTarget
	{
	public:
		/**
		 * @brief 깊이 버퍼의 기본 픽셀 형식.
		 */
		static constexpr DXGI_FORMAT DEPTH_FORMAT = DXGI_FORMAT_D32_FLOAT;

		/**
		 * @brief 깊이 버퍼 초기화에 사용하는 기본 깊이 값.
		 */
		static constexpr F32 DEPTH_CLEAR_VALUE = 1.0f;

		/**
		 * @brief 지정한 생성 정보로 그리기 결과가 저장될 색상·깊이 대상을 구성합니다.
		 * @param[in] createInfo 그리기 결과가 저장될 색상·깊이 대상을 정할 생성 정보
		 */
		explicit GPUTarget(const GPUTargetCreateInfo& createInfo) noexcept;

		GPUTarget(const GPUTarget&) = delete;
		GPUTarget& operator=(const GPUTarget&) = delete;

		GPUTarget(GPUTarget&&) = delete;
		GPUTarget& operator=(GPUTarget&&) = delete;

		/**
		 * @brief 렌더링 대상 백 버퍼의 2차원 텍스처를 반환합니다.
		 * @return 렌더링 대상 2차원 GPU 텍스처 참조
		 */
		[[nodiscard]] const GPUTexture2D& GetGPUTexture2D() const noexcept;

		/**
		 * @brief 출력 병합기에 바인딩할 Direct3D 12 렌더 타깃 뷰 핸들을 반환합니다.
		 * @return Direct3D 12 렌더 타깃 뷰 CPU 디스크립터 핸들
		 */
		[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE GetD3DRTVHandle() const noexcept;

		/**
		 * @brief 출력 병합기에 바인딩할 Direct3D 12 깊이·스텐실 뷰 핸들을 반환합니다.
		 * @return Direct3D 12 깊이·스텐실 뷰 CPU 디스크립터 핸들
		 */
		[[nodiscard]] D3D12_CPU_DESCRIPTOR_HANDLE GetD3DDSVHandle() const noexcept;

		/**
		 * @brief 해당 렌더 타깃의 DXGI 픽셀 형식을 반환합니다.
		 * @return 렌더 타깃의 DXGI 픽셀 형식
		 */
		[[nodiscard]] DXGI_FORMAT GetDXGIFormat() const noexcept;

	private:
		/**
		 * @brief 해당 뷰의 렌더링 대상 텍스처.
		 */
		const GPUTexture2D* texture;

		/**
		 * @brief 렌더 타깃 뷰 핸들.
		 */
		D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle;

		/**
		 * @brief 깊이 스텐실 뷰 핸들.
		 */
		D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle;

		/**
		 * @brief 렌더 타깃의 DXGI 픽셀 형식.
		 */
		DXGI_FORMAT format;
	};

	inline GPUTarget::GPUTarget(const GPUTargetCreateInfo& createInfo) noexcept
		: texture(createInfo.texture)
		, rtvHandle(createInfo.rtvHandle)
		, dsvHandle(createInfo.dsvHandle)
		, format(createInfo.format)
	{
		ASSERT_FMT(this->texture, "texture가 nullptr입니다.");
	}

	inline const GPUTexture2D& GPUTarget::GetGPUTexture2D() const noexcept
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
