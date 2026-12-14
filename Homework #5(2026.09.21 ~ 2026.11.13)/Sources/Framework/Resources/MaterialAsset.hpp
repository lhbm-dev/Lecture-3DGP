/**
 * @file
 * @brief 셰이더, 파이프라인 상태, 텍스처와 표면 속성을 보관하는 머티리얼 에셋을 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "../Graphics/GPUGraphicsPipelineState.hpp"

#include "../Math/ColorRGBA.hpp"

#include "Asset.hpp"

namespace TUK
{
	class TextureAsset;
	class ShaderAsset;

	/**
	 * @enum MaterialTextureSlot
	 * @brief 머티리얼 텍스처가 셰이더에서 맡는 용도를 정의합니다.
	 */
	enum class MaterialTextureSlot : U32
	{
		/**
		 * @brief 기본 색상 텍스처를 연결하는 슬롯을 의미합니다.
		 */
		BASE_COLOR,

		/**
		 * @brief 표면 법선 텍스처를 연결하는 슬롯을 의미합니다.
		 */
		NORMAL,

		/**
		 * @brief 금속성 텍스처를 연결하는 슬롯을 의미합니다.
		 */
		METALLIC,

		/**
		 * @brief 거칠기 텍스처를 연결하는 슬롯을 의미합니다.
		 */
		ROUGHNESS,

		/**
		 * @brief 주변광 차폐 텍스처를 연결하는 슬롯을 의미합니다.
		 */
		OCCLUSION,

		/**
		 * @brief 자체 발광 텍스처를 연결하는 슬롯을 의미합니다.
		 */
		EMISSIVE,

		/**
		 * @brief 정반사 텍스처를 연결하는 슬롯을 의미합니다.
		 */
		SPECULAR,

		/**
		 * @brief 마스크 텍스처를 연결하는 슬롯을 의미합니다.
		 */
		MASK,

		/**
		 * @brief 머티리얼에 연결할 수 있는 텍스처 슬롯의 수를 의미합니다.
		 */
		COUNT
	};

	/**
	 * @brief 머티리얼 텍스처 슬롯별 텍스처 참조 배열 타입을 정의합니다.
	 */
	using MaterialTextures = std::array<const TextureAsset*, static_cast<USize>(MaterialTextureSlot::COUNT)>;

	/**
	 * @class MaterialAsset
	 * @brief 렌더링 파이프라인, 셰이더, 텍스처와 표면 속성을 하나의 에셋으로 제공합니다.
	 */
	class MaterialAsset final : public Asset
	{
	public:
		/**
		 * @brief 지정한 셰이더와 파이프라인 상태로 머티리얼 에셋을 생성합니다.
		 * @param[in] path 머티리얼 에셋의 원본 파일 경로
		 * @param[in] vertexShader 정점 처리에 사용할 정점 셰이더 에셋
		 * @param[in] pixelShader 픽셀 음영에 사용할 픽셀 셰이더 에셋
		 * @param[in,out] pipelineState 소유권을 이전할 그래픽 파이프라인 상태
		 */
		explicit MaterialAsset(
			std::filesystem::path      path,
			const ShaderAsset*         vertexShader,
			const ShaderAsset*         pixelShader,
			GPUGraphicsPipelineState&& pipelineState) noexcept;

		/**
		 * @brief 컬링 모드를 반환합니다.
		 * @return 컬링 모드
		 */
		[[nodiscard]] D3D12_CULL_MODE GetCullMode() const noexcept;

		/**
		 * @brief 컬링 모드를 지정합니다.
		 * @param[in] value 새로 설정할 컬링 모드
		 */
		void SetCullMode(D3D12_CULL_MODE value) noexcept;

		/**
		 * @brief 채우기 모드를 반환합니다.
		 * @return 채우기 모드
		 */
		[[nodiscard]] D3D12_FILL_MODE GetFillMode() const noexcept;

		/**
		 * @brief 채우기 모드를 지정합니다.
		 * @param[in] value 새로 설정할 채우기 모드
		 */
		void SetFillMode(D3D12_FILL_MODE value) noexcept;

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
		 * @brief 금속성을 반환합니다.
		 * @return 금속성
		 */
		[[nodiscard]] F32 GetMetallic() const noexcept;

		/**
		 * @brief 금속성을 지정합니다.
		 * @param[in] value 새로 설정할 금속성
		 */
		void SetMetallic(F32 value) noexcept;

		/**
		 * @brief 거칠기를 반환합니다.
		 * @return 거칠기
		 */
		[[nodiscard]] F32 GetRoughness() const noexcept;

		/**
		 * @brief 거칠기를 지정합니다.
		 * @param[in] value 새로 설정할 거칠기
		 */
		void SetRoughness(F32 value) noexcept;

		/**
		 * @brief 표면의 거칠기를 기준으로 매끄러움을 계산합니다.
		 * @return 1에서 표면의 거칠기를 뺀 값
		 */
		[[nodiscard]] F32 GetSmoothness() const noexcept;

		/**
		 * @brief 지정한 매끄러움에 대응하도록 표면 거칠기를 설정합니다.
		 * @param[in] value 해당 표면에 적용할 매끄러움
		 */
		void SetSmoothness(F32 value) noexcept;

		/**
		 * @brief 머티리얼 표면 속성에 연결된 텍스처들을 반환합니다.
		 * @return 표면 속성별로 연결된 텍스처의 모음
		 */
		[[nodiscard]] const MaterialTextures& GetTextures() const noexcept;

		/**
		 * @brief 지정한 텍스처 조합을 해당 머티리얼의 표면 속성에 연결합니다.
		 * @param[in] value 각 표면 속성에 연결할 텍스처의 모음
		 */
		void SetTextures(const MaterialTextures& value) noexcept;

		/**
		 * @brief 프리미티브를 반환합니다.
		 * @return 프리미티브
		 */
		[[nodiscard]] D3D_PRIMITIVE_TOPOLOGY GetPrimitive() const noexcept;

		/**
		 * @brief 프리미티브를 지정합니다.
		 * @param[in] value 새로 설정할 프리미티브
		 */
		void SetPrimitive(D3D_PRIMITIVE_TOPOLOGY value) noexcept;

		/**
		 * @brief 정점 셰이더를 반환합니다.
		 * @return 정점 셰이더 포인터
		 */
		[[nodiscard]] const ShaderAsset* GetVertexShader() const noexcept;

		/**
		 * @brief 픽셀 셰이더를 반환합니다.
		 * @return 픽셀 셰이더 포인터
		 */
		[[nodiscard]] const ShaderAsset* GetPixelShader() const noexcept;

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
		 * @brief 대상 형식을 지정합니다.
		 * @param[in] value 새로 설정할 대상 형식
		 */
		void SetTargetFormat(DXGI_FORMAT value) noexcept;

	private:
		/**
		 * @brief 컬링 모드.
		 */
		D3D12_CULL_MODE cullMode = D3D12_CULL_MODE_BACK;

		/**
		 * @brief 채우기 모드.
		 */
		D3D12_FILL_MODE fillMode = D3D12_FILL_MODE_SOLID;

		/**
		 * @brief 조명을 적용하기 전 표면의 기본 색상.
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
		 * @brief 머티리얼 표면의 금속성.
		 */
		F32 metallic = 0.0f;

		/**
		 * @brief 반사광이 퍼지는 정도.
		 */
		F32 roughness = 0.5f;

		/**
		 * @brief 머티리얼 표면 속성별로 연결된 텍스처의 모음.
		 */
		MaterialTextures textures{};

		/**
		 * @brief 정점 셰이더.
		 */
		const ShaderAsset* vertexShader = nullptr;

		/**
		 * @brief 픽셀 셰이더.
		 */
		const ShaderAsset* pixelShader = nullptr;

		/**
		 * @brief 파이프라인 상태.
		 */
		GPUGraphicsPipelineState pipelineState;

		/**
		 * @brief 렌더 타깃 픽셀의 저장 형식.
		 */
		DXGI_FORMAT targetFormat = DXGI_FORMAT_UNKNOWN;

		/**
		 * @brief 프리미티브.
		 */
		D3D_PRIMITIVE_TOPOLOGY primitive = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	};

	inline MaterialAsset::MaterialAsset(
		std::filesystem::path      path,
		const ShaderAsset*         vertexShader,
		const ShaderAsset*         pixelShader,
		GPUGraphicsPipelineState&& pipelineState) noexcept
		: Asset(std::move(path))
		, vertexShader(vertexShader)
		, pixelShader(pixelShader)
		, pipelineState(std::move(pipelineState))
	{
		ASSERT_FMT(this->vertexShader, "머티리얼의 정점 셰이더 에셋이 nullptr입니다.");
		ASSERT_FMT(this->pixelShader, "머티리얼의 픽셀 셰이더 에셋이 nullptr입니다.");
	}

	inline D3D12_CULL_MODE MaterialAsset::GetCullMode() const noexcept
	{
		return cullMode;
	}

	inline void MaterialAsset::SetCullMode(D3D12_CULL_MODE value) noexcept
	{
		cullMode = value;
	}

	inline D3D12_FILL_MODE MaterialAsset::GetFillMode() const noexcept
	{
		return fillMode;
	}

	inline void MaterialAsset::SetFillMode(D3D12_FILL_MODE value) noexcept
	{
		fillMode = value;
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

	inline F32 MaterialAsset::GetMetallic() const noexcept
	{
		return metallic;
	}

	inline void MaterialAsset::SetMetallic(F32 value) noexcept
	{
		metallic = value;
	}

	inline F32 MaterialAsset::GetRoughness() const noexcept
	{
		return roughness;
	}

	inline void MaterialAsset::SetRoughness(F32 value) noexcept
	{
		roughness = value;
	}

	inline F32 MaterialAsset::GetSmoothness() const noexcept
	{
		return 1.0f - roughness;
	}

	inline void MaterialAsset::SetSmoothness(F32 value) noexcept
	{
		roughness = 1.0f - value;
	}

	inline const MaterialTextures& MaterialAsset::GetTextures() const noexcept
	{
		return textures;
	}

	inline void MaterialAsset::SetTextures(const MaterialTextures& value) noexcept
	{
		textures = value;
	}

	inline D3D_PRIMITIVE_TOPOLOGY MaterialAsset::GetPrimitive() const noexcept
	{
		return primitive;
	}

	inline void MaterialAsset::SetPrimitive(D3D_PRIMITIVE_TOPOLOGY value) noexcept
	{
		primitive = value;
	}

	inline const ShaderAsset* MaterialAsset::GetVertexShader() const noexcept
	{
		return vertexShader;
	}

	inline const ShaderAsset* MaterialAsset::GetPixelShader() const noexcept
	{
		return pixelShader;
	}

	inline const GPUGraphicsPipelineState& MaterialAsset::GetGraphicsPipelineState() const noexcept
	{
		return pipelineState;
	}

	inline DXGI_FORMAT MaterialAsset::GetTargetFormat() const noexcept
	{
		return targetFormat;
	}

	inline void MaterialAsset::SetTargetFormat(DXGI_FORMAT value) noexcept
	{
		targetFormat = value;
	}
}
