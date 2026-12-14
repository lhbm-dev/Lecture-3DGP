/**
 * @file
 * @brief 축에 정렬된 경계 상자의 변환과 충돌 질의를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "CollisionTypes.hpp"
#include "Matrix4x4.hpp"
#include "Quaternion.hpp"
#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	class BoundingOrientedBox;
	class BoundingSphere;

	/**
	 * @class BoundingBox
	 * @brief 축에 정렬된 경계 상자의 변환과 충돌 질의를 제공합니다.
	 */
	class BoundingBox
	{
	public:
		/**
		 * @brief 해당 경계 상자의 꼭짓점 수.
		 */
		static constexpr USize CORNER_COUNT = DirectX::BoundingBox::CORNER_COUNT;

		BoundingBox() noexcept;

		/**
		 * @brief 지정한 중심 좌표와 축별 반길이로 축 정렬 경계 상자를 초기화합니다.
		 * @param[in] center 경계 상자의 중심 좌표
		 * @param[in] extents 중심에서 각 면까지의 축별 반길이
		 */
		BoundingBox(const Vector3D<F32>& center, const Vector3D<F32>& extents) noexcept;

		BoundingBox(const BoundingBox& other) noexcept = default;

		/**
		 * @brief DirectXMath 축 정렬 경계 상자로부터 인스턴스를 초기화합니다.
		 * @param[in] source 복사할 DirectXMath 경계 상자
		 */
		explicit BoundingBox(const DirectX::BoundingBox& source) noexcept;
		BoundingBox& operator=(const BoundingBox& other) noexcept = default;

		BoundingBox(BoundingBox&& other) noexcept = default;
		BoundingBox& operator=(BoundingBox&& other) noexcept = default;

		[[nodiscard]] operator DirectX::BoundingBox() const noexcept;

		[[nodiscard]] bool operator==(const BoundingBox& other) const noexcept;
		[[nodiscard]] bool operator!=(const BoundingBox& other) const noexcept;

		[[nodiscard]] std::partial_ordering operator<=>(const BoundingBox& other) const noexcept;

		/**
		 * @brief 해당 경계 상자의 중심 좌표를 반환합니다.
		 * @return 경계 상자의 중심 좌표
		 */
		[[nodiscard]] Vector3D<F32> GetCenter() const noexcept;

		/**
		 * @brief 지정한 좌표로 해당 경계 상자의 중심을 설정합니다.
		 * @param[in] center 설정할 경계 상자의 중심 좌표
		 */
		void SetCenter(const Vector3D<F32>& center) noexcept;

		/**
		 * @brief 해당 경계 상자의 축별 반길이를 반환합니다.
		 * @return 상자 중심에서 각 면까지의 축별 거리
		 */
		[[nodiscard]] Vector3D<F32> GetExtents() const noexcept;

		/**
		 * @brief 지정한 거리로 해당 경계 상자의 축별 반길이를 설정합니다.
		 * @param[in] extents 상자 중심에서 각 면까지의 축별 거리
		 */
		void SetExtents(const Vector3D<F32>& extents) noexcept;

		/**
		 * @brief 지정한 값으로 해당 경계 상자의 중심과 반길이를 설정합니다.
		 * @param[in] center 경계 상자의 중심 좌표
		 * @param[in] extents 상자 중심에서 각 면까지의 축별 거리
		 */
		void Set(const Vector3D<F32>& center, const Vector3D<F32>& extents) noexcept;

		/**
		 * @brief 해당 경계 상자의 각 축 최소 좌표를 반환합니다.
		 * @return 경계 상자의 최소 모서리 좌표
		 */
		[[nodiscard]] Vector3D<F32> GetMin() const noexcept;

		/**
		 * @brief 해당 경계 상자의 각 축 최대 좌표를 반환합니다.
		 * @return 경계 상자의 최대 모서리 좌표
		 */
		[[nodiscard]] Vector3D<F32> GetMax() const noexcept;

		/**
		 * @brief 해당 경계 상자의 각 축 전체 길이를 반환합니다.
		 * @return 반길이의 두 배에 해당하는 축별 전체 크기
		 */
		[[nodiscard]] Vector3D<F32> GetSize() const noexcept;

		/**
		 * @brief 지정한 최소·최대 좌표로 해당 경계 상자의 범위를 설정합니다.
		 * @param[in] min 경계 상자의 각 축 최소 좌표
		 * @param[in] max 경계 상자의 각 축 최대 좌표
		 */
		void SetMinMax(const Vector3D<F32>& min, const Vector3D<F32>& max) noexcept;

		/**
		 * @brief 축 정렬 경계 상자를 이루는 수치가 모두 유한한지 확인합니다.
		 * @return 해당 형상 성분의 유한성 여부
		 */
		[[nodiscard]] bool IsFinite() const noexcept;

		/**
		 * @brief 축 정렬 경계 상자를 충돌 계산에 사용할 수 있는지 확인합니다.
		 * @return 해당 형상이 충돌 계산에 필요한 조건을 충족하는지 여부
		 */
		[[nodiscard]] bool IsValid() const noexcept;

		/**
		 * @brief 해당 경계 상자의 꼭짓점 좌표를 계산합니다.
		 * @return 해당 경계 상자의 꼭짓점 좌표 목록
		 */
		[[nodiscard]] std::array<Vector3D<F32>, CORNER_COUNT> GetCorners() const noexcept;

		/**
		 * @brief 해당 경계 상자의 여덟 꼭짓점을 지정한 버퍼에 기록합니다.
		 * @param[out] corners 꼭짓점 좌표를 저장할 출력 버퍼
		 */
		void GetCorners(std::span<Vector3D<F32>, CORNER_COUNT> corners) const noexcept;

		/**
		 * @brief 해당 경계 상자의 여덟 꼭짓점을 지정한 배열에 기록합니다.
		 * @param[out] corners 꼭짓점 좌표를 저장할 출력 배열 포인터
		 */
		void GetCorners(DirectX::XMFLOAT3* corners) const noexcept;

		/**
		 * @brief 지정한 변환 행렬을 해당 경계 상자에 적용한 새 경계 상자를 반환합니다.
		 * @param[in] matrix 적용할 변환 행렬
		 * @return 변환이 적용된 축 정렬 경계 상자
		 */
		[[nodiscard]] BoundingBox GetTransformed(const Matrix4x4<F32>& matrix) const noexcept;

		/**
		 * @brief 지정한 균일 크기·회전·이동을 해당 경계 상자에 적용한 새 경계 상자를 반환합니다.
		 * @param[in] scale 적용할 균일 크기 배율
		 * @param[in] rotation 적용할 회전
		 * @param[in] translation 적용할 평행이동
		 * @return 변환이 적용된 축 정렬 경계 상자
		 */
		[[nodiscard]] BoundingBox GetTransformed(
			F32                    scale,
			const Quaternion<F32>& rotation,
			const Vector3D<F32>&   translation) const noexcept;

		/**
		 * @brief 지정한 변환 행렬을 해당 경계 상자에 직접 적용합니다.
		 * @param[in] matrix 적용할 변환 행렬
		 */
		void Transform(const Matrix4x4<F32>& matrix) noexcept;

		/**
		 * @brief 지정한 균일 크기·회전·이동을 해당 경계 상자에 직접 적용합니다.
		 * @param[in] scale 적용할 균일 크기 배율
		 * @param[in] rotation 적용할 회전
		 * @param[in] translation 적용할 평행이동
		 */
		void Transform(F32 scale, const Quaternion<F32>& rotation, const Vector3D<F32>& translation) noexcept;

		/**
		 * @brief 지정한 변환 행렬을 해당 경계 상자에 적용하고 결과를 출력 변수에 저장합니다.
		 * @param[out] out 변환된 경계 상자를 저장할 변수
		 * @param[in] matrix 적용할 변환 행렬
		 */
		void Transform(BoundingBox& out, const Matrix4x4<F32>& matrix) const noexcept;

		/**
		 * @brief 지정한 균일 크기·회전·이동을 해당 경계 상자에 적용하고 결과를 출력 변수에 저장합니다.
		 * @param[out] out 변환된 경계 상자를 저장할 변수
		 * @param[in] scale 적용할 균일 크기 배율
		 * @param[in] rotation 적용할 회전
		 * @param[in] translation 적용할 평행이동
		 */
		void Transform(BoundingBox& out, F32 scale, const Quaternion<F32>& rotation, const Vector3D<F32>& translation)
			const noexcept;

		/**
		 * @brief 지정한 대상과 해당 충돌 영역의 포함 관계를 판정합니다.
		 * @param[in] point 포함 여부를 확인할 점의 좌표
		 * @return 포함·교차·분리 중 해당하는 관계
		 */
		[[nodiscard]] ContainmentType Contains(const Vector3D<F32>& point) const noexcept;

		/**
		 * @brief 지정한 대상과 해당 충돌 영역의 포함 관계를 판정합니다.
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
		 * @brief 지정한 대상과 해당 충돌 영역의 포함 관계를 판정합니다.
		 * @param[in] sphere 포함 여부를 확인할 경계 구
		 * @return 포함·교차·분리 중 해당하는 관계
		 */
		[[nodiscard]] ContainmentType Contains(const BoundingSphere& sphere) const noexcept;

		/**
		 * @brief 지정한 대상과 해당 충돌 영역의 포함 관계를 판정합니다.
		 * @param[in] box 포함 여부를 확인할 경계 상자
		 * @return 포함·교차·분리 중 해당하는 관계
		 */
		[[nodiscard]] ContainmentType Contains(const BoundingBox& box) const noexcept;

		/**
		 * @brief 지정한 대상과 해당 충돌 영역의 포함 관계를 판정합니다.
		 * @param[in] box 포함 여부를 확인할 경계 상자
		 * @return 포함·교차·분리 중 해당하는 관계
		 */
		[[nodiscard]] ContainmentType Contains(const BoundingOrientedBox& box) const noexcept;

		/**
		 * @brief 지정한 대상과 해당 충돌 영역의 포함 관계를 판정합니다.
		 * @param[in] frustum 포함 여부를 확인할 시야 절두체
		 * @return 포함·교차·분리 중 해당하는 관계
		 */
		[[nodiscard]] ContainmentType Contains(const DirectX::BoundingFrustum& frustum) const noexcept;

		/**
		 * @brief 지정한 대상이 해당 경계와 겹치는지 확인합니다.
		 * @param[in] sphere 교차 여부를 검사할 경계 구
		 * @return 지정한 대상과의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingSphere& sphere) const noexcept;

		/**
		 * @brief 지정한 대상이 해당 경계와 겹치는지 확인합니다.
		 * @param[in] box 교차 여부를 검사할 경계 상자
		 * @return 지정한 대상과의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingBox& box) const noexcept;

		/**
		 * @brief 지정한 대상이 해당 경계와 겹치는지 확인합니다.
		 * @param[in] box 교차 여부를 검사할 경계 상자
		 * @return 지정한 대상과의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingOrientedBox& box) const noexcept;

		/**
		 * @brief 지정한 대상이 해당 경계와 겹치는지 확인합니다.
		 * @param[in] frustum 교차 여부를 검사할 시야 절두체
		 * @return 지정한 대상과의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const DirectX::BoundingFrustum& frustum) const noexcept;

		/**
		 * @brief 입력 삼각형이 해당 경계와 교차하는지 검사합니다.
		 * @param[in] v0 삼각형의 첫 번째 정점
		 * @param[in] v1 삼각형의 두 번째 정점
		 * @param[in] v2 삼각형의 세 번째 정점
		 * @return 지정한 삼각형과 해당 경계의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const Vector3D<F32>& v0, const Vector3D<F32>& v1, const Vector3D<F32>& v2)
			const noexcept;

		/**
		 * @brief 해당 경계 상자와 지정한 평면의 위치 및 교차 관계를 판정합니다.
		 * @param[in] plane 법선과 원점 거리를 담은 평면 방정식 계수
		 * @return 평면 앞쪽·뒤쪽·교차 중 해당하는 상태
		 */
		[[nodiscard]] PlaneIntersectionType Intersects(const Vector4D<F32>& plane) const noexcept;

		/**
		 * @brief 지정한 광선이 해당 경계 상자와 교차하는지 검사합니다.
		 * @param[in] origin 광선의 시작 좌표
		 * @param[in] direction 광선의 진행 방향 벡터
		 * @param[out] distance 교차 시 시작점에서 교차 지점까지의 거리
		 * @return 광선과 해당 경계 상자의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const Vector3D<F32>& origin, const Vector3D<F32>& direction, F32& distance)
			const noexcept;

		/**
		 * @brief 지정한 여섯 평면이 둘러싼 공간에 대한 해당 경계 상자의 포함 상태를 판정합니다.
		 * @param[in] plane0 공간을 둘러싸는 첫 번째 평면
		 * @param[in] plane1 공간을 둘러싸는 두 번째 평면
		 * @param[in] plane2 공간을 둘러싸는 세 번째 평면
		 * @param[in] plane3 공간을 둘러싸는 네 번째 평면
		 * @param[in] plane4 공간을 둘러싸는 다섯 번째 평면
		 * @param[in] plane5 공간을 둘러싸는 여섯 번째 평면
		 * @return 지정한 평면들이 둘러싼 공간에 대한 포함 상태
		 */
		[[nodiscard]] ContainmentType ContainedBy(
			const Vector4D<F32>& plane0,
			const Vector4D<F32>& plane1,
			const Vector4D<F32>& plane2,
			const Vector4D<F32>& plane3,
			const Vector4D<F32>& plane4,
			const Vector4D<F32>& plane5) const noexcept;

		/**
		 * @brief 허용 오차 안에서 두 경계 상자의 중심과 반길이가 같은지 확인합니다.
		 * @param[in] lhs 비교할 첫 번째 경계 상자
		 * @param[in] rhs 비교할 두 번째 경계 상자
		 * @param[in] epsilon 성분 비교 시 허용할 오차
		 * @return 대응 성분이 모두 허용 오차 내에서 일치하는지 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const BoundingBox& lhs,
			const BoundingBox& rhs,
			F32                epsilon = std::numeric_limits<F32>::epsilon()) noexcept;

		/**
		 * @brief 두 축 정렬 경계 상자를 모두 포함하는 병합 경계 상자를 생성합니다.
		 * @param[in] b1 병합할 첫 번째 경계 상자
		 * @param[in] b2 병합할 두 번째 경계 상자
		 * @return 지정한 두 경계 상자를 모두 포함하는 축 정렬 경계 상자
		 */
		[[nodiscard]] static BoundingBox CreateMerged(const BoundingBox& b1, const BoundingBox& b2) noexcept;

		/**
		 * @brief 지정한 경계 구를 감싸는 축 정렬 경계 상자를 생성합니다.
		 * @param[in] sphere 감쌀 대상 경계 구
		 * @return 지정한 경계 구를 포함하는 축 정렬 경계 상자
		 */
		[[nodiscard]] static BoundingBox CreateFromSphere(const BoundingSphere& sphere) noexcept;

		/**
		 * @brief 지정한 최소·최대 좌표로 축 정렬 경계 상자를 생성합니다.
		 * @param[in] min 각 축의 최소 좌표
		 * @param[in] max 각 축의 최대 좌표
		 * @return 지정한 범위로 정의한 축 정렬 경계 상자
		 */
		[[nodiscard]] static BoundingBox CreateFromMinMax(const Vector3D<F32>& min, const Vector3D<F32>& max) noexcept;

		/**
		 * @brief 지정한 두 점을 모두 포함하는 축 정렬 경계 상자를 생성합니다.
		 * @param[in] point1 포함할 첫 번째 점의 좌표
		 * @param[in] point2 포함할 두 번째 점의 좌표
		 * @return 지정한 두 점을 모두 포함하는 축 정렬 경계 상자
		 */
		[[nodiscard]] static BoundingBox CreateFromPoints(
			const Vector3D<F32>& point1,
			const Vector3D<F32>& point2) noexcept;

		/**
		 * @brief 지정한 정점 목록을 모두 포함하는 축 정렬 경계 상자를 생성합니다.
		 * @param[in] points 경계 상자를 계산할 정점 목록
		 * @return 지정한 정점들을 모두 포함하는 축 정렬 경계 상자
		 */
		[[nodiscard]] static BoundingBox CreateFromPoints(std::span<const Vector3D<F32>> points) noexcept;

		/**
		 * @brief 지정한 원시 정점 버퍼의 모든 점을 포함하는 축 정렬 경계 상자를 생성합니다.
		 * @param[in] count 정점 버퍼에 담긴 점의 개수
		 * @param[in] points 첫 번째 정점 좌표를 가리키는 포인터
		 * @param[in] stride 연속한 정점 사이의 바이트 간격
		 * @return 지정한 정점들을 모두 포함하는 축 정렬 경계 상자
		 */
		[[nodiscard]] static BoundingBox CreateFromPoints(
			USize                    count,
			const DirectX::XMFLOAT3* points,
			USize                    stride = sizeof(DirectX::XMFLOAT3)) noexcept;

	private:
		/**
		 * @brief 축 정렬 경계 상자의 중심과 반크기.
		 */
		DirectX::BoundingBox value;
	};
}
