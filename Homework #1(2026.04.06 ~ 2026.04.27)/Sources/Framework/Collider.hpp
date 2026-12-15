/**
 * @file
 * @brief 충돌체 컴포넌트의 공통 교차 검사 인터페이스를 선언합니다.
 */

#pragma once

#include "Component.hpp"

namespace TUK
{
	/**
	 * @class Collider
	 * @brief 충돌체의 상태와 교차 검사에 필요한 공통 인터페이스를 제공합니다.
	 */
	class Collider : public Component
	{
	public:
		~Collider() override = default;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 교차 여부를 검사할 대상 충돌체
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] bool Intersects(const Collider& other) const;

		/**
		 * @brief 월드 축 정렬 경계 상자를 반환합니다.
		 * @return 월드 축 정렬 경계 상자
		 */
		[[nodiscard]] virtual DirectX::BoundingBox GetWorldAABB() const = 0;

	protected:
		/**
		 * @brief 소유 객체에 해당 컴포넌트가 연결된 직후 호출됩니다.
		 */
		void OnAttach() final;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		void OnUpdate() final;

		/**
		 * @brief 경계를 갱신합니다.
		 */
		virtual void UpdateBounds() = 0;
	};
}
