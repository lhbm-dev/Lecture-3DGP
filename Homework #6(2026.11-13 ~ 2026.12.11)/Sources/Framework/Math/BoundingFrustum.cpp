/**
 * @file
 * @brief 원근 또는 직교 카메라의 월드 공간 시야 절두체 판정 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "BoundingFrustum.hpp"

#include <cmath>

#include "BoundingBox.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	BoundingFrustum::BoundingFrustum(const Matrix4x4<F32>& viewProjection) noexcept
	{
		const Vector4D<F32> CLIP_X = viewProjection.GetColumn(0);
		const Vector4D<F32> CLIP_Y = viewProjection.GetColumn(1);
		const Vector4D<F32> CLIP_Z = viewProjection.GetColumn(2);
		const Vector4D<F32> CLIP_W = viewProjection.GetColumn(3);

		// Direct3D의 깊이 범위는 0 <= z <= w입니다.
		planes = { CLIP_W + CLIP_X, CLIP_W - CLIP_X, CLIP_W + CLIP_Y, CLIP_W - CLIP_Y, CLIP_Z, CLIP_W - CLIP_Z };
	}

	bool BoundingFrustum::IsOutside(const BoundingBox& bounds) const noexcept
	{
		const Vector3D<F32> CENTER = bounds.GetCenter();
		const Vector3D<F32> EXTENTS = bounds.GetExtents();
		for (const Vector4D<F32>& plane : planes)
		{
			const Vector3D<F32> NORMAL{ plane.GetX(), plane.GetY(), plane.GetZ() };
			const Vector3D<F32> ABS_NORMAL{ std::abs(plane.GetX()), std::abs(plane.GetY()), std::abs(plane.GetZ()) };
			const F32           CENTER_VALUE = NORMAL.Dot(CENTER) + plane.GetW();
			const F32           RADIUS = ABS_NORMAL.Dot(EXTENTS);
			if (CENTER_VALUE < -RADIUS)
			{
				return true;
			}
		}

		return false;
	}
}
