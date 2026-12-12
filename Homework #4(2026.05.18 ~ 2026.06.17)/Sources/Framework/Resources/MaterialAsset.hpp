#pragma once

#include <algorithm>
#include <cassert>
#include <expected>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

#include <directx/d3d12.h>

#include "../Graphics/GPUGraphicsPipelineState.hpp"

#include "../Math/ColorRGBA.hpp"

#include "Asset.hpp"

#include "../Core/Common.hpp"

namespace TUK
{
	class AssetSubsystem;
	class GPUDevice;
	class ShaderAsset;

	/**
	 * @class MaterialAsset
	 * @brief 렌더링 파이프라인, 셰이더, 텍스처와 표면 속성을 하나의 에셋으로 제공합니다.
	 */
	class MaterialAsset final : public Asset
	{
	public:
		MaterialAsset() noexcept = default;
		~MaterialAsset() noexcept override = default;

		MaterialAsset(const MaterialAsset&) = delete;
		MaterialAsset& operator=(const MaterialAsset&) = delete;

		MaterialAsset(MaterialAsset&&) noexcept = default;
		MaterialAsset& operator=(MaterialAsset&&) noexcept = default;

		/**
		 * @brief `Serialize`를 처리합니다.
		 * @return 해당 애셋의 내용을 직렬화한 문자열
		 */
		[[nodiscard]] std::string Serialize() const override;

		/**
		 * @brief `Deserialize`를 처리합니다.
		 * @param text 텍스트
		 * @return 입력 데이터에서 해당 에셋을 역직렬화했는지 여부
		 */
		[[nodiscard]] bool Deserialize(std::string_view text) override;

		/**
		 * @brief `MaterialAsset`를 그래픽 장치에 업로드합니다.
		 * @param[in] device 장치
		 * @param assets 에셋 목록
		 * @param[in] path 경로
		 * @param format 형식
		 * @return 에셋 렌더링 데이터의 그래픽 장치 준비 성공 여부
		 */
		[[nodiscard]] bool Upload(
			const GPUDevice&             device,
			AssetSubsystem&              assets,
			const std::filesystem::path& path,
			DXGI_FORMAT                  format);

		/**
		 * @brief `MaterialAsset`를 생성합니다.
		 * @param[in] device 장치
		 * @param[in] vertexShader 정점 셰이더
		 * @param[in] pixelShader 픽셀 셰이더
		 * @param targetFormat 렌더 타깃 픽셀의 저장 형식
		 * @param cullMode 컬링 모드
		 * @param fillMode 채우기 모드
		 * @return 성공 시 결과, 실패 시 오류 값
		 */
		[[nodiscard]] static std::expected<MaterialAsset, std::string> Create(
			const GPUDevice&   device,
			const ShaderAsset& vertexShader,
			const ShaderAsset& pixelShader,
			DXGI_FORMAT        targetFormat,
			D3D12_CULL_MODE    cullMode = D3D12_CULL_MODE_BACK,
			D3D12_FILL_MODE    fillMode = D3D12_FILL_MODE_SOLID);

		/**
		 * @brief 컬링 모드를 반환합니다.
		 * @return 컬링 모드
		 */
		[[nodiscard]] D3D12_CULL_MODE GetCullMode() const noexcept;

		/**
		 * @brief 채우기 모드를 반환합니다.
		 * @return 채우기 모드
		 */
		[[nodiscard]] D3D12_FILL_MODE GetFillMode() const noexcept;

		/**
		 * @brief 그래픽 파이프라인 상태를 반환합니다.
		 * @return 그래픽 파이프라인 상태 참조
		 */
		[[nodiscard]] const GPUGraphicsPipelineState& GetGraphicsPipelineState() const noexcept;

		/**
		 * @brief 대상 형식을 반환합니다.
		 * @return 대상 형식
		 */
		[[nodiscard]] DXGI_FORMAT GetTargetFormat() const noexcept;

		/**
		 * @brief 기본 색상을 반환합니다.
		 * @return 기본 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetBaseColor() const noexcept;

		/**
		 * @brief 기본 색상을 지정합니다.
		 * @param[in] value 새로 설정할 기본 색상
		 */
		void SetBaseColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 발광 색상을 반환합니다.
		 * @return 발광 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetEmissiveColor() const noexcept;

		/**
		 * @brief 발광 색상을 지정합니다.
		 * @param[in] value 새로 설정할 발광 색상
		 */
		void SetEmissiveColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 정반사 색상을 반환합니다.
		 * @return 정반사 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetSpecularColor() const noexcept;

