#pragma once

#include <wrl/client.h>

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class GPUShader
	 * @brief 파이프라인 생성에 필요한 컴파일된 다이렉트3디 12 셰이더 바이트코드를 보관합니다.
	 */
	class GPUShader
	{
	public:
		/**
		 * @brief `GPUShader` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param dxcBlob `dxcBlob`
		 */
		explicit GPUShader(Microsoft::WRL::ComPtr<IDxcBlob> dxcBlob) noexcept;

		GPUShader(const GPUShader&) = delete;
		GPUShader& operator=(const GPUShader&) = delete;

		GPUShader(GPUShader&&) noexcept = default;
		GPUShader& operator=(GPUShader&&) noexcept = default;

		/**
		 * @brief DXC 바이너리 데이터를 반환합니다.
		 * @return DXC 바이너리 데이터 참조
		 */
		[[nodiscard]] IDxcBlob& GetDXCBlob() const noexcept;

		/**
		 * @brief 다이렉트3디 바이트코드를 반환합니다.
		 * @return D 3 D bytecode
		 */
		[[nodiscard]] D3D12_SHADER_BYTECODE GetD3DBytecode() const noexcept;

	private:
		/**
		 * @brief `dxcBlob`.
		 */
		Microsoft::WRL::ComPtr<IDxcBlob> dxcBlob;
	};

	inline GPUShader::GPUShader(Microsoft::WRL::ComPtr<IDxcBlob> dxcBlob) noexcept
		: dxcBlob(std::move(dxcBlob))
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
