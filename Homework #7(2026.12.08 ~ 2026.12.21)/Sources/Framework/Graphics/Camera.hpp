/**
 * @file
 * @brief 카메라 투영 방식과 월드 카메라 컴포넌트를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Math/BoundingFrustum.hpp"
#include "../Math/ColorRGBA.hpp"
#include "../Math/Matrix4x4.hpp"

#include "../Actors/ComponentBase.hpp"

namespace TUK
{
	/**
	 * @enum CameraProjectionType
	 * @brief 카메라가 사용하는 원근 투영과 직교 투영 방식을 정의합니다.
	 */
	enum class CameraProjectionType : U8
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
	 * @class Camera
	 * @brief 월드 렌더링에 필요한 뷰·투영 행렬과 화면 영역을 제공합니다.
	 */
	class Camera : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 해당 컴포넌트를 활성화할 때 호출됩니다.
		 */
		void OnEnable(SystemContext&) override;

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		void OnDisable(SystemContext&) override;

		/**
		 * @brief 초기화에 사용되는 색상을 반환합니다.
		 * @return 렌더링을 시작할 때 렌더 타깃을 채우는 색상
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetClearColor() const noexcept;

		/**
		 * @brief 지정한 색상으로 카메라의 렌더 타깃 초기화 색상을 설정합니다.
		 * @param[in] value 렌더 타깃을 초기화할 때 채울 색상
		 */
		void SetClearColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 화면 가장자리 블러의 현재 강도를 반환합니다.
		 * @return 0부터 1 사이의 블러 강도
		 */
		[[nodiscard]] F32 GetEdgeBlurStrength() const noexcept;

		/**
		 * @brief 지정한 강도로 화면 가장자리 블러를 설정합니다.
		 * @param[in] value 0부터 1 사이의 블러 강도
		 */
		void SetEdgeBlurStrength(F32 value) noexcept;

		/**
		 * @brief 해당 카메라의 렌더링에 방향광 그림자를 적용하는지 확인합니다.
		 * @return 방향광 그림자가 활성화되어 있으면 참
		 */
		[[nodiscard]] bool IsDirectionalShadowsEnabled() const noexcept;

		/**
		 * @brief 해당 카메라의 렌더링에 방향광 그림자를 적용할지 설정합니다.
		 * @param[in] value 방향광 그림자를 적용하려면 참
		 */
		void SetDirectionalShadowsEnabled(bool value) noexcept;

		/**
		 * @brief 투영 유형을 반환합니다.
		 * @return 카메라에 설정된 투영 방식
		 */
		[[nodiscard]] CameraProjectionType GetProjectionType() const noexcept;

		/**
		 * @brief 지정한 방식으로 카메라의 투영을 설정합니다.
		 * @param[in] value 카메라에 적용할 투영 방식
		 */
		void SetProjectionType(CameraProjectionType value) noexcept;

		/**
		 * @brief 시야각을 반환합니다.
		 * @return 원근 투영에서 사용하는 세로 시야각
		 */
		[[nodiscard]] F32 GetFieldOfView() const noexcept;

		/**
		 * @brief 지정한 각도로 원근 투영의 세로 시야각을 설정합니다.
		 * @param[in] value 원근 투영에 사용할 세로 시야각
		 */
		void SetFieldOfView(F32 value) noexcept;

		/**
		 * @brief 근거리 평면을 반환합니다.
		 * @return 카메라에서 근거리 절단면까지의 거리
		 */
		[[nodiscard]] F32 GetNearPlane() const noexcept;

		/**
		 * @brief 지정한 거리로 카메라의 근거리 절단면을 설정합니다.
		 * @param[in] value 카메라에서 근거리 절단면까지의 거리
		 */
		void SetNearPlane(F32 value) noexcept;

		/**
		 * @brief 원거리 평면을 반환합니다.
		 * @return 카메라에서 원거리 절단면까지의 거리
		 */
		[[nodiscard]] F32 GetFarPlane() const noexcept;

		/**
		 * @brief 지정한 거리로 카메라의 원거리 절단면을 설정합니다.
		 * @param[in] value 카메라에서 원거리 절단면까지의 거리
		 */
		void SetFarPlane(F32 value) noexcept;

		/**
		 * @brief 직교 투영 크기를 반환합니다.
		 * @return 직교 투영이 표시하는 세로 범위의 높이
		 */
		[[nodiscard]] F32 GetOrthoSize() const noexcept;

		/**
		 * @brief 지정한 높이로 직교 투영의 세로 범위를 설정합니다.
		 * @param[in] value 직교 투영에 표시할 세로 범위의 높이
		 */
		void SetOrthoSize(F32 value) noexcept;

		/**
		 * @brief 뷰포트를 반환합니다.
		 * @return 투영 결과를 배치할 렌더 타깃 영역
		 */
		[[nodiscard]] const CD3DX12_VIEWPORT& GetViewport() const noexcept;

		/**
		 * @brief 지정한 영역에 투영 결과가 배치되도록 뷰포트를 설정합니다.
		 * @param[in] value 투영 결과를 배치할 렌더 타깃 영역
		 */
		void SetViewport(const CD3DX12_VIEWPORT& value) noexcept;

		/**
		 * @brief 렌더링을 허용하는 시저 사각형을 반환합니다.
		 * @return 렌더링을 허용하는 렌더 타깃 내 시저 사각형
		 */
		[[nodiscard]] const CD3DX12_RECT& GetScissorRect() const noexcept;

