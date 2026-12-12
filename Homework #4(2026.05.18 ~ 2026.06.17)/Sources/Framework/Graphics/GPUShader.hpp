#pragma once

#include <dxcapi.h>

#include <cassert>
#include <expected>
#include <filesystem>
#include <string>
#include <utility>

#include <wrl/client.h>

#include <directx/d3d12.h>
#include <directx/d3dx12.h>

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
		 * @brief `GPUShader`를 생성합니다.
		 * @param[in] path 경로
		 * @param target 대상
		 * @param entryPoint 항목 점
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] static std::expected<GPUShader, std::string> Create(
			const std::filesystem::path& path,
			LPCTSTR                      target,
			LPCTSTR                      entryPoint);

		~GPUShader() noexcept = default;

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
		 * @brief `GPUShader` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param dxcBlob `dxcBlob`
		 */
		explicit GPUShader(ComPtr<IDxcBlob> dxcBlob) noexcept;

		/**
		 * @brief `dxcBlob`.
		 */
		ComPtr<IDxcBlob> dxcBlob;
	};

	inline IDxcBlob& GPUShader::GetDXCBlob() const noexcept
	{
		assert(dxcBlob);
		return *dxcBlob.Get();
	}

	inline D3D12_SHADER_BYTECODE GPUShader::GetD3DBytecode() const noexcept
	{
		assert(dxcBlob);
		return CD3DX12_SHADER_BYTECODE(dxcBlob->GetBufferPointer(), dxcBlob->GetBufferSize());
	}

	inline GPUShader::GPUShader(ComPtr<IDxcBlob> dxcBlob) noexcept
		: dxcBlob(std::move(dxcBlob))
	{
	}
}
