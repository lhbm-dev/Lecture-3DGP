/**
 * @file
 * @brief 원근 투영 행렬을 생성하는 카메라 컴포넌트를 선언합니다.
 */

#pragma once

#include "Camera.hpp"

namespace TUK
{
	/**
	 * @class PerspectiveCamera
	 * @brief 거리가 멀수록 작게 표시하는 원근 투영을 제공합니다.
	 */
	class PerspectiveCamera final : public Camera
	{
	public:
		/**
		 * @brief 시야각을 반환합니다.
		 * @return 시야각
		 */
		[[nodiscard]] float GetFieldOfView() const;

		/**
		 * @brief 시야각을 지정합니다.
		 * @param newFieldOfViewDegrees 시야각 도 단위
		 */
		void SetFieldOfView(float newFieldOfViewDegrees);

		/**
		 * @brief 원근 투영 행렬을 반환합니다.
		 * @param aspectRatio 화면 종횡비(너비/높이)
		 * @return 원근 투영 행렬
		 */
		[[nodiscard]] Matrix4x4 GetProjectionMatrix(float aspectRatio) const override;

	private:
		/**
		 * @brief 수직 시야각(도 단위).
		 */
		float fieldOfViewDegrees{ 60.0f };
	};
}
