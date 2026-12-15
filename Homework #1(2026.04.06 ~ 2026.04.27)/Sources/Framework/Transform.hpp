/**
 * @file
 * @brief 계층 구조와 위치·회전·스케일 변환을 관리하는 변환 컴포넌트를 선언합니다.
 */

#pragma once

#include "Component.hpp"
#include "Matrix4x4.hpp"
#include "Quaternion.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	/**
	 * @class Transform
	 * @brief 객체의 위치, 회전과 스케일에서 변환 행렬을 계산합니다.
	 */
	class Transform final : public Component
	{
	public:
		virtual ~Transform() = default;

		/**
		 * @brief 로컬 위치를 반환합니다.
		 * @return 로컬 위치 참조
		 */
		[[nodiscard]] const Vector3D& GetLocalPosition() const;

		/**
		 * @brief 로컬 위치를 지정합니다.
		 * @param[in] newPosition 부모 기준 로컬 위치
		 */
		void SetLocalPosition(const Vector3D& newPosition);

		/**
		 * @brief 로컬 회전을 반환합니다.
		 * @return 로컬 회전 참조
		 */
		[[nodiscard]] const Quaternion& GetLocalRotation() const;

		/**
		 * @brief 로컬 회전을 지정합니다.
		 * @param[in] newRotation 부모 기준 로컬 회전
		 */
		void SetLocalRotation(const Quaternion& newRotation);

		/**
		 * @brief 로컬 스케일을 반환합니다.
		 * @return 로컬 스케일 참조
		 */
		[[nodiscard]] const Vector3D& GetLocalScale() const;

		/**
		 * @brief 로컬 스케일을 지정합니다.
		 * @param[in] newScale 부모 기준 로컬 스케일
		 */
		void SetLocalScale(const Vector3D& newScale);

		/**
		 * @brief 월드 위치를 반환합니다.
		 * @return 월드 위치
		 */
		[[nodiscard]] Vector3D GetWorldPosition() const;

		/**
		 * @brief 월드 위치를 지정합니다.
		 * @param[in] newPosition 월드 공간의 위치
		 */
		void SetWorldPosition(const Vector3D& newPosition);

		/**
		 * @brief 월드 회전을 반환합니다.
		 * @return 월드 회전
		 */
		[[nodiscard]] Quaternion GetWorldRotation() const;

		/**
		 * @brief 월드 회전을 지정합니다.
		 * @param[in] newRotation 월드 공간의 회전
		 */
		void SetWorldRotation(const Quaternion& newRotation);

		/**
		 * @brief 월드 스케일을 반환합니다.
		 * @return 월드 스케일
		 */
		[[nodiscard]] Vector3D GetWorldScale() const;

		/**
		 * @brief 월드 스케일을 지정합니다.
		 * @param[in] newScale 월드 스케일
		 */
		void SetWorldScale(const Vector3D& newScale);

		/**
		 * @brief 변환 계층에서 한 단계 위의 부모를 조회합니다.
		 * @return 부모 변환을 가리키는 비소유 포인터
		 * @retval nullptr 부모가 없는 경우
		 */
		[[nodiscard]] Transform* GetParent();

		/**
		 * @brief 변환 계층에서 한 단계 위의 부모를 조회합니다.
		 * @return 부모 변환을 가리키는 비소유 포인터
		 * @retval nullptr 부모가 없는 경우
		 */
		[[nodiscard]] const Transform* GetParent() const;

		/**
		 * @brief 로컬 행렬을 반환합니다.
		 * @return 로컬 행렬
		 */
		[[nodiscard]] Matrix4x4 GetLocalMatrix() const;

		/**
		 * @brief 월드 행렬을 반환합니다.
		 * @return 월드 행렬
		 */
		[[nodiscard]] Matrix4x4 GetWorldMatrix() const;

	private:
		/**
		 * @brief 부모 변환을 기준으로 한 해당 객체의 위치.
		 */
		Vector3D position{ Vector3D::GetZero() };

		/**
		 * @brief 부모 변환을 기준으로 한 해당 객체의 회전.
		 */
		Quaternion rotation{ Quaternion::GetIdentity() };

		/**
		 * @brief 부모 변환을 기준으로 한 해당 객체의 축별 스케일.
		 */
		Vector3D scale{ Vector3D::GetOne() };

		/**
		 * @brief 변환 계층에서 바로 위에 연결된 부모 변환.
		 */
		Transform* parent{ nullptr };
	};
}
