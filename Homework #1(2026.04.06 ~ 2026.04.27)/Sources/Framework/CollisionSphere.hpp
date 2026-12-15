/**
 * @file
 * @brief 구형 경계 기반 충돌 검사 컴포넌트를 선언합니다.
 */

#pragma once

#include "Collider.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	/**
	 * @class CollisionSphere
	 * @brief 구 경계를 사용해 충돌 여부를 검사합니다.
	 */
	class CollisionSphere final : public Collider
	{
	public:
		~CollisionSphere() override = default;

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
		 * @brief 로컬 반경을 반환합니다.
		 * @return 로컬 반경
		 */
		[[nodiscard]] float GetLocalRadius() const;

		/**
		 * @brief 로컬 반경을 지정합니다.
		 * @param newLocalRadius 로컬 반경
		 */
		void SetLocalRadius(float newLocalRadius);

		/**
		 * @brief 경계를 반환합니다.
		 * @return 경계 참조
		 */
		[[nodiscard]] const DirectX::BoundingSphere& GetBounds() const;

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
		 * @brief 로컬 반경.
		 */
		float localRadius{ 0.5f };

		/**
		 * @brief 경계.
		 */
		DirectX::BoundingSphere bounds{};
	};
}
