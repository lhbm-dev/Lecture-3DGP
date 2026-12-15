/**
 * @file
 * @brief 시야 절두체 경계 기반 충돌 검사 컴포넌트를 선언합니다.
 */

#pragma once

#include "Collider.hpp"

namespace TUK
{
	/**
	 * @class CollisionFrustum
	 * @brief 절두체 경계를 사용해 공간 포함 및 교차 여부를 검사합니다.
	 */
	class CollisionFrustum final : public Collider
	{
	public:
		~CollisionFrustum() override = default;

		/**
		 * @brief 월드 축 정렬 경계 상자를 반환합니다.
		 * @return 월드 축 정렬 경계 상자
		 */
		[[nodiscard]] DirectX::BoundingBox GetWorldAABB() const override;

		/**
		 * @brief 경계를 반환합니다.
		 * @return 경계 참조
		 */
		[[nodiscard]] const DirectX::BoundingFrustum& GetBounds() const;

	private:
		/**
		 * @brief 경계를 갱신합니다.
		 */
		void UpdateBounds() override;

		/**
		 * @brief 경계.
		 */
		DirectX::BoundingFrustum bounds{};
	};
}
