/**
 * @file
 * @brief 계층 구조와 위치·회전·스케일 변환을 관리하는 변환 컴포넌트를 선언합니다.
 */

#pragma once

#include <span>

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
		Transform() = default;
		~Transform() override = default;

		/**
		 * @brief 해당 컴포넌트를 제거할 때 호출됩니다.
		 */
		void OnDestroy() override;

		/**
		 * @brief 로컬 위치를 반환합니다.
		 * @return 로컬 위치 참조
		 */
		[[nodiscard]] const Vector3D& GetLocalPosition() const noexcept;

		/**
		 * @brief 로컬 위치를 지정합니다.
		 * @param[in] newPosition 부모 기준 로컬 위치
		 */
		void SetLocalPosition(const Vector3D& newPosition);

		/**
		 * @brief 로컬 회전을 반환합니다.
		 * @return 로컬 회전 참조
		 */
		[[nodiscard]] const Quaternion& GetLocalRotation() const noexcept;

		/**
		 * @brief 로컬 회전을 지정합니다.
		 * @param[in] newRotation 부모 기준 로컬 회전
		 */
		void SetLocalRotation(const Quaternion& newRotation);

		/**
		 * @brief 로컬 스케일을 반환합니다.
		 * @return 로컬 스케일 참조
		 */
		[[nodiscard]] const Vector3D& GetLocalScale() const noexcept;

		/**
		 * @brief 로컬 스케일을 지정합니다.
		 * @param[in] newScale 부모 기준 로컬 스케일
		 */
		void SetLocalScale(const Vector3D& newScale);

		/**
		 * @brief 로컬 행렬을 반환합니다.
		 * @return 로컬 행렬
		 */
		[[nodiscard]] Matrix4x4 GetLocalMatrix() const noexcept;

		/**
		 * @brief 월드 위치를 반환합니다.
		 * @return 월드 위치
		 */
		[[nodiscard]] Vector3D GetWorldPosition() const noexcept;

		/**
		 * @brief 월드 위치를 지정합니다.
		 * @param[in] newPosition 월드 공간의 위치
		 */
		void SetWorldPosition(const Vector3D& newPosition);

		/**
		 * @brief 월드 회전을 반환합니다.
		 * @return 월드 회전
		 */
		[[nodiscard]] Quaternion GetWorldRotation() const noexcept;

		/**
		 * @brief 월드 회전을 지정합니다.
		 * @param[in] newRotation 월드 공간의 회전
		 */
		void SetWorldRotation(const Quaternion& newRotation);

		/**
		 * @brief 월드 스케일을 반환합니다.
		 * @return 월드 스케일
		 */
		[[nodiscard]] Vector3D GetWorldScale() const noexcept;

		/**
		 * @brief 월드 스케일을 지정합니다.
		 * @param[in] newScale 월드 스케일
		 */
		void SetWorldScale(const Vector3D& newScale);

		/**
		 * @brief 월드 행렬을 반환합니다.
		 * @return 월드 행렬 참조
		 */
		[[nodiscard]] const Matrix4x4& GetWorldMatrix() const noexcept;

		/**
		 * @brief 월드 행렬을 지정합니다.
		 * @param[in] matrix 행렬
		 */
		void SetWorldMatrix(const Matrix4x4& matrix);

		/**
		 * @brief 변환 계층에서 한 단계 위의 부모를 조회합니다.
		 * @return 부모 변환을 가리키는 비소유 포인터
		 * @retval nullptr 부모가 없는 경우
		 */
		[[nodiscard]] Transform* GetParent() noexcept;

		/**
		 * @brief 변환 계층에서 한 단계 위의 부모를 조회합니다.
		 * @return 부모 변환을 가리키는 비소유 포인터
		 * @retval nullptr 부모가 없는 경우
		 */
		[[nodiscard]] const Transform* GetParent() const noexcept;

		/**
		 * @brief 현재 변환에 연결된 직계 자식을 순회할 수 있도록 제공합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<Transform* const> GetChildren() noexcept;

		/**
		 * @brief 현재 변환에 연결된 직계 자식을 순회할 수 있도록 제공합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<Transform* const> GetChildren() const noexcept;

		/**
		 * @brief 기존 부모와의 연결을 끊고 새 부모의 자식 목록에 등록합니다. 부모가 nullptr이면 루트로 분리합니다.
		 * @param[in] newParent 새 부모 변환, 루트로 분리할 때는 nullptr
		 */
		void SetParent(Transform* const newParent);

	private:
		/**
		 * @brief 변환 정보를 바탕으로 캐시된 행렬을 갱신합니다.
		 */
		void UpdateMatrices();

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

		/**
		 * @brief 변환 계층에 연결된 직계 자식 목록.
		 */
		std::vector<Transform*> children;

		/**
		 * @brief 다음 갱신까지 재사용하는 월드 변환 행렬.
		 */
		Matrix4x4 cachedWorldMatrix{ Matrix4x4::GetIdentity() };
	};
}
