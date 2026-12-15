/**
 * @file
 * @brief 계단 경사면 충돌체의 쐐기 경계 계산과 교차 판정 기능을 선언합니다.
 */

#pragma once

#include <DirectXCollision.h>

#include "Collider.hpp"

namespace TUK
{
	class Vector3D;
	class SphereCollider;
	class CubeCollider;

	/**
	 * @class StairCollider
	 * @brief 계단 경사면과의 충돌 경계를 계산합니다.
	 */
	class StairCollider final : public Collider
	{
	public:
		/**
		 * @enum SlopeAxis
		 * @brief 계단 높이가 증가하는 수평 방향을 정의합니다.
		 */
		enum class SlopeAxis
		{
			/**
			 * @brief 양의 Z축 방향으로 높아지는 경사를 의미합니다.
			 */
			POSITIVE_Z,

			/**
			 * @brief 음의 Z축 방향으로 높아지는 경사를 의미합니다.
			 */
			NEGATIVE_Z,

			/**
			 * @brief 양의 X축 방향으로 높아지는 경사를 의미합니다.
			 */
			POSITIVE_X,

			/**
			 * @brief 음의 X축 방향으로 높아지는 경사를 의미합니다.
			 */
			NEGATIVE_X,
		};

		StairCollider() = default;
		~StairCollider() override = default;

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
		 * @brief 계단 높이가 증가하는 경사 방향 축을 지정합니다.
		 * @param axis 계단 경사 방향 축
		 */
		void SetSlopeAxis(SlopeAxis axis) noexcept;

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
		 * @brief 소유 객체의 변환을 반영해 계단 충돌 경계를 갱신합니다.
		 */
		void UpdateVolume() override;

	private:
		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @param deltaTime 이전 갱신 이후 경과 시간
		 */
		void OnUpdate(float deltaTime) override;

		/**
		 * @brief 로컬 공간의 점이 계단 쐐기 영역 내부에 포함되는지 확인합니다.
		 * @param[in] pointLocal 검사할 로컬 좌표계 위치
		 * @return 지정한 로컬 위치의 계단 쐐기 내부 포함 여부
		 */
		[[nodiscard]] bool IsPointInsideWedgeLocal(const Vector3D& pointLocal) const;

	private:
		/**
		 * @brief 로컬 중심.
		 */
		Vector3D localCenter;

		/**
		 * @brief 로컬 크기.
		 */
		Vector3D localSize{ 1.0f, 1.0f, 1.0f };

		/**
		 * @brief 계단 높이가 증가하는 경사 방향 축.
		 */
		SlopeAxis slopeAxis{ SlopeAxis::POSITIVE_Z };

		/**
		 * @brief 월드 경계 상자.
		 */
		DirectX::BoundingOrientedBox worldBox{ { 0.0f, 0.0f, 0.0f }, { 0.5f, 0.5f, 0.5f }, { 0.0f, 0.0f, 0.0f, 1.0f } };
	};
}
