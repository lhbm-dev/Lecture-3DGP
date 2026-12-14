/**
 * @file
 * @brief 컴파일된 셰이더와 파이프라인을 구성하는 데 필요한 메타데이터를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Graphics/GPUShader.hpp"
#include "../Graphics/GPUTarget.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @class ShaderAsset
	 * @brief 컴파일된 셰이더와 파이프라인을 구성하는 데 필요한 메타데이터를 제공합니다.
	 */
	class ShaderAsset final : public Asset
	{
	public:
		/**
		 * @brief 지정한 파일 경로와 컴파일된 GPU 셰이더로 해당 셰이더 에셋을 생성합니다.
		 * @param[in] path 셰이더 에셋의 원본 파일 경로
		 * @param[in] compiledShader 소유할 컴파일된 GPU 셰이더
		 */
		explicit ShaderAsset(std::filesystem::path path, GPUShader&& compiledShader) noexcept;

		/**
		 * @brief 컴파일된 GPU 셰이더를 반환합니다.
		 * @return 컴파일된 GPU 셰이더 참조
		 */
		[[nodiscard]] const GPUShader& GetGPUShader() const noexcept;

		/**
		 * @brief 셰이더가 요구하는 정점 입력 레이아웃 요소 목록을 반환합니다.
		 * @return 셰이더의 정점 입력 요소 목록
		 */
		[[nodiscard]] std::span<const D3D12_INPUT_ELEMENT_DESC> GetInputElements() const noexcept;

		/**
		 * @brief 셰이더가 요구하는 정점 입력 레이아웃 요소 목록을 설정합니다.
		 * @param[in] value 새로 설정할 정점 입력 레이아웃 요소 목록
		 */
		void SetInputElements(std::vector<D3D12_INPUT_ELEMENT_DESC>&& value) noexcept;

		/**
		 * @brief 해당 셰이더의 기본 래스터라이저 상태를 반환합니다.
		 * @return Direct3D 12 래스터라이저 상태 참조
		 */
		[[nodiscard]] const D3D12_RASTERIZER_DESC& GetRasterizerState() const noexcept;

		/**
		 * @brief 해당 셰이더의 기본 래스터라이저 상태를 설정합니다.
		 * @param[in] value 새로 설정할 Direct3D 12 래스터라이저 상태
		 */
		void SetRasterizerState(const D3D12_RASTERIZER_DESC& value) noexcept;

		/**
		 * @brief 해당 셰이더의 기본 블렌드 상태를 반환합니다.
		 * @return Direct3D 12 블렌드 상태 참조
		 */
		[[nodiscard]] const D3D12_BLEND_DESC& GetBlendState() const noexcept;

		/**
		 * @brief 해당 셰이더의 기본 블렌드 상태를 설정합니다.
		 * @param[in] value 새로 설정할 Direct3D 12 블렌드 상태
		 */
		void SetBlendState(const D3D12_BLEND_DESC& value) noexcept;

		/**
		 * @brief 해당 셰이더의 기본 깊이·스텐실 상태를 반환합니다.
		 * @return Direct3D 12 깊이·스텐실 상태 참조
		 */
		[[nodiscard]] const D3D12_DEPTH_STENCIL_DESC& GetDepthStencilState() const noexcept;

		/**
		 * @brief 해당 셰이더의 기본 깊이·스텐실 상태를 설정합니다.
		 * @param[in] value 새로 설정할 Direct3D 12 깊이·스텐실 상태
		 */
		void SetDepthStencilState(const D3D12_DEPTH_STENCIL_DESC& value) noexcept;

		/**
		 * @brief 해당 셰이더가 기대하는 기본 프리미티브 토폴로지를 반환합니다.
		 * @return Direct3D 12 프리미티브 토폴로지
		 */
		[[nodiscard]] D3D_PRIMITIVE_TOPOLOGY GetPrimitive() const noexcept;

		/**
		 * @brief 해당 셰이더가 기대하는 기본 프리미티브 토폴로지를 설정합니다.
		 * @param[in] value 새로 설정할 프리미티브 토폴로지
		 */
		void SetPrimitive(D3D_PRIMITIVE_TOPOLOGY value) noexcept;

		/**
		 * @brief 해당 셰이더의 렌더링 상태 메타데이터를 반영한 그래픽 파이프라인 설명을 생성합니다.
		 * @param[in] targetFormat 렌더 타깃 픽셀의 저장 형식
		 * @return 그래픽 파이프라인 생성에 사용할 설정 구조체
		 */
		[[nodiscard]] D3D12_GRAPHICS_PIPELINE_STATE_DESC CreatePipelineDescription(
			DXGI_FORMAT targetFormat = DXGI_FORMAT_R8G8B8A8_UNORM) const noexcept;

	private:
		/**
		 * @brief 컴파일된 셰이더 바이트코드를 보유하는 GPU 셰이더.
		 */
		GPUShader shader;

		/**
		 * @brief 정점 입력 레이아웃 요소 목록.
		 */
		std::vector<D3D12_INPUT_ELEMENT_DESC> inputElements;

		/**
		 * @brief 기본 Direct3D 12 래스터라이저 상태.
		 */
		D3D12_RASTERIZER_DESC rasterizerState = CD3DX12_RASTERIZER_DESC(D3D12_DEFAULT);

		/**
		 * @brief 기본 Direct3D 12 블렌드 상태.
		 */
		D3D12_BLEND_DESC blendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);

		/**
		 * @brief 기본 Direct3D 12 깊이·스텐실 상태.
		 */
		D3D12_DEPTH_STENCIL_DESC depthStencilState = CD3DX12_DEPTH_STENCIL_DESC(D3D12_DEFAULT);

		/**
		 * @brief 기본 프리미티브 토폴로지.
		 */
		D3D_PRIMITIVE_TOPOLOGY primitive = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	};

	inline ShaderAsset::ShaderAsset(std::filesystem::path path, GPUShader&& compiledShader) noexcept
		: Asset(std::move(path))
		, shader(std::move(compiledShader))
	{
	}

	inline const GPUShader& ShaderAsset::GetGPUShader() const noexcept
	{
		return shader;
	}

	inline std::span<const D3D12_INPUT_ELEMENT_DESC> ShaderAsset::GetInputElements() const noexcept
	{
		return inputElements;
	}

	inline void ShaderAsset::SetInputElements(std::vector<D3D12_INPUT_ELEMENT_DESC>&& value) noexcept
	{
		inputElements = std::move(value);
	}

	inline const D3D12_RASTERIZER_DESC& ShaderAsset::GetRasterizerState() const noexcept
	{
		return rasterizerState;
	}

	inline void ShaderAsset::SetRasterizerState(const D3D12_RASTERIZER_DESC& value) noexcept
	{
		rasterizerState = value;
	}

	inline const D3D12_BLEND_DESC& ShaderAsset::GetBlendState() const noexcept
	{
		return blendState;
	}

	inline void ShaderAsset::SetBlendState(const D3D12_BLEND_DESC& value) noexcept
	{
		blendState = value;
	}

	inline const D3D12_DEPTH_STENCIL_DESC& ShaderAsset::GetDepthStencilState() const noexcept
	{
		return depthStencilState;
	}

	inline void ShaderAsset::SetDepthStencilState(const D3D12_DEPTH_STENCIL_DESC& value) noexcept
	{
		depthStencilState = value;
	}

	inline D3D_PRIMITIVE_TOPOLOGY ShaderAsset::GetPrimitive() const noexcept
	{
		return primitive;
	}

	inline void ShaderAsset::SetPrimitive(D3D_PRIMITIVE_TOPOLOGY value) noexcept
	{
		primitive = value;
	}

	inline D3D12_GRAPHICS_PIPELINE_STATE_DESC ShaderAsset::CreatePipelineDescription(
		DXGI_FORMAT targetFormat) const noexcept
	{
		D3D12_GRAPHICS_PIPELINE_STATE_DESC description{};
		description.InputLayout = { inputElements.empty() ? nullptr : inputElements.data(),
									static_cast<U32>(inputElements.size()) };
		description.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
		if (primitive == D3D_PRIMITIVE_TOPOLOGY_POINTLIST)
		{
			description.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_POINT;
		}
		else if (primitive == D3D_PRIMITIVE_TOPOLOGY_LINELIST || primitive == D3D_PRIMITIVE_TOPOLOGY_LINESTRIP)
		{
			description.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_LINE;
		}
		else if (primitive >= D3D_PRIMITIVE_TOPOLOGY_1_CONTROL_POINT_PATCHLIST)
		{
			description.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_PATCH;
		}
		description.NumRenderTargets = 1;
		description.RTVFormats[0] = targetFormat;
		description.SampleMask = UINT_MAX;
		description.SampleDesc = { 1, 0 };
		description.RasterizerState = rasterizerState;
		description.BlendState = blendState;
		description.DepthStencilState = depthStencilState;
		description.DSVFormat = GPUTarget::DEPTH_FORMAT;
		return description;
	}
}
