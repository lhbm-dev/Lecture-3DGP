/**
 * @file
 * @brief 비트맵 글꼴 기반 텍스트 컴포넌트와 가로 정렬 방식을 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Math/ColorRGBA.hpp"

#include "../Actors/ComponentBase.hpp"

namespace TUK
{
	class BitmapFontAsset;
	class MaterialAsset;
	class TextureAsset;
	struct FontCharacterData;

	/**
	 * @enum TextHorizontalAlignment
	 * @brief 텍스트 배치의 가로 정렬 방식을 정의합니다.
	 */
	enum class TextHorizontalAlignment : U8
	{
		/**
		 * @brief 텍스트를 왼쪽에 맞추는 수평 정렬 방식을 의미합니다.
		 */
		LEFT,

		/**
		 * @brief 텍스트를 가운데에 맞추는 수평 정렬 방식을 의미합니다.
		 */
		CENTER,

		/**
		 * @brief 텍스트를 오른쪽에 맞추는 수평 정렬 방식을 의미합니다.
		 */
		RIGHT
	};

	/**
	 * @class TextView
	 * @brief 비트맵 글꼴 아틀라스를 사용해 글리프를 배치하고 화면에 렌더링하는 기능을 제공합니다.
	 */
	class TextView final : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 해당 렌더링의 후처리 단계에서 호출됩니다.
		 */
		void OnPostRender(SystemContext&) override;

		/**
		 * @brief 글리프 렌더링에 사용하는 비트맵 글꼴 아틀라스 텍스처를 반환합니다.
		 * @return 연결된 비트맵 글꼴 아틀라스 텍스처 포인터, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const TextureAsset* GetTexture() const noexcept;

		/**
		 * @brief 글리프 렌더링에 사용할 비트맵 글꼴 아틀라스 텍스처를 설정합니다.
		 * @param[in] value 새로 연결할 비트맵 글꼴 아틀라스 텍스처
		 */
		void SetTexture(const TextureAsset* value) noexcept;

		/**
		 * @brief 글자 메트릭과 글리프 배치에 사용하는 비트맵 글꼴 에셋을 반환합니다.
		 * @return 연결된 비트맵 글꼴 에셋 포인터, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const BitmapFontAsset* GetFont() const noexcept;

		/**
		 * @brief 글자 메트릭과 글리프 배치에 사용할 비트맵 글꼴 에셋을 설정하고 문자 색인을 갱신합니다.
		 * @param[in] value 새로 연결할 비트맵 글꼴 에셋
		 */
		void SetFont(const BitmapFontAsset* value) noexcept;

		/**
		 * @brief 해당 텍스트 렌더링에 사용하는 머티리얼을 반환합니다.
		 * @return 해당 텍스트 렌더링에 사용하는 머티리얼 포인터, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const MaterialAsset* GetMaterial() const noexcept;

		/**
		 * @brief 해당 텍스트 렌더링에 사용할 머티리얼을 설정합니다.
		 * @param[in] value 텍스트 렌더링에 사용할 머티리얼
		 */
		void SetMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief 화면에 표시할 UTF-8 문자열을 반환합니다.
		 * @return 표시 대상 UTF-8 문자열 참조
		 */
		[[nodiscard]] const std::string& GetText() const noexcept;

		/**
		 * @brief 지정한 문자열로 화면에 표시할 텍스트를 설정합니다.
		 * @param[in] value 새로 설정할 UTF-8 문자열
		 */
		void SetText(std::string value) noexcept;

		/**
		 * @brief 화면에 출력할 글꼴의 표시 크기를 반환합니다.
		 * @return 텍스트 렌더링에 적용하는 글꼴 크기
		 */
		[[nodiscard]] F32 GetFontSize() const noexcept;

		/**
		 * @brief 지정한 값으로 화면에 출력할 글꼴의 표시 크기를 설정합니다.
		 * @param[in] value 새로 적용할 글꼴 크기
		 */
		void SetFontSize(F32 value) noexcept;

		/**
		 * @brief 글리프의 너비, 가로 오프셋과 자간에 적용할 배율을 설정합니다.
		 * @param[in] value 기존 글리프 폭 대비 양수 배율
		 */
		void SetGlyphWidthScale(F32 value) noexcept;

		/**
		 * @brief 텍스트 렌더링 시 적용할 색상을 반환합니다.
		 * @return 텍스트에 적용할 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetColor() const noexcept;

		/**
		 * @brief 지정한 값으로 텍스트 렌더링에 사용할 색상을 설정합니다.
		 * @param[in] value 텍스트에 적용할 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 텍스트 줄 배치에 적용할 가로 정렬 방식을 반환합니다.
		 * @return 현재 설정된 가로 정렬 방식
		 */
		[[nodiscard]] TextHorizontalAlignment GetHorizontalAlignment() const noexcept;

		/**
		 * @brief 지정한 방식으로 텍스트 줄의 가로 정렬을 설정합니다.
		 * @param[in] value 새로 적용할 가로 정렬 방식
		 */
		void SetHorizontalAlignment(TextHorizontalAlignment value) noexcept;

	private:
		/**
		 * @brief 지정한 유니코드 코드 포인트에 대응하는 글리프 정보를 찾습니다.
		 * @param[in] unicode 조회할 문자의 유니코드 코드 포인트
		 * @return 대응하는 글리프 정보 포인터
		 * @retval nullptr 글꼴에 해당 코드 포인트의 글리프가 없는 경우
		 */
		[[nodiscard]] const FontCharacterData* GetCharacter(U32 unicode) const noexcept;

		/**
		 * @brief 글자를 그릴 때 사용할 비트맵 글꼴 아틀라스 텍스처.
		 */
		const TextureAsset* texture = nullptr;

		/**
		 * @brief 글리프 메트릭과 배치 정보를 제공하는 비트맵 글꼴 에셋.
		 */
		const BitmapFontAsset* font = nullptr;

		/**
		 * @brief 해당 텍스트를 그릴 때 사용하는 머티리얼.
		 */
		const MaterialAsset* material = nullptr;

		/**
		 * @brief 화면에 그릴 UTF-8 문자열.
		 */
		std::string text = "New Text!";

		/**
		 * @brief 텍스트 출력에 적용하는 글꼴 크기.
		 */
		F32 fontSize = 32.0f;

		/**
		 * @brief 글리프에 적용할 수평 배율.
		 */
		F32 glyphWidthScale = 1.0f;

		/**
		 * @brief 텍스트 줄 배치에 적용하는 가로 정렬 방식.
		 */
		TextHorizontalAlignment horizontalAlignment = TextHorizontalAlignment::LEFT;

		/**
		 * @brief 텍스트 출력에 적용하는 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 유니코드 코드 포인트로 글리프 정보를 빠르게 조회하는 색인 테이블.
		 */
		std::unordered_map<U32, const FontCharacterData*> characterMap;
	};

	inline const TextureAsset* TextView::GetTexture() const noexcept
	{
		return texture;
	}

	inline void TextView::SetTexture(const TextureAsset* value) noexcept
	{
		texture = value;
	}

	inline const BitmapFontAsset* TextView::GetFont() const noexcept
	{
		return font;
	}

	inline const MaterialAsset* TextView::GetMaterial() const noexcept
	{
		return material;
	}

	inline void TextView::SetMaterial(const MaterialAsset* value) noexcept
	{
		material = value;
	}

	inline const std::string& TextView::GetText() const noexcept
	{
		return text;
	}

	inline void TextView::SetText(std::string value) noexcept
	{
		text = std::move(value);
	}

	inline F32 TextView::GetFontSize() const noexcept
	{
		return fontSize;
	}

	inline void TextView::SetFontSize(F32 value) noexcept
	{
		fontSize = value;
	}

	inline void TextView::SetGlyphWidthScale(F32 value) noexcept
	{
		glyphWidthScale = value;
	}

	inline const ColorRGBA<F32>& TextView::GetColor() const noexcept
	{
		return color;
	}

	inline void TextView::SetColor(const ColorRGBA<F32>& value) noexcept
	{
		color = value;
	}

	inline TextHorizontalAlignment TextView::GetHorizontalAlignment() const noexcept
	{
		return horizontalAlignment;
	}

	inline void TextView::SetHorizontalAlignment(TextHorizontalAlignment value) noexcept
	{
		horizontalAlignment = value;
	}
}
