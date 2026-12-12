#pragma once

#include <DirectXCollision.h>

#include "ColorRGBA.hpp"
#include "Component.hpp"
#include "Matrix4x4.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	class CubeCollider;
	class Matrix4x4;
	class SphereCollider;
	class Vector2D;
	class Vector3D;
	class Matrix4x4;

	/**
	 * @struct CameraConstants
	 * @brief 카메라 행렬과 조명 값을 셰이더에 전달하는 상수 레이아웃을 정의합니다.
	 */
	struct alignas(256) CameraConstants final
	{
		/**
		 * @brief 뷰 행렬.
		 */
		Matrix4x4 viewMatrix;

		/**
		 * @brief 투영 행렬.
		 */
		Matrix4x4 projectionMatrix;

		/**
		 * @brief 뷰 투영 행렬.
		 */
		Matrix4x4 viewProjectionMatrix;
	};

	/**
	 * @class Camera
	 * @brief 장면을 볼 위치와 투영 변환을 계산합니다.
	 */
	class Camera final : public Component
	{
	public:
		/**
		 * @enum ProjectionType
		 * @brief 카메라의 투영 방식을 정의합니다.
		 */
		enum class ProjectionType
		{
			/**
			 * @brief 거리에 따라 크기가 바뀌는 원근 투영을 의미합니다.
			 */
			PERSPECTIVE,

			/**
			 * @brief 거리에 무관하게 크기를 유지하는 직교 투영을 의미합니다.
			 */
			ORTHOGRAPHIC
		};

		/**
		 * @enum ClearType
		 * @brief 렌더링 전에 비울 버퍼의 범위를 정의합니다.
		 */
		enum class ClearType
		{
			/**
			 * @brief 색상과 깊이 버퍼를 비우는 모드를 의미합니다.
			 */
			SOLID_COLOR,

			/**
			 * @brief 깊이 버퍼만 비우는 모드를 의미합니다.
			 */
			DEPTH_ONLY,

			/**
			 * @brief 기존 버퍼 내용을 보존하는 모드를 의미합니다.
			 */
			NOTHING
		};

		Camera() = default;
		~Camera() override = default;

		/**
		 * @brief 근거리 클립 평면을 반환합니다.
		 * @return 근거리 클립 평면
		 */
		[[nodiscard]] float GetNearClipPlane() const;

		/**
		 * @brief 근거리 클립 평면을 지정합니다.
		 * @param nearClipPlane 근거리 클립 평면
		 */
		void SetNearClipPlane(float nearClipPlane);

		/**
		 * @brief 원거리 클립 평면을 반환합니다.
		 * @return 원거리 클립 평면
		 */
		[[nodiscard]] float GetFarClipPlane() const;

		/**
		 * @brief 원거리 클립 평면을 지정합니다.
		 * @param farClipPlane 원거리 클립 평면
		 */
		void SetFarClipPlane(float farClipPlane);

		/**
		 * @brief 뷰포트를 반환합니다.
		 * @return 뷰포트 참조
		 */
		[[nodiscard]] const Vector4D& GetViewport() const;

		/**
		 * @brief 뷰포트를 지정합니다.
		 * @param[in] newViewport 클립 공간을 화면 좌표에 매핑할 뷰포트
		 */
		void SetViewport(const Vector4D& newViewport);

		/**
		 * @brief 투영 유형을 반환합니다.
		 * @return 투영 유형
		 */
		[[nodiscard]] ProjectionType GetProjectionType() const;

		/**
		 * @brief 투영 유형을 지정합니다.
		 * @param newProjectionType 투영 유형
		 */
		void SetProjectionType(ProjectionType newProjectionType);

		/**
		 * @brief 시야각을 반환합니다.
		 * @return 시야각
		 */
		[[nodiscard]] float GetFOV() const;

		/**
		 * @brief 시야각을 지정합니다.
		 * @param newFov 시야각
		 */
		void SetFOV(float newFov);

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
		 * @brief 초기화 모드를 반환합니다.
		 * @return 초기화 모드
		 */
		[[nodiscard]] ClearType GetClearMode() const;

		/**
		 * @brief 초기화 모드를 지정합니다.
		 * @param clearMode 초기화 모드
		 */
		void SetClearMode(ClearType clearMode);

		/**
		 * @brief 초기화에 사용되는 색상을 반환합니다.
		 * @return 초기화에 사용되는 색상 참조
		 */
		[[nodiscard]] const ColorRGBA& GetClearColor() const;

		/**
		 * @brief 초기화에 사용되는 색상을 지정합니다.
		 * @param[in] newClearColor 렌더 타깃을 초기화할 색상
		 */
		void SetClearColor(const ColorRGBA& newClearColor);

		/**
		 * @brief 뷰 행렬을 반환합니다.
		 * @return 뷰 행렬
		 */
		[[nodiscard]] Matrix4x4 GetViewMatrix() const;

		/**
		 * @brief 투영 행렬을 반환합니다.
		 * @return 투영 행렬
		 */
		[[nodiscard]] Matrix4x4 GetProjectionMatrix() const;

		/**
		 * @brief 뷰 투영 행렬을 반환합니다.
		 * @return 뷰 투영 행렬
		 */
		[[nodiscard]] Matrix4x4 GetViewProjectionMatrix() const;

		/**
		 * @brief `Frustum`를 반환합니다.
		 * @return `Frustum` 참조
		 */
		[[nodiscard]] const DirectX::BoundingFrustum& GetFrustum() const;

		/**
		 * @brief `Frustum`를 갱신합니다.
		 */
		void UpdateFrustum();

		/**
		 * @brief `InFrustum` 상태에 해당하는지 확인합니다.
		 * @param[in] collider `collider`
		 * @return 지정한 대상이 카메라 시야 범위에 걸치는지 여부
		 */
		[[nodiscard]] bool IsInFrustum(const SphereCollider* collider) const;

		/**
		 * @brief `InFrustum` 상태에 해당하는지 확인합니다.
		 * @param[in] collider `collider`
		 * @return 지정한 대상이 카메라 시야 범위에 걸치는지 여부
		 */
		[[nodiscard]] bool IsInFrustum(const CubeCollider* collider) const;

		/**
		 * @brief `InFrustum` 상태에 해당하는지 확인합니다.
		 * @param[in] bounds 경계
		 * @param[in] worldMatrix 로컬 좌표를 월드 좌표로 변환하는 행렬
		 * @return 지정한 대상이 카메라 시야 범위에 걸치는지 여부
		 */
		[[nodiscard]] bool IsInFrustum(const DirectX::BoundingBox& bounds, const Matrix4x4& worldMatrix) const;

		/**
		 * @brief 화면 점 to 광선을 처리합니다.
		 * @param[in] screenPoint 화면 점
		 * @param rayOrigin 광선의 시작 위치
		 * @param rayDir 광선의 방향
		 */
		void ScreenPointToRay(const Vector2D& screenPoint, Vector3D& rayOrigin, Vector3D& rayDir) const;

	protected:
		/**
		 * @brief 해당 컴포넌트를 활성화할 때 호출됩니다.
		 */
		void OnEnable() override;

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		void OnDisable() override;

	private:
		/**
		 * @brief 뷰포트 픽셀 사각형을 반환합니다.
		 * @return 뷰포트 픽셀 사각형
		 */
		[[nodiscard]] Vector4D GetViewportPixelRect() const;

		/**
		 * @brief 카메라가 표시할 가장 가까운 경계.
		 */
		float nearPlane{ 0.1f };

		/**
		 * @brief 카메라가 표시할 가장 먼 경계.
		 */
		float farPlane{ 100.0f };

		/**
		 * @brief 뷰포트 사각형.
		 */
		Vector4D viewportRect{ 0.0f, 0.0f, 1.0f, 1.0f };

		/**
		 * @brief 투영 유형.
		 */
		ProjectionType projectionType{ ProjectionType::PERSPECTIVE };

		/**
		 * @brief 시야각.
		 */
		float fov{ 60.0f };

		/**
		 * @brief 직교 크기.
		 */
		float orthographicSize{ 5.0f };

		/**
		 * @brief 초기화 유형.
		 */
		ClearType clearType{ ClearType::SOLID_COLOR };

		/**
		 * @brief 렌더 타깃을 초기화할 색상.
		 */
		ColorRGBA clearColor{ ColorRGBA::GetBlue() };

		/**
		 * @brief `frustum`.
		 */
		DirectX::BoundingFrustum frustum;
	};
}
