/**
 * @file
 * @brief RectTransform 기반 화면 배치와 표시·불투명도 제어 인터페이스를 제공하는 UI 액터 기반 클래스를 선언합니다.
 */

#pragma once

#include <optional>

#include "../Actors/Actor.hpp"

#include "../Core/Types.hpp"

#include "../Math/Vector2D.hpp"

namespace TUK
{
	class RectTransform;
	class UIElement;

	/**
	 * @class Widget
	 * @brief RectTransform을 통해 화면 배치, 표시 상태와 불투명도를 관리하는 UI 액터 기반 클래스입니다.
	 */
	class Widget : public Actor
	{
	public:
		using Actor::Actor;

		/**
		 * @brief 첫 갱신 직전에 RectTransform 컴포넌트를 준비하고 설정된 배치 값을 반영합니다.
		 * @param[in,out] context 현재 프레임의 시스템 컨텍스트
		 */
		void OnStart(SystemContext& context) override;

		/**
		 * @brief 소유 액터의 RectTransform을 반환하며 없으면 생성해 부착합니다.
		 * @return UI 배치를 담당하는 RectTransform 포인터
		 */
		[[nodiscard]] RectTransform* GetRectTransform();

		/**
		 * @brief 화면 중앙 기준 픽셀 위치와 크기로 UI 사각형 배치를 설정합니다.
		 * @param[in] position 화면 중앙 기준 픽셀 위치
		 * @param[in] size 픽셀 단위 가로·세로 크기
		 */
		void SetRect(const Vector2D<F32>& position, const Vector2D<F32>& size);

		/**
		 * @brief 정규화된 앵커·피벗과 오프셋·크기로 UI 사각형 배치를 설정합니다.
		 * @param[in] anchorMinValue 정규화된 최소 앵커 좌표
		 * @param[in] anchorMaxValue 정규화된 최대 앵커 좌표
		 * @param[in] pivotValue 정규화된 피벗 좌표
		 * @param[in] anchoredPositionValue 앵커 기준 픽셀 오프셋
		 * @param[in] sizeDeltaValue 앵커 영역 대비 크기 변화량(픽셀)
		 */
		void SetAnchoredRect(
			const Vector2D<F32>& anchorMinValue,
			const Vector2D<F32>& anchorMaxValue,
			const Vector2D<F32>& pivotValue,
			const Vector2D<F32>& anchoredPositionValue,
			const Vector2D<F32>& sizeDeltaValue);

		/**
		 * @brief 해당 위젯의 화면 표시 여부를 설정합니다.
		 * @param[in] visible 표시하려면 참, 숨기려면 거짓
		 */
		virtual void SetVisible(bool visible) noexcept;

		/**
		 * @brief 해당 위젯이 포함하는 UI 요소의 불투명도를 설정합니다.
		 * @param[in] opacity 0과 1 사이의 불투명도
		 */
		virtual void SetOpacity(F32 opacity) noexcept;

	protected:
		/**
		 * @brief 위젯에 불투명도가 지정된 경우 지정한 요소에 적용합니다.
		 * @param[in,out] element 불투명도를 적용할 화면 요소
		 */
		void ApplyOpacity(UIElement& element) const noexcept;

	private:
		/**
		 * @brief 위젯에서 명시적으로 지정한 불투명도.
		 */
		std::optional<F32> opacity;
	};
}
