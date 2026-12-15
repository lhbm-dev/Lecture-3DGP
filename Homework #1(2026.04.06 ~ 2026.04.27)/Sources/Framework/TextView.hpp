/**
 * @file
 * @brief 화면에 표시할 문자열과 글꼴·그림자 속성을 관리하는 텍스트 뷰 컴포넌트를 선언합니다.
 */

#pragma once

#include "ColorRGBA.hpp"
#include "Component.hpp"

namespace TUK
{
	/**
	 * @class TextView
	 * @brief 화면에 표시할 텍스트와 배치 속성을 관리합니다.
	 */
	class TextView final : public Component
	{
	public:
		~TextView() override = default;

		/**
		 * @brief 텍스트를 반환합니다.
		 * @return 텍스트 참조
		 */
		[[nodiscard]] const std::wstring& GetText() const;

		/**
		 * @brief 텍스트를 지정합니다.
		 * @param[in] newText 텍스트
		 */
		void SetText(const std::wstring& newText);

		/**
		 * @brief 사각형을 반환합니다.
		 * @return 사각형 참조
		 */
		[[nodiscard]] const RECT& GetRect() const;

		/**
		 * @brief 사각형을 지정합니다.
		 * @param[in] newRect 사각형
		 */
		void SetRect(const RECT& newRect);

		/**
		 * @brief 텍스트 색상을 반환합니다.
		 * @return 텍스트 색상 참조
		 */
		[[nodiscard]] const ColorRGBA& GetTextColor() const;

		/**
		 * @brief 텍스트 색상을 지정합니다.
		 * @param[in] color 색상
		 */
		void SetTextColor(const ColorRGBA& color);

		/**
		 * @brief 그림자 색상을 반환합니다.
		 * @return 그림자 색상 참조
		 */
		[[nodiscard]] const ColorRGBA& GetShadowColor() const;

		/**
		 * @brief 그림자 색상을 지정합니다.
		 * @param[in] color 색상
		 */
		void SetShadowColor(const ColorRGBA& color);

		/**
		 * @brief 그림자 활성 상태에 해당하는지 확인합니다.
		 * @return 텍스트 그림자 표시의 활성화 여부
		 */
		[[nodiscard]] bool IsShadowEnabled() const;

		/**
		 * @brief 그림자 활성 여부를 지정합니다.
		 * @param enabled 텍스트 그림자를 표시하려면 true
		 */
		void SetShadowEnabled(bool enabled);

		/**
		 * @brief 그림자 오프셋을 지정합니다.
		 * @param x 가로 방향 그림자 오프셋
		 * @param y 세로 방향 그림자 오프셋
		 */
		void SetShadowOffset(int x, int y);

		/**
		 * @brief 글꼴 크기를 지정합니다.
		 * @param size 크기
		 */
		void SetFontSize(int size);

		/**
		 * @brief 글꼴 가중치를 지정합니다.
		 * @param weight 글꼴 굵기(GDI 가중치 값)
		 */
		void SetFontWeight(int weight);

		/**
		 * @brief 형식을 지정합니다.
		 * @param newFormat 형식
		 */
		void SetFormat(UINT newFormat);

	protected:
		/**
		 * @brief 해당 렌더링 단계에서 호출됩니다.
		 */
		void OnRender() override;

		/**
		 * @brief 소유 객체에서 해당 컴포넌트의 연결을 해제하기 직전에 호출됩니다.
		 */
		void OnDetach() override;

	private:
		/**
		 * @brief 글꼴을 다시 생성합니다.
		 */
		void RecreateFont();

		/**
		 * @brief 텍스트.
		 */
		std::wstring text{ L"" };

		/**
		 * @brief 사각형.
		 */
		RECT rect{ 0, 0, 0, 0 };

		/**
		 * @brief 텍스트 색상.
		 */
		ColorRGBA textColor{ ColorRGBA::GetWhite() };

		/**
		 * @brief 그림자 색상.
		 */
		ColorRGBA shadowColor{ ColorRGBA::GetBlack() };

		/**
		 * @brief 그림자 활성 여부.
		 */
		bool shadowEnabled{ true };

		/**
		 * @brief 그림자 오프셋.
		 */
		POINT shadowOffset{ 2, 2 };

		/**
		 * @brief 글꼴 크기.
		 */
		int fontSize{ 32 };

		/**
		 * @brief 글꼴 가중치.
		 */
		int fontWeight{ FW_BOLD };

		/**
		 * @brief 형식.
		 */
		UINT format{ DT_TOP | DT_LEFT | DT_SINGLELINE };

		/**
		 * @brief 글꼴.
		 */
		HFONT font{ nullptr };

		/**
		 * @brief 글꼴 재계산 대기 여부.
		 */
		bool isFontDirty{ true };
	};
}
