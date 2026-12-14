/**
 * @file
 * @brief 렌더링에 사용할 표면 속성과 셰이더를 관리하는 `Material` 클래스와 상수 레이아웃을 선언합니다.
 */

#pragma once

#include <string_view>

#include "ColorRGBA.hpp"
#include "Resource.hpp"

namespace TUK
{
	class Shader;

	/**
	 * @struct MaterialConstants
	 * @brief 표면 색상, 금속도와 거칠기를 셰이더에 전달하는 상수 레이아웃을 정의합니다.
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
		 * @brief 머티리얼 표면의 금속성.
		 */
		float metallic{ 0.0f };

		/**
		 * @brief 반사광이 퍼지는 정도.
		 */
		float roughness{ 0.5f };

		/**
		 * @brief 16바이트 정렬을 맞추기 위한 패딩.
		 */
		float padding[2]{};
	};

	/**
	 * @class Material
	 * @brief 메시를 렌더링할 때 사용하는 셰이더와 머티리얼 표면 속성을 관리합니다.
	 */
	class Material final : public Resource
	{
	public:
		Material() = default;
		~Material() override = default;

		/**
		 * @brief 파일 경로에서 머티리얼 속성과 연결된 셰이더를 읽어 초기화합니다.
		 * @return 머티리얼 데이터 로드 성공 여부
		 */
		bool Load() override;

		/**
		 * @brief 머티리얼이 보유한 속성과 셰이더 참조를 해제합니다.
		 */
		void Unload() override;

		/**
		 * @brief 연결된 셰이더 포인터를 반환합니다.
		 * @return 셰이더 포인터
		 * @retval nullptr 연결된 셰이더가 없는 경우
		 */
		[[nodiscard]] Shader* GetShader() const;

		/**
		 * @brief 렌더링에 사용할 셰이더를 설정합니다.
		 * @param[in] newShader 설정할 셰이더 포인터
		 */
		void SetShader(Shader* newShader);

		/**
		 * @brief 기본 반사 색상(알베도)을 반환합니다.
		 * @return 기본 반사 색상 상수 참조
		 */
		[[nodiscard]] const ColorRGBA& GetAlbedoColor() const;

		/**
		 * @brief 기본 반사 색상(알베도)을 설정합니다.
		 * @param[in] color 설정할 기본 반사 색상
		 */
		void SetAlbedoColor(const ColorRGBA& color);

		/**
		 * @brief 기본 색상을 반환합니다.
		 * @return 기본 색상 상수 참조
		 */
		[[nodiscard]] const ColorRGBA& GetBaseColor() const;

		/**
		 * @brief 기본 색상을 설정합니다.
		 * @param[in] color 설정할 기본 색상
		 */
		void SetBaseColor(const ColorRGBA& color);

		/**
		 * @brief 발광 색상을 반환합니다.
		 * @return 발광 색상 상수 참조
		 */
		[[nodiscard]] const ColorRGBA& GetEmissiveColor() const;

		/**
		 * @brief 발광 색상을 설정합니다.
		 * @param[in] color 설정할 발광 색상
		 */
		void SetEmissiveColor(const ColorRGBA& color);

		/**
		 * @brief 정반사 색상을 반환합니다.
		 * @return 정반사 색상 상수 참조
		 */
		[[nodiscard]] const ColorRGBA& GetSpecularColor() const;

		/**
		 * @brief 정반사 색상을 설정합니다.
		 * @param[in] color 설정할 정반사 색상
		 */
		void SetSpecularColor(const ColorRGBA& color);

		/**
		 * @brief 표면 광택도를 반환합니다.
		 * @return 표면 광택도 값
		 */
		[[nodiscard]] float GetGlossiness() const noexcept;

		/**
		 * @brief 표면 광택도를 설정합니다.
		 * @param[in] newGlossiness 설정할 표면 광택도 값
		 */
		void SetGlossiness(float newGlossiness) noexcept;

		/**
		 * @brief 표면 매끄러움 정도를 반환합니다.
		 * @return 표면 매끄러움 정도 값
		 */
		[[nodiscard]] float GetSmoothness() const noexcept;

		/**
		 * @brief 표면 매끄러움 정도를 설정합니다.
		 * @param[in] newSmoothness 설정할 표면 매끄러움 정도 값
		 */
		void SetSmoothness(float newSmoothness) noexcept;

		/**
		 * @brief 금속성을 반환합니다.
		 * @return 금속성 값
		 */
		[[nodiscard]] float GetMetallic() const noexcept;

		/**
		 * @brief 금속성을 설정합니다.
		 * @param[in] newMetallic 머티리얼 표면의 금속성 값
		 */
		void SetMetallic(float newMetallic) noexcept;

		/**
		 * @brief 정반사 하이라이트 강도를 반환합니다.
		 * @return 정반사 하이라이트 강도
		 */
		[[nodiscard]] float GetSpecularHighlight() const noexcept;

		/**
		 * @brief 정반사 하이라이트 강도를 설정합니다.
		 * @param[in] newSpecularHighlight 설정할 정반사 하이라이트 강도
		 */
		void SetSpecularHighlight(float newSpecularHighlight) noexcept;

		/**
		 * @brief 광택 반사 강도를 반환합니다.
		 * @return 광택 반사 강도
		 */
		[[nodiscard]] float GetGlossyReflection() const noexcept;

		/**
		 * @brief 광택 반사 강도를 설정합니다.
		 * @param[in] newGlossyReflection 설정할 광택 반사 강도
		 */
		void SetGlossyReflection(float newGlossyReflection) noexcept;

		/**
		 * @brief 거칠기를 반환합니다.
		 * @return 거칠기 값
		 */
		[[nodiscard]] float GetRoughness() const noexcept;

		/**
		 * @brief 거칠기를 설정합니다.
		 * @param[in] newRoughness 반사광이 퍼지는 거칠기 값
		 */
		void SetRoughness(float newRoughness) noexcept;

	private:
		/**
		 * @brief 렌더링에 사용할 셰이더 포인터.
		 */
		Shader* shader{ nullptr };

		/**
		 * @brief 기본 반사 색상.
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
		 * @brief 표면 광택도.
		 */
		float glossiness{ 0.5f };

		/**
		 * @brief 표면 매끄러움 정도.
		 */
		float smoothness{ 0.5f };

		/**
		 * @brief 머티리얼 표면의 금속성.
		 */
		float metallic{ 0.0f };

		/**
		 * @brief 정반사 하이라이트 강도.
		 */
		float specularHighlight{ 0.0f };

		/**
		 * @brief 광택 반사 강도.
		 */
		float glossyReflection{ 0.0f };

		/**
		 * @brief 반사광이 퍼지는 정도.
		 */
		float roughness{ 0.5f };
	};
}
