#pragma once

#include "../Core/Common.hpp"

#include "CollisionTypes.hpp"
#include "Matrix4x4.hpp"
#include "Quaternion.hpp"
#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	class BoundingBox;
	class BoundingSphere;

	/**
	 * @class BoundingOrientedBox
	 * @brief 방향을 가진 경계 상자의 변환과 충돌 질의를 제공합니다.
	 */
	class BoundingOrientedBox
	{
	public:
		/**
		 * @brief 해당 경계 상자의 꼭짓점 수.
		 */
		static constexpr USize CORNER_COUNT = DirectX::BoundingOrientedBox::CORNER_COUNT;

		BoundingOrientedBox() noexcept;
		/**
		 * @brief `BoundingOrientedBox` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param[in] center 중심
		 * @param[in] extents `extents`
		 * @param[in] orientation `orientation`
		 */
		BoundingOrientedBox(
			const Vector3D<F32>&   center,
			const Vector3D<F32>&   extents,
			const Quaternion<F32>& orientation) noexcept;

		BoundingOrientedBox(const BoundingOrientedBox& other) noexcept = default;
		explicit BoundingOrientedBox(const DirectX::BoundingOrientedBox& source) noexcept;
		BoundingOrientedBox& operator=(const BoundingOrientedBox& other) noexcept = default;

		BoundingOrientedBox(BoundingOrientedBox&& other) noexcept = default;
		BoundingOrientedBox& operator=(BoundingOrientedBox&& other) noexcept = default;

		[[nodiscard]] operator DirectX::BoundingOrientedBox() const noexcept;

		[[nodiscard]] bool operator==(const BoundingOrientedBox& other) const noexcept;
		[[nodiscard]] bool operator!=(const BoundingOrientedBox& other) const noexcept;

		[[nodiscard]] std::partial_ordering operator<=>(const BoundingOrientedBox& other) const noexcept;

		/**
		 * @brief 중심을 반환합니다.
		 * @return 중심
		 */
		[[nodiscard]] Vector3D<F32> GetCenter() const noexcept;

		/**
		 * @brief 중심을 지정합니다.
		 * @param[in] center 중심
		 */
		void SetCenter(const Vector3D<F32>& center) noexcept;

		/**
		 * @brief 해당 경계 상자의 축별 반길이를 반환합니다.
		 * @return 상자 중심에서 각 면까지 축별 거리
		 */
		[[nodiscard]] Vector3D<F32> GetExtents() const noexcept;

		/**
		 * @brief 지정한 거리로 경계 상자의 축별 반길이를 설정합니다.
		 * @param[in] extents 상자 중심에서 각 면까지의 축별 거리
		 */
		void SetExtents(const Vector3D<F32>& extents) noexcept;

		/**
		 * @brief 경계 상자의 축 방향을 정하는 회전을 반환합니다.
		 * @return 해당 상자의 축 방향을 정하는 회전 사원수
		 */
		[[nodiscard]] Quaternion<F32> GetOrientation() const noexcept;

		/**
		 * @brief 지정한 회전으로 경계 상자의 축 방향을 설정합니다.
		 * @param[in] orientation 경계 상자의 축 방향을 정할 회전
		 */
		void SetOrientation(const Quaternion<F32>& orientation) noexcept;

		/**
		 * @brief 지정한 값으로 방향성 경계 상자의 형상을 설정합니다.
		 * @param[in] center 충돌 영역의 중심 좌표
		 * @param[in] extents 상자 중심에서 각 면까지의 축별 거리
		 * @param[in] orientation 상자의 축 방향을 정할 회전
		 */
		void Set(
			const Vector3D<F32>&   center,
			const Vector3D<F32>&   extents,
			const Quaternion<F32>& orientation) noexcept;

		/**
		 * @brief 크기를 반환합니다.
		 * @return 크기
		 */
		[[nodiscard]] Vector3D<F32> GetSize() const noexcept;

		/**
		 * @brief 방향성 경계 상자를 이루는 수치가 모두 유한한지 확인합니다.
		 * @return 해당 형상 성분의 유한성 여부
		 */
		[[nodiscard]] bool IsFinite() const noexcept;

		/**
		 * @brief 방향성 경계 상자를 충돌 계산에 사용할 수 있는지 확인합니다.
		 * @return 해당 형상이 충돌 계산에 필요한 조건을 충족하는지 여부
		 */
		[[nodiscard]] bool IsValid() const noexcept;

		/**
		 * @brief 해당 경계 상자의 꼭짓점 좌표를 계산합니다.
		 * @return 해당 경계 상자의 꼭짓점 좌표 목록
		 */
		[[nodiscard]] std::array<Vector3D<F32>, CORNER_COUNT> GetCorners() const noexcept;

		/**
		 * @brief 해당 경계 상자의 꼭짓점을 지정한 저장소에 기록합니다.
		 * @param corners 경계 상자의 꼭짓점 좌표를 저장할 공간
		 */
		void GetCorners(std::span<Vector3D<F32>, CORNER_COUNT> corners) const noexcept;

		/**
		 * @brief 해당 경계 상자의 꼭짓점을 지정한 저장소에 기록합니다.
		 * @param corners 경계 상자의 꼭짓점 좌표를 저장할 공간
		 */
		void GetCorners(DirectX::XMFLOAT3* corners) const noexcept;

		/**
		 * @brief 지정한 변환을 해당 충돌 영역에 적용한 결과를 반환합니다.
		 * @param[in] matrix 충돌 영역에 적용할 변환 행렬
		 * @return 지정한 변환이 적용된 충돌 영역
		 */
		[[nodiscard]] BoundingOrientedBox GetTransformed(const Matrix4x4<F32>& matrix) const noexcept;

		/**
		 * @brief 지정한 변환을 해당 충돌 영역에 적용한 결과를 반환합니다.
		 * @param scale 충돌 영역에 적용할 크기 배율
		 * @param[in] rotation 충돌 영역에 적용할 회전
		 * @param[in] translation 충돌 영역에 적용할 평행이동
		 * @return 지정한 변환이 적용된 충돌 영역
		 */
		[[nodiscard]] BoundingOrientedBox GetTransformed(
			F32                    scale,
			const Quaternion<F32>& rotation,
			const Vector3D<F32>&   translation) const noexcept;

		/**
		 * @brief 지정한 변환을 충돌 영역에 적용하고 결과를 출력 인자에 저장합니다.
		 * @param[in] matrix 충돌 영역에 적용할 변환 행렬
		 */
		void Transform(const Matrix4x4<F32>& matrix) noexcept;

		/**
		 * @brief 지정한 변환을 충돌 영역에 적용하고 결과를 출력 인자에 저장합니다.
		 * @param scale 충돌 영역에 적용할 크기 배율
		 * @param[in] rotation 충돌 영역에 적용할 회전
		 * @param[in] translation 충돌 영역에 적용할 평행이동
		 */
		void Transform(F32 scale, const Quaternion<F32>& rotation, const Vector3D<F32>& translation) noexcept;

		/**
		 * @brief 지정한 변환을 충돌 영역에 적용하고 결과를 출력 인자에 저장합니다.
		 * @param out 변환된 충돌 영역을 저장할 변수
		 * @param[in] matrix 충돌 영역에 적용할 변환 행렬
		 */
		void Transform(BoundingOrientedBox& out, const Matrix4x4<F32>& matrix) const noexcept;

		/**
		 * @brief 지정한 변환을 충돌 영역에 적용하고 결과를 출력 인자에 저장합니다.
		 * @param out 변환된 충돌 영역을 저장할 변수
		 * @param scale 충돌 영역에 적용할 크기 배율
		 * @param[in] rotation 충돌 영역에 적용할 회전
		 * @param[in] translation 충돌 영역에 적용할 평행이동
		 */
		void Transform(
			BoundingOrientedBox&   out,
			F32                    scale,
			const Quaternion<F32>& rotation,
			const Vector3D<F32>&   translation) const noexcept;

		/**
		 * @brief 지정한 검사 대상이 해당 충돌 영역에 포함되는지를 판정합니다.
		 * @param[in] point 포함 여부를 확인할 점의 좌표
		 * @return 포함·교차·분리 중 해당하는 관계
		 */
		[[nodiscard]] ContainmentType Contains(const Vector3D<F32>& point) const noexcept;

		/**
		 * @brief 지정한 검사 대상이 해당 충돌 영역에 포함되는지를 판정합니다.
		 * @param[in] v0 검사할 삼각형의 첫 번째 꼭짓점
		 * @param[in] v1 검사할 삼각형의 두 번째 꼭짓점
		 * @param[in] v2 검사할 삼각형의 세 번째 꼭짓점
		 * @return 포함·교차·분리 중 해당하는 관계
		 */
		[[nodiscard]] ContainmentType Contains(
			const Vector3D<F32>& v0,
			const Vector3D<F32>& v1,
			const Vector3D<F32>& v2) const noexcept;

		/**
		 * @brief 지정한 검사 대상이 해당 충돌 영역에 포함되는지를 판정합니다.
		 * @param[in] sphere 포함 여부를 확인할 경계 구
		 * @return 포함·교차·분리 중 해당하는 관계
		 */
		[[nodiscard]] ContainmentType Contains(const BoundingSphere& sphere) const noexcept;

		/**
		 * @brief 지정한 검사 대상이 해당 충돌 영역에 포함되는지를 판정합니다.
		 * @param[in] box 포함 여부를 확인할 경계 상자
		 * @return 포함·교차·분리 중 해당하는 관계
		 */
		[[nodiscard]] ContainmentType Contains(const BoundingBox& box) const noexcept;

		/**
		 * @brief 지정한 검사 대상이 해당 충돌 영역에 포함되는지를 판정합니다.
		 * @param[in] box 포함 여부를 확인할 경계 상자
		 * @return 포함·교차·분리 중 해당하는 관계
		 */
		[[nodiscard]] ContainmentType Contains(const BoundingOrientedBox& box) const noexcept;

		/**
		 * @brief 지정한 검사 대상이 해당 충돌 영역에 포함되는지를 판정합니다.
		 * @param[in] frustum 포함 여부를 확인할 시야 절두체
		 * @return 포함·교차·분리 중 해당하는 관계
		 */
		[[nodiscard]] ContainmentType Contains(const DirectX::BoundingFrustum& frustum) const noexcept;

		/**
		 * @brief 입력 검사 대상이 해당 경계과 겹치는지 확인합니다.
		 * @param[in] sphere `sphere`
		 * @return 지정한 대상과의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingSphere& sphere) const noexcept;

		/**
		 * @brief 입력 검사 대상이 해당 경계과 겹치는지 확인합니다.
		 * @param[in] box `box`
		 * @return 지정한 대상과의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingBox& box) const noexcept;

		/**
		 * @brief 입력 검사 대상이 해당 경계과 겹치는지 확인합니다.
		 * @param[in] box `box`
		 * @return 지정한 대상과의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingOrientedBox& box) const noexcept;

		/**
		 * @brief 입력 검사 대상이 해당 경계과 겹치는지 확인합니다.
		 * @param[in] frustum `frustum`
		 * @return 지정한 대상과의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const DirectX::BoundingFrustum& frustum) const noexcept;

		/**
		 * @brief 입력 삼각형이 해당 경계과 교차하는지 검사합니다.
		 * @param[in] v0 `v0`
		 * @param[in] v1 `v1`
		 * @param[in] v2 `v2`
		 * @return 지정한 삼각형과 해당 경계의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const Vector3D<F32>& v0, const Vector3D<F32>& v1, const Vector3D<F32>& v2)
			const noexcept;

		/**
		 * @brief 두 경계가 서로 겹치는지 검사합니다.
		 * @param[in] plane 평면
		 * @return 경계 볼륨이 평면의 앞쪽이나 뒤쪽에 있는지, 또는 평면과 교차하는지 나타내는 상태
		 */
		[[nodiscard]] PlaneIntersectionType Intersects(const Vector4D<F32>& plane) const noexcept;

		/**
		 * @brief 지정한 광선이 해당 경계과 교차하는지 검사합니다.
		 * @param[in] origin 원점
		 * @param[in] direction 방향
		 * @param distance 교차 지점까지 거리
		 * @return 광선과 해당 경계의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const Vector3D<F32>& origin, const Vector3D<F32>& direction, F32& distance)
			const noexcept;

		/**
		 * @brief `ContainedBy`를 처리합니다.
		 * @param[in] plane0 평면 0
		 * @param[in] plane1 평면 1
		 * @param[in] plane2 평면 2
		 * @param[in] plane3 평면 3
		 * @param[in] plane4 평면 4
		 * @param[in] plane5 평면 5
		 * @return 지정한 평면들이 둘러싼 공간에 대한 경계 볼륨의 포함 상태
		 */
		[[nodiscard]] ContainmentType ContainedBy(
			const Vector4D<F32>& plane0,
			const Vector4D<F32>& plane1,
			const Vector4D<F32>& plane2,
			const Vector4D<F32>& plane3,
			const Vector4D<F32>& plane4,
			const Vector4D<F32>& plane5) const noexcept;

		/**
		 * @brief 허용 오차 안에서 비교 대상이 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param epsilon 비교 시 허용할 오차
		 * @return 두 경계 볼륨의 대응 성분이 허용 오차 내에서 일치하는지 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const BoundingOrientedBox& lhs,
			const BoundingOrientedBox& rhs,
			F32                        epsilon = std::numeric_limits<F32>::epsilon()) noexcept;

		/**
		 * @brief `FromBoundingBox`를 생성합니다.
		 * @param[in] box `box`
		 * @return 지정한 경계 상자를 포함하는 방향이 있는 경계 상자
		 */
		[[nodiscard]] static BoundingOrientedBox CreateFromBoundingBox(const BoundingBox& box) noexcept;

		/**
		 * @brief `FromPoints`를 생성합니다.
		 * @param[in] points `points`
		 * @return 지정한 점들을 모두 포함하는 방향이 있는 경계 상자
		 */
		[[nodiscard]] static BoundingOrientedBox CreateFromPoints(std::span<const Vector3D<F32>> points) noexcept;

		/**
		 * @brief `FromPoints`를 생성합니다.
		 * @param count 개수
		 * @param[in] points `points`
		 * @param stride 간격
		 * @return 지정한 점들을 모두 포함하는 방향이 있는 경계 상자
		 */
		[[nodiscard]] static BoundingOrientedBox CreateFromPoints(
			USize                    count,
			const DirectX::XMFLOAT3* points,
			USize                    stride = sizeof(DirectX::XMFLOAT3)) noexcept;

	private:
		/**
		 * @brief 값.
		 */
		DirectX::BoundingOrientedBox value;
	};
}
