/**
 * @file
 * @brief 엔티티의 변환을 반영한 상자 충돌 범위와 디버그 표시를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "Collider.hpp"

namespace TUK
{
	/**
	 * @class BoxCollider
	 * @brief 엔티티의 변환을 반영한 상자 충돌 범위와 디버그 표시를 제공합니다.
	 */
	class BoxCollider final : public Collider
	{
	public:
		using Collider::Collider;

		using Collider::Intersects;

#ifdef _DEBUG
		/**
		 * @brief 디버그 구성에서 시각적 점검용 표시를 그릴 때 호출됩니다.
		 */
		void OnDrawGizmos(SystemContext&) override;
#endif

		/**
		 * @brief 상자 충돌 영역의 로컬 중심을 반환합니다.
		 * @return 객체의 로컬 좌표계에서 본 상자 중심
		 */
		[[nodiscard]] Vector3D<F32> GetCenter() const noexcept;

		/**
		 * @brief 지정한 위치로 상자 충돌 영역의 로컬 중심을 설정합니다.
		 * @param[in] value 객체의 로컬 좌표계에서 본 새 상자 중심
		 */
		void SetCenter(const Vector3D<F32>& value) noexcept;

		/**
		 * @brief 상자 충돌 영역의 축별 크기를 반환합니다.
		 * @return 로컬 좌표계에서 본 상자의 축별 크기
		 */
		[[nodiscard]] Vector3D<F32> GetSize() const noexcept;

		/**
		 * @brief 지정한 크기로 상자 충돌 영역의 각 축 길이를 설정합니다.
		 * @param[in] value 로컬 좌표계에서 설정할 상자의 축별 크기
		 */
		void SetSize(const Vector3D<F32>& value) noexcept;

		/**
		 * @brief 상자 충돌 영역을 충돌 검사에 사용할 수 있는지 확인합니다.
		 * @return 상자 형상과 월드 변환의 유효 여부
		 */
		[[nodiscard]] bool IsValid() const noexcept override;

		/**
		 * @brief 객체의 월드 변환을 상자 충돌 영역에 적용해 반환합니다.
		 * @return 월드 좌표로 변환한 방향성 경계 상자
		 */
		[[nodiscard]] BoundingOrientedBox GetWorldBox() const noexcept;

		/**
		 * @brief 해당 상자 충돌체를 감싸는 월드 공간 축 정렬 경계 상자를 반환합니다.
		 * @return 월드 공간 축 정렬 경계 상자
		 */
		[[nodiscard]] BoundingBox GetWorldBounds() const noexcept override;

		/**
		 * @brief 지정한 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] sphere 교차 여부를 검사할 경계 구
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingSphere& sphere) const noexcept override;

		/**
		 * @brief 지정한 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] box 교차 여부를 검사할 방향성 경계 상자
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingOrientedBox& box) const noexcept override;

		/**
		 * @brief 지정한 광선이 해당 충돌 영역과 교차하는지 검사합니다.
		 * @param[in] origin 광선의 시작 위치
		 * @param[in] direction 광선의 진행 방향
		 * @param[out] distance 교차 시 시작점에서 교차 지점까지의 거리
		 * @param[in] maxDistance 검사할 최대 거리
		 * @return 광선과 해당 충돌 영역의 교차 여부
		 */
		[[nodiscard]] bool Raycast(
			const Vector3D<F32>& origin,
			const Vector3D<F32>& direction,
			F32&                 distance,
			F32                  maxDistance = std::numeric_limits<F32>::max()) const noexcept override;

	private:
		/**
		 * @brief 로컬 기준 방향이 있는 경계 상자.
		 */
		BoundingOrientedBox box{ Vector3D<F32>{ 0.0f }, Vector3D<F32>{ 0.5f }, Quaternion<F32>::GetIdentity() };
	};
}
