/**
 * @file
 * @brief RectTransform 기반 화면 배치와 표시·불투명도 제어 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Widget.hpp"

#include "../Actors/Transform.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "RectTransform.hpp"
#include "UIElement.hpp"

namespace TUK
{
	void Widget::OnStart([[maybe_unused]] SystemContext& context)
	{
		static_cast<void>(GetRectTransform());
	}

	RectTransform* Widget::GetRectTransform()
	{
		if (RectTransform* existing = GetComponent<RectTransform>())
		{
			return existing;
		}

		return AddComponent<RectTransform>();
	}

	void Widget::SetRect(const Vector2D<F32>& position, const Vector2D<F32>& size)
	{
		RectTransform* rect = GetRectTransform();
		rect->SetAnchor(Vector2D<F32>(0.5f, 0.5f));
		rect->SetPivot(Vector2D<F32>(0.5f, 0.5f));
		rect->SetAnchoredPosition(position);
		rect->SetSizeDelta(size);

		Transform* transform = GetTransform();
		transform->SetLocalPosition(Vector3D<F32>(position.GetX(), position.GetY(), transform->GetLocalPosition().GetZ()));
		transform->SetLocalRotation(Quaternion<F32>{});
		transform->SetLocalScale(Vector3D<F32>(size.GetX(), size.GetY(), 1.0f));
	}

	void Widget::SetAnchoredRect(
		const Vector2D<F32>& anchorMinValue,
		const Vector2D<F32>& anchorMaxValue,
		const Vector2D<F32>& pivotValue,
		const Vector2D<F32>& anchoredPositionValue,
		const Vector2D<F32>& sizeDeltaValue)
	{
		RectTransform* rect = GetRectTransform();
		rect->SetAnchorMin(anchorMinValue);
		rect->SetAnchorMax(anchorMaxValue);
		rect->SetPivot(pivotValue);
		rect->SetAnchoredPosition(anchoredPositionValue);
		rect->SetSizeDelta(sizeDeltaValue);
	}

	void Widget::SetVisible(bool visible) noexcept
	{
		SetEnabled(visible);
	}

	void Widget::SetOpacity(F32 opacity) noexcept
	{
		this->opacity = opacity;

		for (ComponentBase* component : GetComponents())
		{
			if (UIElement* element = dynamic_cast<UIElement*>(component))
			{
				ApplyOpacity(*element);
			}
		}
	}

	void Widget::ApplyOpacity(UIElement& element) const noexcept
	{
		if (opacity)
		{
			element.SetOpacity(*opacity);
		}
	}
}