		/**
		 * @brief 정반사 색상을 지정합니다.
		 * @param[in] value 새로 설정할 정반사 색상
		 */
		void SetSpecularColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 표면의 매끄러움 정도를 반환합니다.
		 * @return `1.0f - Roughness`로 계산한 매끄러움 값
		 */
		[[nodiscard]] F32 GetSmoothness() const noexcept;

		/**
		 * @brief `Smoothness`를 지정합니다.
		 * @param value 새로 설정할 `Smoothness`
		 */
		void SetSmoothness(F32 value) noexcept;

		/**
		 * @brief 금속성을 반환합니다.
		 * @return 금속성
		 */
		[[nodiscard]] F32 GetMetallic() const noexcept;

		/**
		 * @brief 금속성을 지정합니다.
		 * @param value 새로 설정할 금속성
		 */
		void SetMetallic(F32 value) noexcept;

		/**
		 * @brief `SpecularHighlight`를 반환합니다.
		 * @return `SpecularHighlight`
		 */
		[[nodiscard]] F32 GetSpecularHighlight() const noexcept;

		/**
		 * @brief `SpecularHighlight`를 지정합니다.
		 * @param value 새로 설정할 `SpecularHighlight`
		 */
		void SetSpecularHighlight(F32 value) noexcept;

		/**
		 * @brief `GlossyReflection`를 반환합니다.
		 * @return `GlossyReflection`
		 */
		[[nodiscard]] F32 GetGlossyReflection() const noexcept;

		/**
		 * @brief `GlossyReflection`를 지정합니다.
		 * @param value 새로 설정할 `GlossyReflection`
		 */
		void SetGlossyReflection(F32 value) noexcept;

		/**
		 * @brief 거칠기를 반환합니다.
		 * @return 거칠기
		 */
		[[nodiscard]] F32 GetRoughness() const noexcept;

		/**
		 * @brief 거칠기를 지정합니다.
		 * @param value 새로 설정할 거칠기
		 */
		void SetRoughness(F32 value) noexcept;

		/**
		 * @brief 셰이더 경로를 반환합니다.
		 * @return 셰이더 경로
		 */
		[[nodiscard]] std::string_view GetShaderPath() const noexcept;

		/**
		 * @brief 셰이더 경로를 지정합니다.
		 * @param value 새로 설정할 셰이더 경로
		 */
		void SetShaderPath(std::string_view value) noexcept;

	private:
		/**
		 * @brief `MaterialAsset` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param graphicsPipelineState 그래픽 파이프라인 상태
		 * @param targetFormat 렌더 타깃 픽셀의 저장 형식
		 * @param cullMode 컬링 모드
		 * @param fillMode 채우기 모드
		 */
		explicit MaterialAsset(
			GPUGraphicsPipelineState graphicsPipelineState,
			DXGI_FORMAT              targetFormat,
			D3D12_CULL_MODE          cullMode,
			D3D12_FILL_MODE          fillMode) noexcept;

		/**
		 * @brief 컬링 모드.
		 */
		D3D12_CULL_MODE cullMode = D3D12_CULL_MODE_BACK;

		/**
		 * @brief 채우기 모드.
		 */
		D3D12_FILL_MODE fillMode = D3D12_FILL_MODE_SOLID;

		/**
		 * @brief 그래픽 파이프라인 상태.
		 */
		std::optional<GPUGraphicsPipelineState> graphicsPipelineState;

		/**
		 * @brief 렌더 타깃 픽셀의 저장 형식.
		 */
		DXGI_FORMAT targetFormat = DXGI_FORMAT_R8G8B8A8_UNORM;

		/**
		 * @brief 셰이더 경로.
		 */
		std::string shaderPath = "Resources/Shaders/Standard.hlsl";

		/**
		 * @brief 정점 셰이더 경로.
		 */
		std::string vertexShaderPath = "Resources/Shaders/Standard.vert.hlsl";

		/**
		 * @brief 픽셀 셰이더 경로.
		 */
		std::string pixelShaderPath = "Resources/Shaders/Standard.frag.hlsl";

		/**
		 * @brief 기본 색상.
		 */
		ColorRGBA<F32> baseColor{ 1.0f, 1.0f, 1.0f, 1.0f };

		/**
		 * @brief 표면 스스로 발광하는 색상.
		 */
		ColorRGBA<F32> emissiveColor{ 0.0f, 0.0f, 0.0f, 1.0f };

