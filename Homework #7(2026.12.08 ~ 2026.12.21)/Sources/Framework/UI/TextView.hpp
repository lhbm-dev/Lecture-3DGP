/**
 * @file
 * @brief 비트맵 글꼴 기반 텍스트 컴포넌트와 가로 정렬 방식을 선언합니다.
 */

#pragma once

#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

#include "../Core/Types.hpp"

#include "UIElement.hpp"

namespace TUK
{
	class BitmapFontAsset;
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
	class TextView final : public UIElement
	{
	public:
		using UIElement::UIElement;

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
		 * @brief 지정한 문자열로 화면에 표시할 텍스트를 설정합니다.
		 * @param[in] value 새로 설정할 UTF-8 문자열
		 */
		void SetText(std::string_view value) noexcept;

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
		 * @brief 글리프에 적용 중인 수평 배율을 반환합니다.
		 * @return 글리프 가로 배율
		 */
		[[nodiscard]] F32 GetGlyphWidthScale() const noexcept;

		/**
		 * @brief 글리프의 너비, 가로 오프셋과 자간에 적용할 배율을 설정합니다.
		 * @param[in] value 기존 글리프 폭 대비 양수 배율
		 */
		void SetGlyphWidthScale(F32 value) noexcept;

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

		/**
		 * @brief 현재 설정된 글꼴과 배율로 지정한 문자열의 최대 줄 가로 폭(픽셀)을 계산합니다.
		 * @param[in] value 폭을 측정할 UTF-8 문자열
		 * @param[in] targetFontSize 측정에 사용할 글꼴 크기(0 이하이면 현재 글꼴 크기 사용)
		 * @return 픽셀 단위의 최대 줄 가로 폭
		 */
		[[nodiscard]] F32 MeasureTextWidth(std::string_view value, F32 targetFontSize = 0.0f) const noexcept;

		/**
		 * @brief 현재 텍스트 문자열의 최대 줄 가로 폭(픽셀)을 계산합니다.
		 * @param[in] targetFontSize 측정에 사용할 글꼴 크기(0 이하이면 현재 글꼴 크기 사용)
		 * @return 픽셀 단위의 최대 줄 가로 폭
		 */
		[[nodiscard]] F32 MeasureTextWidth(F32 targetFontSize = 0.0f) const noexcept;

	protected:
		/**
		 * @brief 텍스처, 글꼴과 출력 문자열이 모두 준비되어 렌더링할 수 있는지 확인합니다.
		 * @return 텍스트 렌더링에 필요한 리소스가 유효하면 참
		 */
		[[nodiscard]] bool CanRender() const noexcept override;

		/**
		 * @brief 글리프 쿼드를 배치해 GPU 명령 버퍼에 기록합니다.
		 * @param[in,out] context 렌더링 서브시스템에 접근할 시스템 컨텍스트
		 */
		void OnRenderUI(
			SystemContext& context,
			GPUCommandBuffer& commandBuffer,
			const Vector2D<F32>& viewportSize) override;

		/**
		 * @brief 글리프의 픽셀 크기를 유지하도록 월드 행렬을 정규화합니다.
		 * @return 가로·세로 크기 성분을 정규화한 월드 행렬
		 */
		[[nodiscard]] Matrix4x4<F32> GetRenderWorldMatrix() const noexcept override;

	private:
		/**
		 * @brief 지정한 유니코드 코드 포인트에 대응하는 글리프 정보를 찾습니다.
		 * @param[in] unicode 조회할 문자의 유니코드 코드 포인트
		 * @return 대응하는 글리프 정보 포인터
		 * @retval nullptr 글꼴에 해당 코드 포인트의 글리프가 없는 경우
		 */
		[[nodiscard]] const FontCharacterData* GetCharacter(U32 unicode) const noexcept;

		/**
		 * @brief 지정한 시작 위치부터 한 줄의 가로 정렬 기준 시작 X 좌표를 계산합니다.
		 * @param[in] startIndex 줄이 시작되는 바이트 인덱스
		 * @param[in] horizontalScale 글리프 가로 배율이 반영된 크기 배율
		 * @param[in] scaleX 텍스트 영역의 가로 크기
		 * @return 로컬 기준 줄 시작 X 좌표
		 */
		[[nodiscard]] F32 ComputeLineStartX(
			USize startIndex,
			F32 horizontalScale,
			F32 fallbackAdvance,
			F32 scaleX) const noexcept;

		/**
		 * @brief 줄 하나의 가로 길이를 계산하고 다음 줄 시작 위치로 이동합니다.
		 * @param[in] value 측정할 문자열
		 * @param[in,out] index 문자열 안의 현재 바이트 위치
		 * @param[in] horizontalScale 글리프의 가로 배율
		 * @param[in] fallbackAdvance 글리프가 없을 때 비울 너비
		 * @return 해당 줄의 픽셀 너비
		 */
		[[nodiscard]] F32 MeasureLineWidth(
			std::string_view value,
			USize& index,
			F32 horizontalScale,
			F32 fallbackAdvance) const noexcept;

		/**
		 * @brief 글자를 그릴 때 사용할 비트맵 글꼴 아틀라스 텍스처.
		 */
		const TextureAsset* texture = nullptr;

		/**
		 * @brief 글리프 메트릭과 배치 정보를 제공하는 비트맵 글꼴 에셋.
		 */
		const BitmapFontAsset* font = nullptr;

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

	inline const std::string& TextView::GetText() const noexcept
	{
		return text;
	}

	inline void TextView::SetText(std::string value) noexcept
	{
		text = std::move(value);
	}

	inline void TextView::SetText(std::string_view value) noexcept
	{
		text.assign(value);
	}

	inline F32 TextView::GetFontSize() const noexcept
	{
		return fontSize;
	}

	inline void TextView::SetFontSize(F32 value) noexcept
	{
		fontSize = value;
	}

	inline F32 TextView::GetGlyphWidthScale() const noexcept
	{
		return glyphWidthScale;
	}

	inline void TextView::SetGlyphWidthScale(F32 value) noexcept
	{
		glyphWidthScale = value > 0.0f ? value : 1.0f;
	}

	inline TextHorizontalAlignment TextView::GetHorizontalAlignment() const noexcept
	{
		return horizontalAlignment;
	}

	inline void TextView::SetHorizontalAlignment(TextHorizontalAlignment value) noexcept
	{
		horizontalAlignment = value;
	}

	inline F32 TextView::MeasureTextWidth(F32 targetFontSize) const noexcept
	{
		return MeasureTextWidth(text, targetFontSize);
	}
}
