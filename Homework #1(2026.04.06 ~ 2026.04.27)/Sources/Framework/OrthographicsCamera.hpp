/**
 * @file
 * @brief 직교 투영 행렬을 생성하는 카메라 컴포넌트를 선언합니다.
 */

#pragma once

#include "Camera.hpp"

namespace TUK
{
	/**
	 * @class OrthographicsCamera
	 * @brief 거리에 따라 크기가 변하지 않는 직교 투영을 제공합니다.
	 */
	class OrthographicsCamera final : public Camera
	{
	public:
		/**
		 * @brief 직교 크기를 반환합니다.
		 * @return 직교 크기
		 */
		[[nodiscard]] float GetOrthographicSize() const;

		/**
		 * @brief 직교 크기를 지정합니다.
		 * @param newOrthographicSize 직교 크기
		 */
		void SetOrthographicSize(float newOrthographicSize);

		/**
		 * @brief 직교 투영 행렬을 반환합니다.
		 * @param aspectRatio 화면 종횡비(너비/높이)
		 * @return 직교 투영 행렬
		 */
		[[nodiscard]] Matrix4x4 GetProjectionMatrix(float aspectRatio) const override;

	private:
		/**
		 * @brief 직교 크기.
		 */
		float orthographicSize{ 5.0f };
	};
}
