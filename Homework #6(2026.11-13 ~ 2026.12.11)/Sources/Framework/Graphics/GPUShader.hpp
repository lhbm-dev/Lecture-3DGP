/**
 * @file
 * @brief 파이프라인 생성에 필요한 컴파일된 Direct3D 12 셰이더 바이트코드 보관 및 조회 인터페이스를 선언합니다.
 */

#pragma once

#include <wrl/client.h>

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

namespace TUK
{
	/**
	 * @class GPUShader
	 * @brief 파이프라인 생성에 필요한 컴파일된 Direct3D 12 셰이더 바이트코드 보관 및 조회 기능을 제공합니다.
	 */
	class GPUShader
	{
	public:
		/**
		 * @brief 지정한 DXC 바이트코드 블롭으로 해당 셰이더 객체를 생성합니다.
		 * @param[in] blob 컴파일된 셰이더 바이트코드를 담은 DXC 블롭
		 */
		explicit GPUShader(Microsoft::WRL::ComPtr<IDxcBlob> blob) noexcept;

		GPUShader(const GPUShader&) = delete;
		GPUShader& operator=(const GPUShader&) = delete;

		GPUShader(GPUShader&&) noexcept = default;
		GPUShader& operator=(GPUShader&&) noexcept = default;

		/**
		 * @brief 컴파일된 셰이더 바이트코드를 담은 DXC 블롭을 반환합니다.
		 * @return 컴파일된 셰이더 DXC 블롭 참조
		 */
		[[nodiscard]] IDxcBlob& GetDXCBlob() const noexcept;

		/**
		 * @brief 파이프라인 상태 생성에 전달할 Direct3D 12 셰이더 바이트코드 구조체를 반환합니다.
		 * @return Direct3D 12 셰이더 바이트코드 구조체
		 */
		[[nodiscard]] D3D12_SHADER_BYTECODE GetD3DBytecode() const noexcept;

	private:
		/**
		 * @brief 컴파일된 셰이더 바이트코드를 보관하는 DXC 블롭.
		 */
		Microsoft::WRL::ComPtr<IDxcBlob> dxcBlob;
	};

	inline GPUShader::GPUShader(Microsoft::WRL::ComPtr<IDxcBlob> blob) noexcept
		: dxcBlob(std::move(blob))
	{
		ASSERT_FMT(this->dxcBlob.Get(), "dxcBlob이 nullptr입니다.");
	}

	inline IDxcBlob& GPUShader::GetDXCBlob() const noexcept
	{
		ASSERT_FMT(dxcBlob.Get(), "dxcBlob이 nullptr입니다.");

		return *dxcBlob.Get();
	}

	inline D3D12_SHADER_BYTECODE GPUShader::GetD3DBytecode() const noexcept
	{
		ASSERT_FMT(dxcBlob.Get(), "dxcBlob이 nullptr입니다.");

		return CD3DX12_SHADER_BYTECODE(dxcBlob->GetBufferPointer(), dxcBlob->GetBufferSize());
	}
}
