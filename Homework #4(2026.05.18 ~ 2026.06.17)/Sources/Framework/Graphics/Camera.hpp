/**
 * @file
 * @brief 월드 렌더링용 시점과 투영 설정을 제공하는 `Camera` 클래스를 선언합니다.
 */

#pragma once

#include <directx/d3dx12.h>

#include "../Core/Common.hpp"

#include "../Entities/Component.hpp"

#include "../Math/Matrix4x4.hpp"

namespace TUK
{
	class Entity;

	/**
	 * @enum CameraClearFlags
	 * @brief 카메라 렌더링 전에 초기화할 버퍼의 범위를 정의합니다.
	 */
	enum class CameraClearFlags : U8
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
		/**
		 * @brief 소유 엔티티 참조로 카메라 컴포넌트를 초기화합니다.
		 * @param[in,out] owner 해당 카메라를 소유하는 엔티티
		 */
		explicit Camera(Entity& owner) noexcept;
		~Camera() noexcept override = default;

		/**
		 * @brief 해당 컴포넌트를 활성화할 때 호출됩니다.
		 */
		void OnEnable() override;

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		void OnDisable() override;

		/**
		 * @brief 렌더링 전 초기화 플래그를 반환합니다.
		 * @return 설정된 초기화 플래그
		 */
		[[nodiscard]] CameraClearFlags GetClearFlags() const noexcept;

		/**
		 * @brief 렌더링 전 초기화 플래그를 설정합니다.
		 * @param[in] value 새로 설정할 초기화 플래그
		 */
		void SetClearFlags(CameraClearFlags value) noexcept;

		/**
		 * @brief 투영 유형을 반환합니다.
		 * @return 투영 유형
		 */
		[[nodiscard]] CameraProjectionType GetProjectionType() const noexcept;

		/**
		 * @brief 투영 유형을 설정합니다.
		 * @param[in] value 새로 설정할 투영 유형
		 */
		void SetProjectionType(CameraProjectionType value) noexcept;

		/**
		 * @brief 뷰포트를 반환합니다.
		 * @return 뷰포트 참조
		 */
		[[nodiscard]] const D3D12_VIEWPORT& GetViewport() const noexcept;

		/**
		 * @brief 뷰포트를 지정합니다.
		 * @param[in] value 새로 설정할 뷰포트
		 */
		void SetViewport(const D3D12_VIEWPORT& value) noexcept;

		/**
		 * @brief 가위 영역 사각형을 반환합니다.
		 * @return 가위 영역 사각형 참조
		 */
		[[nodiscard]] const D3D12_RECT& GetScissorRect() const noexcept;

		/**
		 * @brief 가위 영역 사각형을 지정합니다.
		 * @param[in] value 새로 설정할 가위 영역 사각형
		 */
		void SetScissorRect(const D3D12_RECT& value) noexcept;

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
		 * @brief 렌더링 전 초기화 플래그.
		 */
		CameraClearFlags clearFlags;

		/**
		 * @brief 투영 유형.
		 */
		CameraProjectionType projectionType;

		/**
		 * @brief 시야각.
		 */
		F32 fieldOfView;

		/**
		 * @brief 카메라가 표시할 가장 가까운 경계.
		 */
		F32 nearPlane;

		/**
		 * @brief 카메라가 표시할 가장 먼 경계.
		 */
		F32 farPlane;

		/**
		 * @brief 클립 공간을 화면 좌표에 매핑할 뷰포트.
		 */
		CD3DX12_VIEWPORT viewport;

		/**
		 * @brief 렌더링을 허용하는 화면 사각형.
		 */
		CD3DX12_RECT scissorRect;

		/**
		 * @brief 직교 투영 크기.
		 */
		F32 orthoSize;
	};

	inline Camera::Camera(Entity& owner) noexcept
		: Component(owner)
		, clearFlags(CameraClearFlags::SOLID_COLOR)
		, projectionType(CameraProjectionType::PERSPECTIVE)
		, fieldOfView(60.0f)
		, nearPlane(0.1f)
		, farPlane(1000.0f)
		, viewport(0.0f, 0.0f, 1280.0f, 960.0f)
		, scissorRect(0, 0, 1280, 960)
		, orthoSize(10.0f)
	{
	}

	inline CameraClearFlags Camera::GetClearFlags() const noexcept
	{
		return clearFlags;
	}

	inline void Camera::SetClearFlags(CameraClearFlags value) noexcept
	{
		clearFlags = value;
	}

	inline CameraProjectionType Camera::GetProjectionType() const noexcept
	{
		return projectionType;
	}

	inline void Camera::SetProjectionType(CameraProjectionType value) noexcept
	{
		projectionType = value;
	}

	inline const D3D12_VIEWPORT& Camera::GetViewport() const noexcept
	{
		return viewport;
	}

	inline void Camera::SetViewport(const D3D12_VIEWPORT& value) noexcept
	{
		viewport = CD3DX12_VIEWPORT(value);
	}

	inline const D3D12_RECT& Camera::GetScissorRect() const noexcept
	{
		return scissorRect;
	}

	inline void Camera::SetScissorRect(const D3D12_RECT& value) noexcept
	{
		scissorRect = CD3DX12_RECT(value);
	}
}
