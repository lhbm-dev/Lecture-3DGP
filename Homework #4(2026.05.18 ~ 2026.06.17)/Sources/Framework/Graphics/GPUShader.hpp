/**
 * @file
 * @brief 컴파일된 셰이더 바이트코드를 보관하는 `GPUShader` 클래스를 선언합니다.
 */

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
	 * @brief 파이프라인 생성에 필요한 컴파일된 Direct3D 12 셰이더 바이트코드를 보관합니다.
	 */
	class GPUShader
	{
	public:
		/**
		 * @brief HLSL 소스 파일을 지정한 대상 프로파일과 진입점으로 컴파일해 셰이더를 생성합니다.
		 * @param[in] path 컴파일할 HLSL 셰이더 파일 경로
		 * @param[in] target DXC 셰이더 대상 프로파일 문자열
		 * @param[in] entryPoint 셰이더 진입점 함수 이름
		 * @return 성공 시 컴파일된 GPU 셰이더, 실패 시 오류 메시지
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
		 * @brief DXC 컴파일 결과 블롭 참조를 반환합니다.
		 * @return DXC 컴파일 결과 블롭 참조
		 */
		[[nodiscard]] IDxcBlob& GetDXCBlob() const noexcept;

		/**
		 * @brief Direct3D 12 파이프라인 생성용 셰이더 바이트코드 구조체를 반환합니다.
		 * @return Direct3D 12 셰이더 바이트코드 구조체
		 */
		[[nodiscard]] D3D12_SHADER_BYTECODE GetD3DBytecode() const noexcept;

	private:
		/**
		 * @brief 컴파일된 DXC 블롭 포인터로 셰이더 인스턴스를 초기화합니다.
		 * @param[in] dxcBlob 컴파일된 DXC 바이트코드 블롭
		 */
		explicit GPUShader(ComPtr<IDxcBlob> dxcBlob) noexcept;

		/**
		 * @brief 컴파일된 셰이더 바이트코드를 보관하는 DXC 블롭.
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
