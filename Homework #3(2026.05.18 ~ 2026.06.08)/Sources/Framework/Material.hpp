#pragma once

#include <string_view>

#include "ColorRGBA.hpp"
#include "Resource.hpp"

namespace TUK
{
	class Shader;

	/**
	 * @struct MaterialConstants
	 * @brief 표면 색상, 거칠기, 금속도와 텍스처 플래그를 셰이더에 전달합니다.
	 */
	struct alignas(256) MaterialConstants final
	{
		/**
		 * @brief 조명을 적용하기 전 표면의 기본 색상.
		 */
		ColorRGBA baseColor;

		/**
		 * @brief 표면 스스로 발광하는 색상.
		 */
		ColorRGBA emissiveColor;

		/**
		 * @brief 머터리얼 표면의 금속성.
		 */
		float metallic{ 0.0f };

		/**
		 * @brief 반사광이 퍼지는 정도.
		 */
		float roughness{ 0.5f };

		/**
		 * @brief 패딩.
		 */
		float padding[2]{};
	};

	/**
	 * @class Material
	 * @brief 메쉬를 렌더링할 때 사용하는 셰이더와 머터리얼 값을 관리합니다.
	 */
	class Material final : public Resource
	{
	public:
		Material() = default;
		~Material() override = default;

		/**
		 * @brief `Material`를 로드합니다.
		 * @return 입력에서 머티리얼 데이터를 읽어 초기화했는지 여부
		 */
		bool Load() override;

		/**
		 * @brief `Material`를 언로드합니다.
		 */
		void Unload() override;

		/**
		 * @brief 셰이더를 반환합니다.
		 * @return 셰이더 포인터
		 */
		[[nodiscard]] Shader* GetShader() const;

		/**
		 * @brief 셰이더를 지정합니다.
		 * @param newShader 셰이더
		 */
		void SetShader(Shader* newShader);

		/**
		 * @brief 기본 반사 색상 색상을 반환합니다.
		 * @return 기본 반사 색상 색상 참조
		 */
		[[nodiscard]] const ColorRGBA& GetAlbedoColor() const;

		/**
		 * @brief 기본 반사 색상 색상을 지정합니다.
		 * @param[in] color 색상
		 */
		void SetAlbedoColor(const ColorRGBA& color);

		/**
		 * @brief 기본 색상을 반환합니다.
		 * @return 기본 색상 참조
		 */
		[[nodiscard]] const ColorRGBA& GetBaseColor() const;

		/**
		 * @brief 기본 색상을 지정합니다.
		 * @param[in] color 색상
		 */
		void SetBaseColor(const ColorRGBA& color);

		/**
		 * @brief 발광 색상을 반환합니다.
		 * @return 발광 색상 참조
		 */
		[[nodiscard]] const ColorRGBA& GetEmissiveColor() const;

		/**
		 * @brief 발광 색상을 지정합니다.
		 * @param[in] color 색상
		 */
		void SetEmissiveColor(const ColorRGBA& color);

		/**
		 * @brief 정반사 색상을 반환합니다.
		 * @return 정반사 색상 참조
		 */
		[[nodiscard]] const ColorRGBA& GetSpecularColor() const;

		/**
		 * @brief 정반사 색상을 지정합니다.
		 * @param[in] color 색상
		 */
		void SetSpecularColor(const ColorRGBA& color);

		/**
		 * @brief `Glossiness`를 반환합니다.
		 * @return `Glossiness`
		 */
		[[nodiscard]] float GetGlossiness() const noexcept;

		/**
		 * @brief `Glossiness`를 지정합니다.
		 * @param newGlossiness `glossiness`
		 */
		void SetGlossiness(float newGlossiness) noexcept;

		/**
		 * @brief `Smoothness`를 반환합니다.
		 * @return `Smoothness`
		 */
		[[nodiscard]] float GetSmoothness() const noexcept;

		/**
		 * @brief `Smoothness`를 지정합니다.
		 * @param newSmoothness `smoothness`
		 */
		void SetSmoothness(float newSmoothness) noexcept;

		/**
		 * @brief 금속성을 반환합니다.
		 * @return 금속성
		 */
		[[nodiscard]] float GetMetallic() const noexcept;

		/**
		 * @brief 금속성을 지정합니다.
		 * @param newMetallic 머터리얼 표면의 금속성
		 */
		void SetMetallic(float newMetallic) noexcept;

		/**
		 * @brief `SpecularHighlight`를 반환합니다.
		 * @return `SpecularHighlight`
		 */
		[[nodiscard]] float GetSpecularHighlight() const noexcept;

		/**
		 * @brief `SpecularHighlight`를 지정합니다.
		 * @param newSpecularHighlight `specularHighlight`
		 */
		void SetSpecularHighlight(float newSpecularHighlight) noexcept;

		/**
		 * @brief `GlossyReflection`를 반환합니다.
		 * @return `GlossyReflection`
		 */
		[[nodiscard]] float GetGlossyReflection() const noexcept;

		/**
		 * @brief `GlossyReflection`를 지정합니다.
		 * @param newGlossyReflection `glossyReflection`
		 */
		void SetGlossyReflection(float newGlossyReflection) noexcept;

		/**
		 * @brief 거칠기를 반환합니다.
		 * @return 거칠기
		 */
		[[nodiscard]] float GetRoughness() const noexcept;

		/**
		 * @brief 거칠기를 지정합니다.
		 * @param newRoughness 반사광이 퍼지는 정도
		 */
		void SetRoughness(float newRoughness) noexcept;

	private:
		/**
		 * @brief 셰이더.
		 */
		Shader* shader{ nullptr };

		/**
		 * @brief 기본 반사 색상 색상.
		 */
		ColorRGBA albedoColor{ 1.0f, 1.0f, 1.0f, 1.0f };

		/**
		 * @brief 표면 스스로 발광하는 색상.
		 */
		ColorRGBA emissiveColor{ 0.0f, 0.0f, 0.0f, 1.0f };

		/**
		 * @brief 정반사 색상.
		 */
		ColorRGBA specularColor{ 1.0f, 1.0f, 1.0f, 1.0f };

		/**
		 * @brief `glossiness`.
		 */
		float glossiness{ 0.5f };

		/**
		 * @brief `smoothness`.
		 */
		float smoothness{ 0.5f };

		/**
		 * @brief 머터리얼 표면의 금속성.
		 */
		float metallic{ 0.0f };

		/**
		 * @brief `specularHighlight`.
		 */
		float specularHighlight{ 0.0f };

		/**
		 * @brief `glossyReflection`.
		 */
		float glossyReflection{ 0.0f };

		/**
		 * @brief 반사광이 퍼지는 정도.
		 */
		float roughness{ 0.5f };
	};
}
