#pragma once

#include <array>

#include "../Core/Types.hpp"

#include "Matrix4x4.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	class BoundingBox;

	/**
	 * @class BoundingFrustum
	 * @brief 원근 또는 직교 카메라의 월드 공간 가시 영역을 정의합니다.
	 */
	class BoundingFrustum
	{
	public:
		/**
		 * @brief 월드 좌표를 Direct3D 클립 좌표로 변환하는 행렬에서 경계 평면을 추출합니다.
		 * @param viewProjection 행 벡터 규약의 뷰 행렬과 투영 행렬의 곱
		 */
		explicit BoundingFrustum(const Matrix4x4<F32>& viewProjection) noexcept;

		/**
		 * @brief 지정한 월드 경계 상자가 프러스텀 바깥에 완전히 놓였는지 판정합니다.
		 * @param bounds 검사할 월드 공간 축 정렬 경계 상자
		 * @return 한 평면의 바깥에 상자 전체가 놓인 경우 참
		 */
		[[nodiscard]] bool IsOutside(const BoundingBox& bounds) const noexcept;

	private:
		/**
		 * @brief 안쪽을 향하는 왼쪽, 오른쪽, 아래쪽, 위쪽, 근거리, 원거리 평면.
		 */
		std::array<Vector4D<F32>, 6> planes;
	};
}
