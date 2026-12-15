/**
 * @file
 * @brief 방향성 상자 충돌체의 경계 계산과 교차 검사 기능을 선언합니다.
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
		 * @brief 월드 공간의 방향성 상자 충돌 경계를 반환합니다.
		 * @return 월드 공간 방향성 경계 상자 참조
		 */
		[[nodiscard]] const DirectX::BoundingOrientedBox& GetVolume() const noexcept;

		/**
		 * @brief 크기를 반환합니다.
		 * @return 크기
		 */
		[[nodiscard]] Vector3D GetSize() const noexcept;

		/**
		 * @brief 중심을 지정합니다.
		 * @param[in] center 중심
		 */
		void SetCenter(const Vector3D& center) noexcept;

		/**
		 * @brief 크기를 지정합니다.
		 * @param[in] size 크기
		 */
		void SetSize(const Vector3D& size) noexcept;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 연산 또는 비교에 사용할 상대 값
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] bool IsIntersects(const Collider* other) const override;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 연산 또는 비교에 사용할 상대 값
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] bool IsIntersects(const SphereCollider* other) const override;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] other 연산 또는 비교에 사용할 상대 값
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] bool IsIntersects(const CubeCollider* other) const override;

		/**
		 * @brief 지정한 광선이 해당 충돌 영역과 교차하는지 검사합니다.
		 * @param[in] rayOrigin 광선의 시작 위치
		 * @param[in] rayDir 광선의 방향
		 * @param[out] distance 교차 지점까지의 거리
		 * @return 광선과 해당 충돌 영역의 교차 여부
		 */
		[[nodiscard]] bool IsIntersects(const Vector3D& rayOrigin, const Vector3D& rayDir, float& distance)
			const override;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] frustum 교차 여부를 검사할 절두체
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] bool IsIntersects(const DirectX::BoundingFrustum& frustum) const override;

		/**
		 * @brief 월드 공간의 축 정렬 경계 상자를 반환합니다.
		 * @return 축 정렬 경계 상자
		 */
		[[nodiscard]] DirectX::BoundingBox GetBoundingVolume() const override;

		/**
		 * @brief 소유 객체의 변환을 반영해 방향성 상자 경계를 갱신합니다.
		 */
		void UpdateVolume() override;

	private:
		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @param deltaTime 이전 갱신 이후 경과 시간
		 */
		void OnUpdate(float deltaTime) override;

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
