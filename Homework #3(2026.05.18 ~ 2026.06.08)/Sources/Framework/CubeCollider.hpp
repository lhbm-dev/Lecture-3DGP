/**
 * @file
 * @brief 방향성 상자 경계로 충돌 검사를 수행하는 `CubeCollider` 클래스를 선언합니다.
 */

#pragma once

#include <DirectXCollision.h>

#include "Collider.hpp"

namespace TUK
{
	class Vector3D;

	/**
	 * @class CubeCollider
	 * @brief 상자형 충돌체의 경계를 계산하고 교차를 검사합니다.
	 */
	class CubeCollider final : public Collider
	{
	public:
		CubeCollider() = default;
		~CubeCollider() override = default;

		/**
		 * @brief 월드 공간 방향성 경계 상자를 반환합니다.
		 * @return 월드 공간 방향성 경계 상자 상수 참조
		 */
		[[nodiscard]] const DirectX::BoundingOrientedBox& GetVolume() const noexcept;

		/**
		 * @brief 로컬 기준 전체 크기를 반환합니다.
		 * @return 상자 충돌체의 각 축별 전체 크기
		 */
		[[nodiscard]] Vector3D GetSize() const noexcept;

		/**
		 * @brief 로컬 기준 충돌 상자의 중심 오프셋을 설정합니다.
		 * @param[in] center 로컬 중심 오프셋 벡터
		 */
		void SetCenter(const Vector3D& center) noexcept;

		/**
		 * @brief 로컬 기준 충돌 상자의 각 축별 크기를 설정합니다.
		 * @param[in] size 각 축별 전체 크기 벡터
		 */
		void SetSize(const Vector3D& size) noexcept;

		/**
		 * @brief 지정한 충돌체가 해당 상자 영역과 겹치는지 확인합니다.
		 * @param[in] other 교차 검사할 상대 충돌체 포인터
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] bool IsIntersects(const Collider* other) const override;

		/**
		 * @brief 구체 충돌체가 해당 상자 영역과 겹치는지 확인합니다.
		 * @param[in] other 교차 검사할 구체 충돌체 포인터
		 * @return 구체 충돌체와의 충돌 여부
		 */
		[[nodiscard]] bool IsIntersects(const SphereCollider* other) const override;

		/**
		 * @brief 다른 육면체 충돌체가 해당 상자 영역과 겹치는지 확인합니다.
		 * @param[in] other 교차 검사할 육면체 충돌체 포인터
		 * @return 육면체 충돌체와의 충돌 여부
		 */
		[[nodiscard]] bool IsIntersects(const CubeCollider* other) const override;

		/**
		 * @brief 지정한 광선이 해당 상자 영역과 교차하는지 검사합니다.
		 * @param[in] rayOrigin 광선의 시작 위치
		 * @param[in] rayDir 광선의 정규화 방향 벡터
		 * @param[out] distance 교차 지점까지의 거리
		 * @return 광선과 상자 영역의 교차 여부
		 */
		[[nodiscard]] bool IsIntersects(const Vector3D& rayOrigin, const Vector3D& rayDir, float& distance)
			const override;

		/**
		 * @brief 지정한 시야 절두체가 해당 상자 영역과 겹치는지 확인합니다.
		 * @param[in] frustum 교차 검사할 DirectXMath 시야 절두체
		 * @return 절두체와의 교차 여부
		 */
		[[nodiscard]] bool IsIntersects(const DirectX::BoundingFrustum& frustum) const override;

		/**
		 * @brief 월드 공간 축 정렬 경계 상자를 반환합니다.
		 * @return 축 정렬 경계 상자
		 */
		[[nodiscard]] DirectX::BoundingBox GetBoundingVolume() const override;

		/**
		 * @brief 소유 게임 오브젝트의 월드 변환에 맞춰 경계 상자를 갱신합니다.
		 */
		void UpdateVolume() override;

	private:
		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		void OnUpdate() override;

		/**
		 * @brief 로컬 경계 상자.
		 */
		DirectX::BoundingOrientedBox localBox{ { 0.0f, 0.0f, 0.0f }, { 0.5f, 0.5f, 0.5f }, { 0.0f, 0.0f, 0.0f, 1.0f } };

		/**
		 * @brief 월드 경계 상자.
		 */
		DirectX::BoundingOrientedBox worldBox{ { 0.0f, 0.0f, 0.0f }, { 0.5f, 0.5f, 0.5f }, { 0.0f, 0.0f, 0.0f, 1.0f } };
	};
}
