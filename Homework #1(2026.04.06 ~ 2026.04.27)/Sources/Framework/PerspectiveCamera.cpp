/**
 * @file
 * @brief 원근 투영 카메라의 시야각 접근과 원근 투영 행렬 계산을 정의합니다.
 */

#include "Precompiled.hpp"
#include "PerspectiveCamera.hpp"

namespace TUK
{
	float PerspectiveCamera::GetFieldOfView() const
	{
		return fieldOfViewDegrees;
	}

	void PerspectiveCamera::SetFieldOfView(float newFieldOfViewDegrees)
	{
		fieldOfViewDegrees = Mathf::Clamp(newFieldOfViewDegrees, 1.0f, 179.0f);
	}

	Matrix4x4 PerspectiveCamera::GetProjectionMatrix(float aspectRatio) const
	{
		const float validAspectRatio = std::max(aspectRatio, Mathf::EPSILON);
		return Matrix4x4::Perspective(fieldOfViewDegrees, validAspectRatio, GetNearClipPlane(), GetFarClipPlane());
	}
}
