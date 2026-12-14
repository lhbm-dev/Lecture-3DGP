/**
 * @file
 * @brief 지형 표면 삼각형을 기반으로 충돌을 검사하는 지형 충돌체 컴포넌트를 선언합니다.
 */

#pragma once

#include "Collider.hpp"

namespace TUK
{
	class TerrainAsset;

	/**
	 * @class TerrainCollider
	 * @brief 지형 표면의 삼각형을 이용해 충돌 범위를 질의합니다.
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
		void OnAwake() override;

		/**
		 * @brief 디버그 구성에서 시각적 점검용 표시를 그릴 때 호출됩니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void OnDrawGizmos(GPUCommandBuffer& commandBuffer) override;
#endif

		/**
		 * @brief 지형을 반환합니다.
		 * @return 지형 에셋 포인터
		 * @retval nullptr 지형 에셋이 설정되지 않은 경우
		 */
		[[nodiscard]] const TerrainAsset* GetTerrain() const noexcept;

		/**
		 * @brief 지형을 지정합니다.
		 * @param[in] value 새로 설정할 지형
		 */
		void SetTerrain(const TerrainAsset* value) noexcept;

		/**
		 * @brief 지형 충돌 영역을 충돌 검사에 사용할 수 있는지 확인합니다.
		 * @return 해당 지형 충돌체의 충돌 검사 사용 가능 여부
		 */
		[[nodiscard]] bool IsValid() const noexcept override;

		/**
		 * @brief 월드 경계를 반환합니다.
		 * @return 월드 경계
		 */
		[[nodiscard]] BoundingBox GetWorldBounds() const noexcept override;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] sphere 겹침 여부를 검사할 월드 공간 구
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingSphere& sphere) const noexcept override;

		/**
		 * @brief 입력 검사 대상이 해당 충돌 영역과 겹치는지 확인합니다.
		 * @param[in] box 겹침 여부를 검사할 월드 공간 방향성 경계 상자
		 * @return 지정한 대상과의 충돌 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingOrientedBox& box) const noexcept override;

		/**
		 * @brief 지정한 광선이 해당 충돌 영역과 교차하는지 검사합니다.
		 * @param[in] origin 광선의 시작 위치
		 * @param[in] direction 광선의 진행 방향
		 * @param[out] distance 교차 지점까지의 거리를 받을 변수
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
		 * @brief 충돌 검사에 사용할 지형 에셋.
		 */
		const TerrainAsset* asset = nullptr;
	};
}
