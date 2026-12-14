/**
 * @file
 * @brief 엔티티의 계층적 위치·회전·스케일 변환을 담당하는 `Transform` 클래스를 선언합니다.
 */

#pragma once

#include <span>
#include <vector>

#include "../Core/Common.hpp"

#include "../Math/Matrix4x4.hpp"
#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "Component.hpp"

namespace TUK
{
	class Entity;

	/**
	 * @class Transform
	 * @brief 부모·자식 계층을 따라 로컬 위치, 회전과 크기를 월드 변환으로 합성합니다.
	 */
	class Transform : public Component
	{
	public:
		using Component::Component;

		/**
		 * @brief 로컬 위치를 반환합니다.
		 * @return 로컬 위치 참조
		 */
		[[nodiscard]] const Vector3D<F32>& GetLocalPosition() const noexcept;

		/**
		 * @brief 로컬 위치를 지정합니다.
		 * @param[in] position 부모 기준 로컬 위치
		 */
		void SetLocalPosition(const Vector3D<F32>& position) noexcept;

		/**
		 * @brief 로컬 회전을 반환합니다.
		 * @return 로컬 회전 참조
		 */
		[[nodiscard]] const Quaternion<F32>& GetLocalRotation() const noexcept;

		/**
		 * @brief 로컬 회전을 지정합니다.
		 * @param[in] rotation 부모 기준 로컬 회전
		 */
		void SetLocalRotation(const Quaternion<F32>& rotation) noexcept;

		/**
		 * @brief 로컬 스케일을 반환합니다.
		 * @return 로컬 스케일 참조
		 */
		[[nodiscard]] const Vector3D<F32>& GetLocalScale() const noexcept;

		/**
		 * @brief 로컬 스케일을 지정합니다.
		 * @param[in] scale 부모 기준 로컬 스케일
		 */
		void SetLocalScale(const Vector3D<F32>& scale) noexcept;

		/**
		 * @brief 월드 위치를 반환합니다.
		 * @return 월드 위치
		 */
		[[nodiscard]] Vector3D<F32> GetWorldPosition() const noexcept;

		/**
		 * @brief 월드 위치를 지정합니다.
		 * @param[in] position 월드 공간의 위치
		 */
		void SetWorldPosition(const Vector3D<F32>& position) noexcept;

		/**
		 * @brief 월드 회전을 반환합니다.
		 * @return 월드 회전
		 */
		[[nodiscard]] Quaternion<F32> GetWorldRotation() const noexcept;

		/**
		 * @brief 월드 회전을 지정합니다.
		 * @param[in] rotation 월드 공간의 회전
		 */
		void SetWorldRotation(const Quaternion<F32>& rotation) noexcept;

		/**
		 * @brief 월드 스케일을 반환합니다.
		 * @return 월드 스케일
		 */
		[[nodiscard]] Vector3D<F32> GetWorldScale() const noexcept;

		/**
		 * @brief 월드 스케일을 지정합니다.
		 * @param[in] scale 월드 스케일
		 */
		void SetWorldScale(const Vector3D<F32>& scale) noexcept;

		/**
		 * @brief 로컬 행렬을 반환합니다.
		 * @return 로컬 행렬
		 */
		[[nodiscard]] Matrix4x4<F32> GetLocalMatrix() const noexcept;

		/**
		 * @brief 로컬 행렬을 지정합니다.
		 * @param[in] matrix 행렬
		 */
		void SetLocalMatrix(const Matrix4x4<F32>& matrix) noexcept;

		/**
		 * @brief 월드 행렬을 반환합니다.
		 * @return 월드 행렬 참조
		 */
		[[nodiscard]] const Matrix4x4<F32>& GetWorldMatrix() const noexcept;

		/**
		 * @brief 월드 행렬을 지정합니다.
		 * @param[in] matrix 행렬
		 */
		void SetWorldMatrix(const Matrix4x4<F32>& matrix) noexcept;

		/**
		 * @brief 변환 계층에서 한 단계 위의 부모를 조회합니다.
		 * @return 부모 변환을 가리키는 비소유 포인터
		 * @retval nullptr 부모가 없는 경우
		 */
		[[nodiscard]] Transform* GetParent() noexcept;

		/**
		 * @brief 변환 계층에서 한 단계 위의 부모를 조회합니다.
		 * @return 부모 변환을 가리키는 비소유 상수 포인터
		 * @retval nullptr 부모가 없는 경우
		 */
		[[nodiscard]] const Transform* GetParent() const noexcept;

		/**
		 * @brief 기존 부모와의 연결을 끊고 새 부모의 자식 목록에 등록합니다. 부모가 `nullptr`이면 루트로 분리합니다.
		 * @param[in,out] parent 새 부모 변환 (루트로 분리할 때는 `nullptr`)
		 */
		void SetParent(Transform* parent) noexcept;

		/**
		 * @brief 현재 변환에 연결된 직계 자식을 순회할 수 있도록 제공합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<Transform* const> GetChildren() noexcept;

		/**
		 * @brief 현재 변환에 연결된 직계 자식을 순회할 수 있도록 제공합니다.
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const Transform* const> GetChildren() const noexcept;

		/**
		 * @brief 해당 컴포넌트를 제거할 때 호출됩니다.
		 */
		void OnDestroy() override;

	private:
		/**
		 * @brief 변환 정보를 바탕으로 캐시된 행렬을 갱신합니다.
		 */
		void UpdateMatrices() noexcept;

		/**
		 * @brief 부모 기준 로컬 위치.
		 */
		Vector3D<F32> localPosition{ 0.0f };

		/**
		 * @brief 부모 기준 로컬 회전.
		 */
		Quaternion<F32> localRotation{};

		/**
		 * @brief 부모 기준 로컬 스케일.
		 */
		Vector3D<F32> localScale{ 1.0f };

		/**
		 * @brief 변환 계층에서 바로 위에 연결된 부모 변환.
		 */
		Transform* parent = nullptr;

		/**
		 * @brief 변환 계층에 연결된 직계 자식 목록.
		 */
		std::vector<Transform*> children{};

		/**
		 * @brief 다음 갱신까지 재사용하는 월드 변환 행렬.
		 */
		Matrix4x4<F32> cachedWorldMatrix{ Matrix4x4<F32>::GetIdentity() };
	};
}
