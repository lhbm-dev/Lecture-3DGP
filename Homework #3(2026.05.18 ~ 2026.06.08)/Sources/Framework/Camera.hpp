/**
 * @file
 * @brief 장면 렌더링 시점과 절두체 컬링을 담당하는 `Camera` 컴포넌트와 상수 레이아웃을 선언합니다.
 */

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
	 * @brief 카메라의 뷰·투영·뷰투영 행렬을 셰이더에 전달하는 상수 레이아웃을 정의합니다.
	 */
	struct alignas(256) CameraConstants final
	{
		/**
		 * @brief 뷰 변환 행렬.
		 */
		Matrix4x4 viewMatrix;

		/**
		 * @brief 투영 변환 행렬.
		 */
		Matrix4x4 projectionMatrix;

		/**
		 * @brief 뷰·투영 결합 행렬.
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
		 * @brief 근거리 클리핑 평면 거리를 반환합니다.
		 * @return 근거리 클리핑 평면 거리
		 */
		[[nodiscard]] float GetNearClipPlane() const;

		/**
		 * @brief 근거리 클리핑 평면 거리를 설정합니다.
		 * @param[in] nearClipPlane 설정할 근거리 클리핑 평면 거리
		 */
		void SetNearClipPlane(float nearClipPlane);

		/**
		 * @brief 원거리 클리핑 평면 거리를 반환합니다.
		 * @return 원거리 클리핑 평면 거리
		 */
		[[nodiscard]] float GetFarClipPlane() const;

		/**
		 * @brief 원거리 클리핑 평면 거리를 설정합니다.
		 * @param[in] farClipPlane 설정할 원거리 클리핑 평면 거리
		 */
		void SetFarClipPlane(float farClipPlane);

		/**
		 * @brief 정규화된 뷰포트 사각형을 반환합니다.
		 * @return 정규화된 뷰포트 사각형 상수 참조
		 */
		[[nodiscard]] const Vector4D& GetViewport() const;

		/**
		 * @brief 정규화된 뷰포트 사각형을 설정합니다.
		 * @param[in] newViewport 클립 공간을 화면 좌표에 매핑할 정규화 뷰포트
		 */
		void SetViewport(const Vector4D& newViewport);

		/**
		 * @brief 투영 유형을 반환합니다.
		 * @return 설정된 투영 유형
		 */
		[[nodiscard]] ProjectionType GetProjectionType() const;

		/**
		 * @brief 투영 유형을 설정합니다.
		 * @param[in] newProjectionType 설정할 투영 유형
		 */
		void SetProjectionType(ProjectionType newProjectionType);

		/**
		 * @brief 수직 시야각(도 단위)을 반환합니다.
		 * @return 수직 시야각 (도 단위)
		 */
		[[nodiscard]] float GetFOV() const;

		/**
		 * @brief 수직 시야각(도 단위)을 설정합니다.
		 * @param[in] newFov 설정할 수직 시야각 (도 단위)
		 */
		void SetFOV(float newFov);

		/**
		 * @brief 직교 투영 절반 높이를 반환합니다.
		 * @return 직교 투영 크기
		 */
		[[nodiscard]] float GetOrthographicSize() const;

		/**
		 * @brief 직교 투영 절반 높이를 설정합니다.
		 * @param[in] newOrthographicSize 설정할 직교 투영 크기
		 */
		void SetOrthographicSize(float newOrthographicSize);

		/**
		 * @brief 렌더링 전 버퍼 초기화 모드를 반환합니다.
		 * @return 설정된 버퍼 초기화 모드
		 */
		[[nodiscard]] ClearType GetClearMode() const;

		/**
		 * @brief 렌더링 전 버퍼 초기화 모드를 설정합니다.
		 * @param[in] clearMode 설정할 버퍼 초기화 모드
		 */
		void SetClearMode(ClearType clearMode);

		/**
		 * @brief 렌더 타깃을 비울 때 사용할 배경 색상을 반환합니다.
		 * @return 초기화 배경 색상 상수 참조
		 */
		[[nodiscard]] const ColorRGBA& GetClearColor() const;

		/**
		 * @brief 렌더 타깃을 비울 때 사용할 배경 색상을 설정합니다.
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
		 * @brief 계산된 월드 공간 시야 절두체를 반환합니다.
		 * @return 시야 절두체 객체 상수 참조
		 */
		[[nodiscard]] const DirectX::BoundingFrustum& GetFrustum() const;

		/**
		 * @brief 현재 변환과 투영 설정에 맞춰 월드 공간 시야 절두체를 갱신합니다.
		 */
		void UpdateFrustum();

		/**
		 * @brief 지정한 구체 충돌체가 현재 시야 절두체와 겹치는지 확인합니다.
		 * @param[in] collider 교차 검사할 구체 충돌체 포인터
		 * @return 시야 절두체 내부 또는 경계 교차 여부
		 */
		[[nodiscard]] bool IsInFrustum(const SphereCollider* collider) const;

		/**
		 * @brief 지정한 육면체 충돌체가 현재 시야 절두체와 겹치는지 확인합니다.
		 * @param[in] collider 교차 검사할 육면체 충돌체 포인터
		 * @return 시야 절두체 내부 또는 경계 교차 여부
		 */
		[[nodiscard]] bool IsInFrustum(const CubeCollider* collider) const;

		/**
		 * @brief 지정한 로컬 경계 상자와 월드 행렬이 현재 시야 절두체와 겹치는지 확인합니다.
		 * @param[in] bounds 로컬 공간 축 정렬 경계 상자
		 * @param[in] worldMatrix 로컬 좌표를 월드 좌표로 변환하는 행렬
		 * @return 시야 절두체 내부 또는 경계 교차 여부
		 */
		[[nodiscard]] bool IsInFrustum(const DirectX::BoundingBox& bounds, const Matrix4x4& worldMatrix) const;

		/**
		 * @brief 화면 좌표를 월드 공간의 3차원 피킹 광선으로 변환합니다.
		 * @param[in] screenPoint 클라이언트 영역 기준 화면 좌표
		 * @param[out] rayOrigin 계산된 광선의 시작 위치
		 * @param[out] rayDir 계산된 광선의 정규화 방향 벡터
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
		 * @brief 정규화된 뷰포트 사각형 (x, y, 너비, 높이).
		 */
		Vector4D viewportRect{ 0.0f, 0.0f, 1.0f, 1.0f };

		/**
		 * @brief 카메라 투영 방식.
		 */
		ProjectionType projectionType{ ProjectionType::PERSPECTIVE };

		/**
		 * @brief 수직 시야각 (도 단위).
		 */
		float fov{ 60.0f };

		/**
		 * @brief 직교 투영 시 화면 절반 높이.
		 */
		float orthographicSize{ 5.0f };

		/**
		 * @brief 렌더링 전 버퍼 초기화 방식.
		 */
		ClearType clearType{ ClearType::SOLID_COLOR };

		/**
		 * @brief 렌더 타깃을 초기화할 색상.
		 */
		ColorRGBA clearColor{ ColorRGBA::GetBlue() };

		/**
		 * @brief 시야 컬링 판정에 사용하는 월드 공간 절두체.
		 */
		DirectX::BoundingFrustum frustum;
	};
}
