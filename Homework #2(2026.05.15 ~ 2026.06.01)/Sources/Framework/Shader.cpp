/**
 * @file
 * @brief HLSL 셰이더 컴파일과 바이트코드 해제를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Shader.hpp"

#include <d3dcompiler.h>

#include "Logger.hpp"

namespace TUK
{
	Shader::~Shader()
	{
		Unload();
	}

	bool Shader::Load()
	{
		const std::expected<void, std::wstring> result{ Compile() };
		if (!result.has_value())
		{
			Logger::Critical(L"[Shader] Compile failed: {}", result.error());
			return false;
		}

		return true;
	}

	void Shader::Unload()
	{
		vsBlob.Reset();
		psBlob.Reset();
	}

	std::expected<void, std::wstring> Shader::Compile(std::wstring_view vsEntry, std::wstring_view psEntry)
	{
		UINT compileFlags{ 0 };
#if defined(_DEBUG)
		compileFlags = D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

		Microsoft::WRL::ComPtr<ID3DBlob> errorBlob;

		// Vertex Shader
		HRESULT hr = D3DCompileFromFile(
			path.c_str(),
			nullptr,
			nullptr,
			std::string(vsEntry.begin(), vsEntry.end()).c_str(),
			"vs_5_0",
			compileFlags,
			0,
			&vsBlob,
			&errorBlob);

		if (FAILED(hr))
		{
			if (errorBlob)
			{
				const char*       errorChars{ static_cast<const char*>(errorBlob->GetBufferPointer()) };
				const std::string errorText(errorChars, errorBlob->GetBufferSize());
				return std::unexpected<std::wstring>(std::wstring(errorText.begin(), errorText.end()));
			}

			return std::unexpected<std::wstring>(L"Failed to compile Vertex Shader: " + path);
		}

		// Pixel Shader
		hr = D3DCompileFromFile(
			path.c_str(),
			nullptr,
			nullptr,
			std::string(psEntry.begin(), psEntry.end()).c_str(),
			"ps_5_0",
			compileFlags,
			0,
			&psBlob,
			&errorBlob);

		if (FAILED(hr))
		{
			if (errorBlob)
			{
				const char*       errorChars{ static_cast<const char*>(errorBlob->GetBufferPointer()) };
				const std::string errorText(errorChars, errorBlob->GetBufferSize());
				return std::unexpected<std::wstring>(std::wstring(errorText.begin(), errorText.end()));
			}

			return std::unexpected<std::wstring>(L"Failed to compile Pixel Shader: " + path);
		}

		return {};
	}

	ID3DBlob* Shader::GetVSBlob() const noexcept
	{
		return vsBlob.Get();
	}

	ID3DBlob* Shader::GetPSBlob() const noexcept
	{
		return psBlob.Get();
	}
}
