#pragma once

#include <DirectXCollision.h>

#include "Collider.hpp"

namespace TUK
{
	class Vector3D;

	/**
	 * @class SphereCollider
	 * @brief 엔티티의 변환을 반영한 구형 충돌 범위와 디버그 표시를 제공합니다.
	 */
	class SphereCollider final : public Collider
	{
	public:
		SphereCollider() = default;
		~SphereCollider() override = default;

		/**
		 * @brief 반경을 반환합니다.
		 * @return 반경
		 */
		[[nodiscard]] float GetRadius() const noexcept;

		/**
		 * @brief 반경을 지정합니다.
		 * @param radius 반경
		 */
		void SetRadius(float radius) noexcept;

		/**
		 * @brief `Volume`를 반환합니다.
		 * @return `Volume` 참조
		 */
		[[nodiscard]] const DirectX::BoundingSphere& GetVolume() const noexcept;

		// 이중 디스패치 구현
		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 연산 또는 비교에 사용할 상대 값
		 * @return 지정한 대상과의 충돌 여부
		 */
		bool IsIntersects(const Collider* other) const override;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 연산 또는 비교에 사용할 상대 값
		 * @return 지정한 대상과의 충돌 여부
		 */
		bool IsIntersects(const SphereCollider* other) const override;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 연산 또는 비교에 사용할 상대 값
		 * @return 지정한 대상과의 충돌 여부
		 */
		bool IsIntersects(const CubeCollider* other) const override;

		// Utilities
		/**
		 * @brief 지정한 광선이 해당 충돌 영역과 교차하는지 검사합니다.
		 * @param[in] rayOrigin 광선의 시작 위치
		 * @param[in] rayDir 광선의 방향
		 * @param distance 교차 지점까지 거리
		 * @return 광선과 해당 충돌 영역의 교차 여부
		 */
		bool IsIntersects(const Vector3D& rayOrigin, const Vector3D& rayDir, float& distance) const override;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] frustum `frustum`
		 * @return 지정한 대상과의 충돌 여부
		 */
		bool IsIntersects(const DirectX::BoundingFrustum& frustum) const override;

		/**
		 * @brief `BoundingVolume`를 반환합니다.
		 * @return `BoundingVolume`
		 */
		DirectX::BoundingBox GetBoundingVolume() const override;

		/**
		 * @brief `Volume`를 갱신합니다.
		 */
		void UpdateVolume() override;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @param deltaTime 이전 갱신 이후 경과 시간
		 */
		void OnUpdate(float deltaTime) override;

	private:
		/**
		 * @brief 로컬 구형 경계.
		 */
		DirectX::BoundingSphere localSphere{ { 0.0f, 0.0f, 0.0f }, 1.0f };

		/**
		 * @brief 월드 구형 경계.
		 */
		DirectX::BoundingSphere worldSphere{ { 0.0f, 0.0f, 0.0f }, 1.0f };
	};
}
