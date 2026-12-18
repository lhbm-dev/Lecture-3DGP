/**
 * @file
 * @brief 화면 앵커, 피벗, 오프셋과 크기를 바탕으로 UI 변환을 계산하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "RectTransform.hpp"

#include "../Actors/Transform.hpp"

#include "../Math/Vector3D.hpp"

namespace TUK
{
	void RectTransform::ApplyToTransform(const Vector2D<F32>& viewportSize) noexcept
	{
		Transform* transform = GetTransform();
		if (!transform)
		{
			return;
		}

		const F32 width = (anchorMax.GetX() - anchorMin.GetX()) * viewportSize.GetX() + sizeDelta.GetX();
		const F32 height = (anchorMax.GetY() - anchorMin.GetY()) * viewportSize.GetY() + sizeDelta.GetY();
		const F32 anchorCenterX = (anchorMin.GetX() + anchorMax.GetX() - 1.0f) * 0.5f * viewportSize.GetX();
		const F32 anchorCenterY = (anchorMin.GetY() + anchorMax.GetY() - 1.0f) * 0.5f * viewportSize.GetY();
		const F32 centerX = anchorCenterX + anchoredPosition.GetX() + (0.5f - pivot.GetX()) * width;
		const F32 centerY = anchorCenterY + anchoredPosition.GetY() + (0.5f - pivot.GetY()) * height;
		const F32 currentZ = transform->GetLocalPosition().GetZ();

		transform->SetLocalPosition(Vector3D<F32>(centerX, centerY, currentZ));
		transform->SetLocalScale(Vector3D<F32>(width, height, 1.0f));
	}
}