		/**
		 * @brief 지정한 사각형 내부에만 그리도록 시저 사각형을 설정합니다.
		 * @param[in] value 렌더링을 허용할 렌더 타깃 내 시저 사각형
		 */
		void SetScissorRect(const CD3DX12_RECT& value) noexcept;

		/**
		 * @brief 월드 좌표를 카메라 공간으로 변환하는 뷰 행렬을 반환합니다.
		 * @return 월드 좌표를 카메라 공간으로 변환하는 행렬
		 */
		[[nodiscard]] Matrix4x4<F32> GetViewMatrix() const noexcept;

		/**
		 * @brief 카메라 공간 좌표를 클립 공간으로 변환하는 투영 행렬을 반환합니다.
		 * @return 카메라 공간 좌표를 클립 공간으로 변환하는 행렬
		 */
		[[nodiscard]] Matrix4x4<F32> GetProjectionMatrix() const noexcept;

		/**
		 * @brief 현재 카메라 설정으로 월드 공간 시야 절두체를 계산합니다.
		 * @pre 뷰포트의 너비와 높이가 0보다 커야 합니다.
		 * @return 현재 카메라의 월드 공간 시야 절두체
		 */
		[[nodiscard]] BoundingFrustum GetFrustum() const noexcept;

		/**
		 * @brief 렌더링에 사용한 카메라 행렬로 월드 공간 시야 절두체를 계산합니다.
		 * @param[in] view 월드 좌표를 뷰 좌표로 변환하는 행렬
		 * @param[in] projection 뷰 좌표를 Direct3D 클립 좌표로 변환하는 행렬
		 * @return 지정한 카메라 행렬에 해당하는 월드 공간 시야 절두체
		 */
		[[nodiscard]] static BoundingFrustum CreateFrustum(
			const Matrix4x4<F32>& view,
			const Matrix4x4<F32>& projection) noexcept;

	private:
		/**
		 * @brief 렌더 타깃을 초기화할 색상.
		 */
		ColorRGBA<F32> clearColor = ColorRGBA<F32>::GetBlack();

		/**
		 * @brief 카메라가 사용하는 투영 방식.
		 */
		CameraProjectionType projectionType = CameraProjectionType::PERSPECTIVE;

		/**
		 * @brief 방향광 그림자 적용 여부.
		 */
		bool directionalShadowsEnabled = true;

		/**
		 * @brief 원근 투영에 사용하는 세로 시야각.
		 */
		F32 fieldOfView = 60.0f;

		/**
		 * @brief 카메라가 표시할 가장 가까운 경계.
		 */
		F32 nearPlane = 0.1f;

		/**
		 * @brief 카메라가 표시할 가장 먼 경계.
		 */
		F32 farPlane = 1000.0f;

		/**
		 * @brief 클립 공간을 화면 좌표에 매핑할 뷰포트.
		 */
		CD3DX12_VIEWPORT viewport{ 0.0f, 0.0f, 800.0f, 600.0f };

		/**
		 * @brief 렌더링을 허용하는 화면 사각형.
		 */
		CD3DX12_RECT scissorRect{ 0, 0, 800, 600 };

		/**
		 * @brief 직교 투영이 표시하는 세로 범위의 높이.
		 */
		F32 orthoSize = 10.0f;

		/**
		 * @brief 화면 가장자리에 적용할 블러 강도.
		 */
		F32 edgeBlurStrength = 0.0f;
	};

	inline const ColorRGBA<F32>& Camera::GetClearColor() const noexcept
	{
		return clearColor;
	}

	inline void Camera::SetClearColor(const ColorRGBA<F32>& value) noexcept
	{
		clearColor = value;
	}

	inline F32 Camera::GetEdgeBlurStrength() const noexcept
	{
		return edgeBlurStrength;
	}

	inline void Camera::SetEdgeBlurStrength(F32 value) noexcept
	{
		edgeBlurStrength = value;
	}

	inline CameraProjectionType Camera::GetProjectionType() const noexcept
	{
		return projectionType;
	}

	inline void Camera::SetProjectionType(CameraProjectionType value) noexcept
	{
		projectionType = value;
	}

	inline F32 Camera::GetFieldOfView() const noexcept
	{
		return fieldOfView;
	}

	inline void Camera::SetFieldOfView(F32 value) noexcept
	{
		fieldOfView = value;
	}

	inline F32 Camera::GetNearPlane() const noexcept
	{
		return nearPlane;
	}

	inline void Camera::SetNearPlane(F32 value) noexcept
	{
		nearPlane = value;
	}

	inline F32 Camera::GetFarPlane() const noexcept
	{
		return farPlane;
	}

	inline void Camera::SetFarPlane(F32 value) noexcept
	{
		farPlane = value;
	}

	inline F32 Camera::GetOrthoSize() const noexcept
	{
		return orthoSize;
	}

	inline void Camera::SetOrthoSize(F32 value) noexcept
	{
		orthoSize = value;
	}

	inline const CD3DX12_VIEWPORT& Camera::GetViewport() const noexcept
	{
		return viewport;
	}

	inline void Camera::SetViewport(const CD3DX12_VIEWPORT& value) noexcept
	{
		viewport = CD3DX12_VIEWPORT(value);
	}

	inline const CD3DX12_RECT& Camera::GetScissorRect() const noexcept
	{
		return scissorRect;
	}

	inline void Camera::SetScissorRect(const CD3DX12_RECT& value) noexcept
	{
		scissorRect = CD3DX12_RECT(value);
	}
}
