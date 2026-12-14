/**
 * @file
 * @brief 카메라 투영 방식과 뷰·투영 행렬 계산 컴포넌트를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "../Math/ColorRGBA.hpp"
#include "../Math/Matrix4x4.hpp"

#include "../Objects/Component.hpp"

namespace TUK
{
	/**
	 * @enum CameraProjectionType
	 * @brief 카메라에서 사용할 원근 투영 또는 직교 투영을 구분합니다.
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
	class Camera : public Component
	{
	public:
		using Component::Component;

		/**
		 * @brief 해당 컴포넌트를 활성화할 때 호출됩니다.
		 */
		void OnEnable() override;

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		void OnDisable() override;

		/**
		 * @brief 초기화에 사용되는 색상을 반환합니다.
		 * @return 초기화에 사용되는 색상 참조
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetClearColor() const noexcept;

		/**
		 * @brief 초기화에 사용되는 색상을 지정합니다.
		 * @param[in] value 새로 설정할 초기화에 사용되는 색상
		 */
		void SetClearColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 투영 유형을 반환합니다.
		 * @return 투영 유형
		 */
		[[nodiscard]] CameraProjectionType GetProjectionType() const noexcept;

		/**
		 * @brief 투영 유형을 지정합니다.
		 * @param[in] value 새로 설정할 투영 유형
		 */
		void SetProjectionType(CameraProjectionType value) noexcept;

		/**
		 * @brief 시야각을 반환합니다.
		 * @return 시야각
		 */
		[[nodiscard]] F32 GetFieldOfView() const noexcept;

		/**
		 * @brief 시야각을 지정합니다.
		 * @param[in] value 새로 설정할 시야각
		 */
		void SetFieldOfView(F32 value) noexcept;

		/**
		 * @brief 근거리 평면을 반환합니다.
		 * @return 근거리 평면
		 */
		[[nodiscard]] F32 GetNearPlane() const noexcept;

		/**
		 * @brief 근거리 평면을 지정합니다.
		 * @param[in] value 새로 설정할 근거리 평면
		 */
		void SetNearPlane(F32 value) noexcept;

		/**
		 * @brief 원거리 평면을 반환합니다.
		 * @return 원거리 평면
		 */
		[[nodiscard]] F32 GetFarPlane() const noexcept;

		/**
		 * @brief 원거리 평면을 지정합니다.
		 * @param[in] value 새로 설정할 원거리 평면
		 */
		void SetFarPlane(F32 value) noexcept;

		/**
		 * @brief 직교 투영 크기를 반환합니다.
		 * @return 직교 투영 크기
		 */
		[[nodiscard]] F32 GetOrthoSize() const noexcept;

		/**
		 * @brief 직교 투영 크기를 지정합니다.
		 * @param[in] value 새로 설정할 직교 투영 크기
		 */
		void SetOrthoSize(F32 value) noexcept;

		/**
		 * @brief 뷰포트를 반환합니다.
		 * @return 뷰포트 참조
		 */
		[[nodiscard]] const CD3DX12_VIEWPORT& GetViewport() const noexcept;

		/**
		 * @brief 뷰포트를 지정합니다.
		 * @param[in] value 새로 설정할 뷰포트
		 */
		void SetViewport(const CD3DX12_VIEWPORT& value) noexcept;

		/**
		 * @brief 가위 영역 사각형을 반환합니다.
		 * @return 가위 영역 사각형 참조
		 */
		[[nodiscard]] const CD3DX12_RECT& GetScissorRect() const noexcept;

		/**
		 * @brief 가위 영역 사각형을 지정합니다.
		 * @param[in] value 새로 설정할 가위 영역 사각형
		 */
		void SetScissorRect(const CD3DX12_RECT& value) noexcept;

		/**
		 * @brief 뷰 행렬을 반환합니다.
		 * @return 뷰 행렬
		 */
		[[nodiscard]] Matrix4x4<F32> GetViewMatrix() const noexcept;

		/**
		 * @brief 투영 행렬을 반환합니다.
		 * @return 투영 행렬
		 */
		[[nodiscard]] Matrix4x4<F32> GetProjectionMatrix() const noexcept;

	private:
		/**
		 * @brief 렌더 타깃을 초기화할 색상.
		 */
		ColorRGBA<F32> clearColor = ColorRGBA<F32>::GetBlack();

		/**
		 * @brief 투영 유형.
		 */
		CameraProjectionType projectionType = CameraProjectionType::PERSPECTIVE;

		/**
		 * @brief 시야각.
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
		 * @brief 직교 투영 크기.
		 */
		F32 orthoSize = 10.0f;
	};

	inline const ColorRGBA<F32>& Camera::GetClearColor() const noexcept
	{
		return clearColor;
	}

	inline void Camera::SetClearColor(const ColorRGBA<F32>& value) noexcept
	{
		clearColor = value;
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
