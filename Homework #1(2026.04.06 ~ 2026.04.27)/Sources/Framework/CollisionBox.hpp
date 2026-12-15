/**
 * @file
 * @brief 축 정렬 상자 경계 기반 충돌 검사 컴포넌트를 선언합니다.
 */

#pragma once

#include "Collider.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	/**
	 * @class CollisionBox
	 * @brief 상자 경계를 사용해 충돌 여부를 검사합니다.
	 */
	class CollisionBox final : public Collider
	{
	public:
		~CollisionBox() override = default;

		/**
		 * @brief 월드 축 정렬 경계 상자를 반환합니다.
		 * @return 월드 축 정렬 경계 상자
		 */
		[[nodiscard]] DirectX::BoundingBox GetWorldAABB() const override;

		/**
		 * @brief 로컬 중심을 반환합니다.
		 * @return 로컬 중심 참조
		 */
		[[nodiscard]] const Vector3D& GetLocalCenter() const;

		/**
		 * @brief 로컬 중심을 지정합니다.
		 * @param[in] newLocalCenter 로컬 중심
		 */
		void SetLocalCenter(const Vector3D& newLocalCenter);

		/**
		 * @brief 로컬 경계의 반폭을 반환합니다.
		 * @return 로컬 경계의 반폭 참조
		 */
		[[nodiscard]] const Vector3D& GetLocalExtents() const;

		/**
		 * @brief 로컬 경계의 반폭을 지정합니다.
		 * @param[in] newLocalExtents 로컬 경계의 반폭
		 */
		void SetLocalExtents(const Vector3D& newLocalExtents);

		/**
		 * @brief 경계를 반환합니다.
		 * @return 경계 참조
		 */
		[[nodiscard]] const DirectX::BoundingBox& GetBounds() const;

	private:
		/**
		 * @brief 경계를 갱신합니다.
		 */
		void UpdateBounds() override;

		/**
		 * @brief 로컬 중심.
		 */
		Vector3D localCenter{ Vector3D::GetZero() };

		/**
		 * @brief 로컬 경계의 반폭.
		 */
		Vector3D localExtents{ 0.5f, 0.5f, 0.5f };

		/**
		 * @brief 경계.
		 */
		DirectX::BoundingBox bounds{};
	};
}
