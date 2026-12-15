/**
 * @file
 * @brief 뷰포트·클립 평면과 뷰·투영 행렬 계산을 제공하는 카메라 기반 클래스를 선언합니다.
 */

#pragma once

#include "Component.hpp"
#include "Matrix4x4.hpp"

namespace TUK
{
	/**
	 * @class Camera
	 * @brief 장면을 볼 위치와 투영 변환을 계산합니다.
	 */
	class Camera : public Component
	{
	public:
		/**
		 * @struct Viewport
		 * @brief 렌더링 결과가 매핑되는 화면 영역을 정의합니다.
		 */
		struct Viewport final
		{
			/**
			 * @brief 뷰포트 왼쪽 위 X 좌표.
			 */
			float x;

			/**
			 * @brief 뷰포트 왼쪽 위 Y 좌표.
			 */
			float y;

			/**
			 * @brief 너비.
			 */
			float width;

			/**
			 * @brief 높이.
			 */
			float height;
		};

		/**
		 * @brief 뷰포트를 반환합니다.
		 * @return 뷰포트
		 */
		[[nodiscard]] Viewport GetViewport() const;

		/**
		 * @brief 뷰포트를 지정합니다.
		 * @param[in] newViewport 클립 공간을 화면 좌표에 매핑할 뷰포트
		 */
		void SetViewport(const Viewport& newViewport);

		/**
		 * @brief 뷰포트를 지정합니다.
		 * @param newX 뷰포트 왼쪽 위 X 좌표
		 * @param newY 뷰포트 왼쪽 위 Y 좌표
		 * @param newWidth 뷰포트 너비 비율
		 * @param newHeight 뷰포트 높이 비율
		 */
		void SetViewport(float newX, float newY, float newWidth, float newHeight);

		/**
		 * @brief 근거리 클립 평면을 반환합니다.
		 * @return 근거리 클립 평면
		 */
		[[nodiscard]] float GetNearClipPlane() const;

		/**
		 * @brief 근거리 클립 평면을 지정합니다.
		 * @param newNearClipPlane 근거리 클립 평면
		 */
		void SetNearClipPlane(float newNearClipPlane);

		/**
		 * @brief 원거리 클립 평면을 반환합니다.
		 * @return 원거리 클립 평면
		 */
		[[nodiscard]] float GetFarClipPlane() const;

		/**
		 * @brief 원거리 클립 평면을 지정합니다.
		 * @param newFarClipPlane 원거리 클립 평면
		 */
		void SetFarClipPlane(float newFarClipPlane);

		/**
		 * @brief 뷰 행렬을 반환합니다.
		 * @return 뷰 행렬
		 */
		[[nodiscard]] Matrix4x4 GetViewMatrix() const;

		/**
		 * @brief 뷰 투영 행렬을 반환합니다.
		 * @param aspectRatio 화면 종횡비(너비/높이)
		 * @return 뷰 투영 행렬
		 */
		[[nodiscard]] Matrix4x4 GetViewProjectionMatrix(float aspectRatio) const;

		/**
		 * @brief 투영 행렬을 반환합니다.
		 * @param aspectRatio 화면 종횡비(너비/높이)
		 * @return 투영 행렬
		 */
		[[nodiscard]] virtual Matrix4x4 GetProjectionMatrix(float aspectRatio) const = 0;

		virtual ~Camera() = default;

	protected:
		/**
		 * @brief 소유 객체에 해당 컴포넌트가 연결된 직후 호출됩니다.
		 */
		void OnAttach() override;

		/**
		 * @brief 소유 객체에서 해당 컴포넌트의 연결을 해제하기 직전에 호출됩니다.
		 */
		void OnDetach() override;

	private:
		/**
		 * @brief 클립 공간을 화면 좌표에 매핑할 뷰포트.
		 */
		Viewport viewport{ 0.0f, 0.0f, 1.0f, 1.0f };

		/**
		 * @brief 근거리 클립 평면.
		 */
		float nearClipPlane{ 0.1f };

		/**
		 * @brief 원거리 클립 평면.
		 */
		float farClipPlane{ 100.0f };
	};
}