		/**
		 * @brief 정반사 색상.
		 */
		ColorRGBA<F32> specularColor{ 1.0f, 1.0f, 1.0f, 1.0f };

		/**
		 * @brief 머터리얼 표면의 금속성.
		 */
		F32 metallic = 0.0f;

		/**
		 * @brief `specularHighlight`.
		 */
		F32 specularHighlight = 0.0f;

		/**
		 * @brief `glossyReflection`.
		 */
		F32 glossyReflection = 0.0f;

		/**
		 * @brief 반사광이 퍼지는 정도.
		 */
		F32 roughness = 0.5f;
	};

	inline D3D12_CULL_MODE MaterialAsset::GetCullMode() const noexcept
	{
		return cullMode;
	}

	inline D3D12_FILL_MODE MaterialAsset::GetFillMode() const noexcept
	{
		return fillMode;
	}

	inline const GPUGraphicsPipelineState& MaterialAsset::GetGraphicsPipelineState() const noexcept
	{
		assert(graphicsPipelineState);
		return *graphicsPipelineState;
	}

	inline DXGI_FORMAT MaterialAsset::GetTargetFormat() const noexcept
	{
		return targetFormat;
	}

	inline const ColorRGBA<F32>& MaterialAsset::GetBaseColor() const noexcept
	{
		return baseColor;
	}

	inline void MaterialAsset::SetBaseColor(const ColorRGBA<F32>& value) noexcept
	{
		baseColor = value;
	}

	inline const ColorRGBA<F32>& MaterialAsset::GetEmissiveColor() const noexcept
	{
		return emissiveColor;
	}

	inline void MaterialAsset::SetEmissiveColor(const ColorRGBA<F32>& value) noexcept
	{
		emissiveColor = value;
	}

	inline const ColorRGBA<F32>& MaterialAsset::GetSpecularColor() const noexcept
	{
		return specularColor;
	}

	inline void MaterialAsset::SetSpecularColor(const ColorRGBA<F32>& value) noexcept
	{
		specularColor = value;
	}

	inline F32 MaterialAsset::GetSmoothness() const noexcept
	{
		return 1.0f - roughness;
	}

	inline void MaterialAsset::SetSmoothness(F32 value) noexcept
	{
		roughness = 1.0f - std::clamp(value, 0.0f, 1.0f);
	}

	inline F32 MaterialAsset::GetMetallic() const noexcept
	{
		return metallic;
	}

	inline void MaterialAsset::SetMetallic(F32 value) noexcept
	{
		metallic = std::clamp(value, 0.0f, 1.0f);
	}

	inline F32 MaterialAsset::GetSpecularHighlight() const noexcept
	{
		return specularHighlight;
	}

	inline void MaterialAsset::SetSpecularHighlight(F32 value) noexcept
	{
		specularHighlight = std::clamp(value, 0.0f, 1.0f);
	}

	inline F32 MaterialAsset::GetGlossyReflection() const noexcept
	{
		return glossyReflection;
	}

	inline void MaterialAsset::SetGlossyReflection(F32 value) noexcept
	{
		glossyReflection = std::clamp(value, 0.0f, 1.0f);
	}

	inline F32 MaterialAsset::GetRoughness() const noexcept
	{
		return roughness;
	}

	inline void MaterialAsset::SetRoughness(F32 value) noexcept
	{
		roughness = std::clamp(value, 0.0f, 1.0f);
	}

	inline std::string_view MaterialAsset::GetShaderPath() const noexcept
	{
		return shaderPath;
	}

	inline void MaterialAsset::SetShaderPath(std::string_view value) noexcept
	{
		shaderPath.assign(value);
		std::filesystem::path vertex(shaderPath);
		std::filesystem::path pixel(shaderPath);
		vertex.replace_extension(".vert.hlsl");
		pixel.replace_extension(".frag.hlsl");
		vertexShaderPath = vertex.generic_string();
		pixelShaderPath = pixel.generic_string();
	}

	inline MaterialAsset::MaterialAsset(
		GPUGraphicsPipelineState graphicsPipelineState,
		DXGI_FORMAT              targetFormat,
		D3D12_CULL_MODE          cullMode,
		D3D12_FILL_MODE          fillMode) noexcept
		: cullMode(cullMode)
		, fillMode(fillMode)
		, graphicsPipelineState(std::move(graphicsPipelineState))
		, targetFormat(targetFormat)
	{
	}
}
