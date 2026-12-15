/**
 * @file
 * @brief 충돌체 컴포넌트의 상태와 교차 검사 인터페이스를 선언합니다.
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
		 * @brief 해당 충돌체가 트리거로 동작하는지 확인합니다.
		 * @return 해당 콜라이더의 트리거 설정 여부
		 */
		[[nodiscard]] bool IsTrigger() const noexcept;

		/**
		 * @brief 트리거 동작 여부를 지정합니다.
		 * @param newIsTrigger 트리거로 동작하게 하려면 true
		 */
		void SetTrigger(bool newIsTrigger) noexcept;

		/**
		 * @brief 해당 충돌체가 정적 충돌체인지 확인합니다.
		 * @return 해당 콜라이더의 정적 충돌체 설정 여부
		 */
		[[nodiscard]] bool IsStatic() const noexcept;

		/**
		 * @brief 정적 충돌체 여부를 지정합니다.
		 * @param newIsStatic 정적 충돌체로 설정하려면 true
		 */
		void SetStatic(bool newIsStatic) noexcept;

		// 이중 디스패치 인터페이스
		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 연산 또는 비교에 사용할 상대 값
		 * @return 지정한 대상과의 충돌 여부
		 */
		virtual bool IsIntersects(const Collider* other) const = 0;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 연산 또는 비교에 사용할 상대 값
		 * @return 지정한 대상과의 충돌 여부
		 */
		virtual bool IsIntersects(const SphereCollider* other) const = 0;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 연산 또는 비교에 사용할 상대 값
		 * @return 지정한 대상과의 충돌 여부
		 */
		virtual bool IsIntersects(const CubeCollider* other) const = 0;

		// Utilities
		/**
		 * @brief 지정한 광선이 해당 충돌 영역과 교차하는지 검사합니다.
		 * @param[in] rayOrigin 광선의 시작 위치
		 * @param[in] rayDir 광선의 방향
		 * @param[out] distance 교차 지점까지의 거리
		 * @return 광선과 해당 충돌 영역의 교차 여부
		 */
		virtual bool IsIntersects(const Vector3D& rayOrigin, const Vector3D& rayDir, float& distance) const = 0;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] frustum 교차 여부를 검사할 절두체
		 * @return 지정한 대상과의 충돌 여부
		 */
		virtual bool IsIntersects(const DirectX::BoundingFrustum& frustum) const = 0;

		/**
		 * @brief 월드 공간의 축 정렬 경계 상자를 반환합니다.
		 * @return 축 정렬 경계 상자
		 */
		virtual DirectX::BoundingBox GetBoundingVolume() const = 0;

		/**
		 * @brief 소유 객체의 변환을 반영해 충돌 경계를 갱신합니다.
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
		 * @brief 트리거 동작 활성화 여부.
		 */
		bool isTrigger{ false };

		/**
		 * @brief 정적 충돌체 설정 여부.
		 */
		bool isStatic{ false };
	};
}
