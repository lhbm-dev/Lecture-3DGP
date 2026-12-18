/**
 * @file
 * @brief TextView 컴포넌트와 선택적 ButtonUI를 내장하는 파생 위젯 인터페이스를 선언합니다.
 */

#pragma once

#include <filesystem>
#include <string>

#include "../Math/ColorRGBA.hpp"

#include "TextView.hpp"
#include "Widget.hpp"

namespace TUK
{
	class BitmapFontAsset;
	class ButtonUI;
	class MaterialAsset;
	class TextureAsset;

	/**
	 * @class TextWidget
	 * @brief TextView 컴포넌트를 내장하고 OnStart에서 글꼴·머티리얼·문자열 속성을 초기화하는 텍스트 위젯입니다.
	 */
	class TextWidget final : public Widget
	{
	public:
		using Widget::Widget;

		/**
		 * @brief 첫 갱신 직전에 TextView를 준비하고 설정된 글꼴, 머티리얼과 텍스트 속성을 적용합니다.
		 * @param[in,out] context 에셋 서브시스템에 접근할 시스템 컨텍스트
		 */
		void OnStart(SystemContext& context) override;

		/**
		 * @brief 내장 TextView 컴포넌트를 반환하며 없으면 생성해 부착합니다.
		 * @return 텍스트 렌더링 컴포넌트 포인터
		 */
		[[nodiscard]] TextView* GetTextView();

		/**
		 * @brief 버튼 상호작용 컴포넌트를 반환하며 없으면 생성해 부착합니다.
		 * @return 버튼 컴포넌트 포인터
		 */
		[[nodiscard]] ButtonUI* GetButton();

		/**
		 * @brief 글꼴 아틀라스 텍스처를 직접 설정합니다.
		 * @param[in] value 비트맵 글꼴 아틀라스 텍스처
		 */
		void SetTexture(const TextureAsset* value) noexcept;

		/**
		 * @brief OnStart에서 불러올 글꼴 아틀라스 텍스처 경로를 설정합니다.
		 * @param[in] path 글꼴 텍스처 에셋 경로
		 */
		void SetTexturePath(std::filesystem::path path);

		/**
		 * @brief 비트맵 글꼴 에셋을 직접 설정합니다.
		 * @param[in] value 비트맵 글꼴 에셋
		 */
		void SetFont(const BitmapFontAsset* value) noexcept;

		/**
		 * @brief OnStart에서 불러올 비트맵 글꼴 에셋 경로를 설정합니다.
		 * @param[in] path 비트맵 글꼴 에셋 경로
		 */
		void SetFontPath(std::filesystem::path path);

		/**
		 * @brief 텍스트 렌더링에 사용할 머티리얼을 직접 설정합니다.
		 * @param[in] value 텍스트 렌더링용 머티리얼
		 */
		void SetMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief OnStart에서 불러올 텍스트 머티리얼 경로를 설정합니다.
		 * @param[in] path 머티리얼 에셋 경로
		 */
		void SetMaterialPath(std::filesystem::path path);

		/**
		 * @brief 화면에 표시할 UTF-8 문자열을 설정합니다.
		 * @param[in] value 표시할 문자열
		 */
		void SetText(std::string value) noexcept;

		/**
		 * @brief 출력할 글꼴 크기를 설정합니다.
		 * @param[in] value 글꼴 크기
		 */
		void SetFontSize(F32 value) noexcept;

		/**
		 * @brief 글리프 가로 배율을 설정합니다.
		 * @param[in] value 글리프 가로 배율
		 */
		void SetGlyphWidthScale(F32 value) noexcept;

		/**
		 * @brief 텍스트 가로 정렬 방식을 설정합니다.
		 * @param[in] value 가로 정렬 방식
		 */
		void SetHorizontalAlignment(TextHorizontalAlignment value) noexcept;

		/**
		 * @brief 텍스트 색상을 설정합니다.
		 * @param[in] value 텍스트 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

	private:
		/**
		 * @brief 직접 지정된 글꼴 아틀라스 텍스처.
		 */
		const TextureAsset* texture = nullptr;

		/**
		 * @brief OnStart에서 불러올 글꼴 아틀라스 텍스처 경로.
		 */
		std::filesystem::path texturePath;

		/**
		 * @brief 직접 지정된 비트맵 글꼴 에셋.
		 */
		const BitmapFontAsset* font = nullptr;

		/**
		 * @brief OnStart에서 불러올 비트맵 글꼴 에셋 경로.
		 */
		std::filesystem::path fontPath;

		/**
		 * @brief 직접 지정된 텍스트 머티리얼.
		 */
		const MaterialAsset* material = nullptr;

		/**
		 * @brief OnStart에서 불러올 텍스트 머티리얼 경로.
		 */
		std::filesystem::path materialPath;

		/**
		 * @brief 화면에 표시할 UTF-8 문자열.
		 */
		std::string text;

		/**
		 * @brief 출력할 글꼴 크기.
		 */
		F32 fontSize = 32.0f;

		/**
		 * @brief 글리프 가로 배율.
		 */
		F32 glyphWidthScale = 1.0f;

		/**
		 * @brief 텍스트 가로 정렬 방식.
		 */
		TextHorizontalAlignment horizontalAlignment = TextHorizontalAlignment::LEFT;

		/**
		 * @brief 텍스트 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();
	};
}
