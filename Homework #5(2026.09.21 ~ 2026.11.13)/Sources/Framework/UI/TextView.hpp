/**
 * @file
 * @brief 비트맵 글꼴 아틀라스를 사용해 문자열을 배치하고 그리는 UI 텍스트 컴포넌트를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "../Math/ColorRGBA.hpp"

#include "../Objects/Component.hpp"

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
	 * @brief 비트맵 글꼴 아틀라스를 사용해 글리프를 배치하고 그립니다.
	 */
	class TextView final : public Component
	{
	public:
		using Component::Component;

		/**
		 * @brief 해당 렌더링의 후처리 단계에서 호출됩니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void OnPostRender(GPUCommandBuffer& commandBuffer) override;

		/**
		 * @brief 텍스처를 반환합니다.
		 * @return 텍스처 포인터
		 * @retval nullptr 텍스처가 설정되지 않은 경우
		 */
		[[nodiscard]] const TextureAsset* GetTexture() const noexcept;

		/**
		 * @brief 텍스처를 지정합니다.
		 * @param[in] value 새로 설정할 텍스처
		 */
		void SetTexture(const TextureAsset* value) noexcept;

		/**
		 * @brief 글꼴을 반환합니다.
		 * @return 글꼴 포인터
		 * @retval nullptr 글꼴이 설정되지 않은 경우
		 */
		[[nodiscard]] const BitmapFontAsset* GetFont() const noexcept;

		/**
		 * @brief 글꼴을 지정합니다.
		 * @param[in] value 새로 설정할 글꼴
		 */
		void SetFont(const BitmapFontAsset* value) noexcept;

		/**
		 * @brief 해당 텍스트 렌더링에 사용하는 머티리얼을 반환합니다.
		 * @return 해당 텍스트 렌더링에 사용하는 머티리얼을 가리키는 포인터
		 * @retval nullptr 머티리얼이 설정되지 않은 경우
		 */
		[[nodiscard]] const MaterialAsset* GetMaterial() const noexcept;

		/**
		 * @brief 머티리얼을 지정합니다.
		 * @param[in] value 새로 설정할 머티리얼
		 */
		void SetMaterial(const MaterialAsset* value) noexcept;

		/**
		 * @brief 텍스트를 반환합니다.
		 * @return 텍스트 참조
		 */
		[[nodiscard]] const std::string& GetText() const noexcept;

		/**
		 * @brief 텍스트를 지정합니다.
		 * @param[in] value 새로 설정할 텍스트
		 */
		void SetText(std::string value) noexcept;

		/**
		 * @brief 글꼴 크기를 반환합니다.
		 * @return 글꼴 크기
		 */
		[[nodiscard]] F32 GetFontSize() const noexcept;

		/**
		 * @brief 글꼴 크기를 지정합니다.
		 * @param[in] value 새로 설정할 글꼴 크기
		 */
		void SetFontSize(F32 value) noexcept;

		/**
		 * @brief 색상을 반환합니다.
		 * @return 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetColor() const noexcept;

		/**
		 * @brief 색상을 지정합니다.
		 * @param[in] value 새로 설정할 색상
		 */
		void SetColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 수평 정렬을 반환합니다.
		 * @return 수평 정렬
		 */
		[[nodiscard]] TextHorizontalAlignment GetHorizontalAlignment() const noexcept;

		/**
		 * @brief 수평 정렬을 지정합니다.
		 * @param[in] value 새로 설정할 수평 정렬
		 */
		void SetHorizontalAlignment(TextHorizontalAlignment value) noexcept;

	private:
		/**
		 * @brief 유니코드 코드 포인트에 해당하는 글꼴 문자 데이터를 조회합니다.
		 * @param[in] unicode 조회할 문자의 유니코드 코드 포인트
		 * @return 문자 데이터 포인터
		 * @retval nullptr 해당 글꼴에 일치하는 문자 데이터가 없는 경우
		 */
		[[nodiscard]] const FontCharacterData* GetCharacter(U32 unicode) const noexcept;

		/**
		 * @brief 텍스처.
		 */
		const TextureAsset* texture = nullptr;

		/**
		 * @brief 글꼴.
		 */
		const BitmapFontAsset* font = nullptr;

		/**
		 * @brief 해당 텍스트를 그릴 때 사용하는 머티리얼.
		 */
		const MaterialAsset* material = nullptr;

		/**
		 * @brief 텍스트.
		 */
		std::string text = "New Text!";

		/**
		 * @brief 글꼴 크기.
		 */
		F32 fontSize = 32.0f;

		/**
		 * @brief 수평 정렬.
		 */
		TextHorizontalAlignment horizontalAlignment = TextHorizontalAlignment::LEFT;

		/**
		 * @brief 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 유니코드 코드 포인트별 글꼴 문자 데이터 조회 테이블.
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
