/**
 * @file
 * @brief 지형 표면 삼각형을 이용한 충돌 범위 질의와 디버그 표시 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "Collider.hpp"

namespace TUK
{
	class TerrainAsset;

	/**
	 * @class TerrainCollider
	 * @brief 지형 표면 삼각형을 이용한 충돌 범위 질의와 디버그 표시 기능을 제공합니다.
	 */
	class TerrainCollider final : public Collider
	{
	public:
		using Collider::Collider;

		using Collider::Intersects;

#ifdef _DEBUG
		/**
		 * @brief 해당 컴포넌트의 초기 준비 단계에서 호출됩니다.
		 */
		void OnAwake(SystemContext&) override;

		/**
		 * @brief 디버그 구성에서 시각적 점검용 표시를 그릴 때 호출됩니다.
		 */
		void OnDrawGizmos(SystemContext&) override;
#endif

		/**
		 * @brief 해당 충돌체가 참조하는 지형 에셋을 반환합니다.
		 * @return 연결된 지형 에셋 포인터, 설정되지 않았으면 널 값
		 */
		[[nodiscard]] const TerrainAsset* GetTerrain() const noexcept;

		/**
		 * @brief 해당 충돌체가 참조할 지형 에셋을 설정합니다.
		 * @param[in] value 새로 연결할 지형 에셋 포인터
		 */
		void SetTerrain(const TerrainAsset* value) noexcept;

		/**
		 * @brief 해당 지형 충돌체를 충돌 검사에 사용할 수 있는지 확인합니다.
		 * @return 지형 에셋과 월드 변환의 유효 여부
		 */
		[[nodiscard]] bool IsValid() const noexcept override;

		/**
		 * @brief 해당 지형 충돌체를 감싸는 월드 공간 축 정렬 경계 상자를 반환합니다.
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
		 * @brief 상자와 겹치는 지형 삼각형 중 상자 중심에 가까운 표면의 접촉점을 구합니다.
		 * @param[in] box 접촉 영역을 검사할 월드 경계 상자
		 * @param[out] point 접촉점의 월드 위치
		 * @param[out] normal 접촉한 지형 삼각형의 월드 단위 법선
		 * @return 지형 표면과 상자가 접촉했는지 여부
		 */
		[[nodiscard]] bool TryGetBoxContact(
			const BoundingOrientedBox& box,
			Vector3D<F32>&             point,
			Vector3D<F32>&             normal) const noexcept;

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
		 * @brief 해당 지형 충돌체가 참조하는 지형 에셋.
		 */
		const TerrainAsset* asset = nullptr;
	};
}
