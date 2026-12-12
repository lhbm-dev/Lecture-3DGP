#include "Precompiled.hpp"
#include "OrthographicsCamera.hpp"

namespace TUK
{
	float OrthographicsCamera::GetOrthographicSize() const
	{
		return orthographicSize;
	}

	void OrthographicsCamera::SetOrthographicSize(float newOrthographicSize)
	{
		orthographicSize = std::max(newOrthographicSize, Mathf::EPSILON);
	}

	Matrix4x4 OrthographicsCamera::GetProjectionMatrix(float aspectRatio) const
	{
		const float validAspectRatio = std::max(aspectRatio, Mathf::EPSILON);
		const float halfHeight = orthographicSize;
		const float halfWidth = halfHeight * validAspectRatio;
		return Matrix4x4::Ortho(-halfWidth, halfWidth, -halfHeight, halfHeight, GetNearClipPlane(), GetFarClipPlane());
	}
}
