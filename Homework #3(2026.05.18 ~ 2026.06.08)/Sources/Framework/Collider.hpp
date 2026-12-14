/**
 * @file
 * @brief 충돌체 컴포넌트의 공통 속성과 교차 검사 인터페이스를 정의하는 `Collider` 추상 클래스를 선언합니다.
 */

#pragma once

#include <DirectXCollision.h>

#include "Component.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	class SphereCollider;
	class CubeCollider;

	/**
	 * @class Collider
	 * @brief 충돌체의 상태와 교차 검사에 필요한 공통 인터페이스를 제공합니다.
	 */
	class Collider : public Component
	{
	public:
		Collider() = default;
		~Collider() override = default;

		/**
		 * @brief 해당 충돌체가 물리 반응 없이 감지 전용 트리거인지 확인합니다.
		 * @return 트리거 충돌체 여부
		 */
		[[nodiscard]] bool IsTrigger() const noexcept;

		/**
		 * @brief 해당 충돌체의 트리거 전용 여부를 설정합니다.
		 * @param[in] newIsTrigger 트리거로 동작하게 하려면 참
		 */
		void SetTrigger(bool newIsTrigger) noexcept;

		/**
		 * @brief 해당 충돌체가 정적 충돌체인지 확인합니다.
		 * @return 정적 충돌체 여부
		 */
		[[nodiscard]] bool IsStatic() const noexcept;

		/**
		 * @brief 해당 충돌체의 정적 충돌체 여부를 설정합니다.
		 * @param[in] newIsStatic 움직이지 않는 정적 충돌체로 표시하려면 참
		 */
		void SetStatic(bool newIsStatic) noexcept;

		// 이중 디스패치 인터페이스
		/**
		 * @brief 지정한 충돌체가 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 교차 검사할 상대 충돌체 포인터
		 * @return 지정한 대상과의 충돌 여부
		 */
		virtual bool IsIntersects(const Collider* other) const = 0;

		/**
		 * @brief 구체 충돌체가 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 교차 검사할 구체 충돌체 포인터
		 * @return 지정한 구체 충돌체와의 충돌 여부
		 */
		virtual bool IsIntersects(const SphereCollider* other) const = 0;

		/**
		 * @brief 육면체 충돌체가 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 교차 검사할 육면체 충돌체 포인터
		 * @return 지정한 육면체 충돌체와의 충돌 여부
		 */
		virtual bool IsIntersects(const CubeCollider* other) const = 0;

		// Utilities
		/**
		 * @brief 지정한 광선이 해당 충돌 영역과 교차하는지 검사합니다.
		 * @param[in] rayOrigin 광선의 시작 위치
		 * @param[in] rayDir 광선의 정규화 방향 벡터
		 * @param[out] distance 가장 가까운 교차 지점까지의 거리
		 * @return 광선과 해당 충돌 영역의 교차 여부
		 */
		virtual bool IsIntersects(const Vector3D& rayOrigin, const Vector3D& rayDir, float& distance) const = 0;

		/**
		 * @brief 지정한 시야 절두체가 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] frustum 교차 검사할 DirectXMath 시야 절두체
		 * @return 절두체와의 교차 여부
		 */
		virtual bool IsIntersects(const DirectX::BoundingFrustum& frustum) const = 0;

		/**
		 * @brief 광역 충돌 판정용 축 정렬 경계 상자를 반환합니다.
		 * @return 월드 공간 축 정렬 경계 상자
		 */
		virtual DirectX::BoundingBox GetBoundingVolume() const = 0;

		/**
		 * @brief 소유 엔티티의 변환에 맞춰 월드 공간 충돌 영역을 갱신합니다.
		 */
		virtual void UpdateVolume() = 0;

	protected:
		/**
		 * @brief 해당 컴포넌트를 활성화할 때 호출됩니다.
		 */
		void OnEnable() override;

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		void OnDisable() override;

	private:
		/**
		 * @brief 물리 충돌 반응 없이 겹침 이벤트만 감지할지 여부.
		 */
		bool isTrigger{ false };

		/**
		 * @brief 이동하지 않는 정적 충돌체인지 여부.
		 */
		bool isStatic{ false };
	};
}
