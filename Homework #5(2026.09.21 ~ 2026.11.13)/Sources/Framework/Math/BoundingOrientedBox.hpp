/**
 * @file
 * @brief 방향을 가진 경계 상자의 변환과 충돌 질의 클래스를 선언합니다.
 */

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
		 * @brief 지정한 중심, 반길이, 회전으로 방향성 경계 상자를 생성합니다.
		 * @param[in] center 경계 상자의 중심 좌표
		 * @param[in] extents 상자 중심에서 각 면까지의 로컬 축별 반길이
		 * @param[in] orientation 경계 상자의 축 방향을 정하는 회전 사원수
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
		 * @brief 해당 경계 상자의 중심 좌표를 반환합니다.
		 * @return 경계 상자 중심 좌표
		 */
		[[nodiscard]] Vector3D<F32> GetCenter() const noexcept;

		/**
		 * @brief 지정한 좌표로 해당 경계 상자의 중심을 설정합니다.
		 * @param[in] center 새로 설정할 경계 상자 중심 좌표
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
		 * @brief 해당 경계 상자의 축별 전체 폭을 반환합니다.
		 * @return 중심 반길이의 두 배에 해당하는 로컬 축별 전체 크기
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
		 * @param[out] corners 경계 상자의 꼭짓점 좌표를 저장할 공간
		 */
		void GetCorners(std::span<Vector3D<F32>, CORNER_COUNT> corners) const noexcept;

		/**
		 * @brief 해당 경계 상자의 꼭짓점을 지정한 저장소에 기록합니다.
		 * @param[out] corners 경계 상자의 꼭짓점 좌표를 저장할 배열 포인터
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
		 * @param[in] scale 충돌 영역에 적용할 크기 배율
		 * @param[in] rotation 충돌 영역에 적용할 회전
		 * @param[in] translation 충돌 영역에 적용할 평행이동
		 * @return 지정한 변환이 적용된 충돌 영역
		 */
		[[nodiscard]] BoundingOrientedBox GetTransformed(
			F32                    scale,
			const Quaternion<F32>& rotation,
			const Vector3D<F32>&   translation) const noexcept;

		/**
		 * @brief 지정한 변환 행렬로 해당 방향성 경계 상자를 제자리에서 변환합니다.
		 * @param[in] matrix 충돌 영역에 적용할 변환 행렬
		 */
		void Transform(const Matrix4x4<F32>& matrix) noexcept;

		/**
		 * @brief 지정한 크기 배율, 회전, 평행이동으로 해당 방향성 경계 상자를 제자리에서 변환합니다.
		 * @param[in] scale 충돌 영역에 적용할 크기 배율
		 * @param[in] rotation 충돌 영역에 적용할 회전
		 * @param[in] translation 충돌 영역에 적용할 평행이동
		 */
		void Transform(F32 scale, const Quaternion<F32>& rotation, const Vector3D<F32>& translation) noexcept;

		/**
		 * @brief 지정한 변환을 충돌 영역에 적용하고 결과를 출력 인자에 저장합니다.
		 * @param[out] out 변환된 충돌 영역을 저장할 변수
		 * @param[in] matrix 충돌 영역에 적용할 변환 행렬
		 */
		void Transform(BoundingOrientedBox& out, const Matrix4x4<F32>& matrix) const noexcept;

		/**
		 * @brief 지정한 변환을 충돌 영역에 적용하고 결과를 출력 인자에 저장합니다.
		 * @param[out] out 변환된 충돌 영역을 저장할 변수
		 * @param[in] scale 충돌 영역에 적용할 크기 배율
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
		 * @brief 지정한 경계 구가 해당 방향성 경계 상자와 겹치는지 확인합니다.
		 * @param[in] sphere 교차 여부를 검사할 경계 구
		 * @return 지정한 경계 구와의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingSphere& sphere) const noexcept;

		/**
		 * @brief 지정한 축 정렬 경계 상자가 해당 방향성 경계 상자와 겹치는지 확인합니다.
		 * @param[in] box 교차 여부를 검사할 축 정렬 경계 상자
		 * @return 지정한 축 정렬 경계 상자와의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingBox& box) const noexcept;

		/**
		 * @brief 지정한 방향성 경계 상자가 해당 방향성 경계 상자와 겹치는지 확인합니다.
		 * @param[in] box 교차 여부를 검사할 방향성 경계 상자
		 * @return 지정한 방향성 경계 상자와의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const BoundingOrientedBox& box) const noexcept;

		/**
		 * @brief 지정한 절두체가 해당 방향성 경계 상자와 겹치는지 확인합니다.
		 * @param[in] frustum 교차 여부를 검사할 시야 절두체
		 * @return 지정한 절두체와의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const DirectX::BoundingFrustum& frustum) const noexcept;

		/**
		 * @brief 입력 삼각형이 해당 경계와 교차하는지 검사합니다.
		 * @param[in] v0 검사할 삼각형의 첫 번째 꼭짓점
		 * @param[in] v1 검사할 삼각형의 두 번째 꼭짓점
		 * @param[in] v2 검사할 삼각형의 세 번째 꼭짓점
		 * @return 지정한 삼각형과 해당 경계의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const Vector3D<F32>& v0, const Vector3D<F32>& v1, const Vector3D<F32>& v2)
			const noexcept;

		/**
		 * @brief 지정한 평면과 해당 경계 상자의 위치 관계 및 교차 여부를 검사합니다.
		 * @param[in] plane 비교할 평면 방정식 계수
		 * @return 경계 상자가 평면의 앞쪽·뒤쪽에 있는지, 또는 교차하는지 나타내는 상태
		 */
		[[nodiscard]] PlaneIntersectionType Intersects(const Vector4D<F32>& plane) const noexcept;

		/**
		 * @brief 지정한 광선이 해당 경계와 교차하는지 검사합니다.
		 * @param[in] origin 광선의 시작 원점
		 * @param[in] direction 광선의 진행 방향
		 * @param[out] distance 교차 시 광선 원점으로부터 교차 지점까지의 거리
		 * @return 광선과 해당 경계의 교차 여부
		 */
		[[nodiscard]] bool Intersects(const Vector3D<F32>& origin, const Vector3D<F32>& direction, F32& distance)
			const noexcept;

		/**
		 * @brief 여섯 개의 평면이 둘러싼 볼륨에 해당 경계 상자가 포함되는지 판정합니다.
		 * @param[in] plane0 볼륨을 구성하는 첫 번째 평면
		 * @param[in] plane1 볼륨을 구성하는 두 번째 평면
		 * @param[in] plane2 볼륨을 구성하는 세 번째 평면
		 * @param[in] plane3 볼륨을 구성하는 네 번째 평면
		 * @param[in] plane4 볼륨을 구성하는 다섯 번째 평면
		 * @param[in] plane5 볼륨을 구성하는 여섯 번째 평면
		 * @return 지정한 평면들이 둘러싼 공간에 대한 경계 상자의 포함 상태
		 */
		[[nodiscard]] ContainmentType ContainedBy(
			const Vector4D<F32>& plane0,
			const Vector4D<F32>& plane1,
			const Vector4D<F32>& plane2,
			const Vector4D<F32>& plane3,
			const Vector4D<F32>& plane4,
			const Vector4D<F32>& plane5) const noexcept;

		/**
		 * @brief 허용 오차 안에서 두 경계 상자가 같은지 확인합니다.
		 * @param[in] lhs 왼쪽 피연산자
		 * @param[in] rhs 오른쪽 피연산자
		 * @param[in] epsilon 비교 시 허용할 오차
		 * @return 두 경계 상자의 대응 성분이 허용 오차 내에서 일치하는지 여부
		 */
		[[nodiscard]] static bool IsApproximately(
			const BoundingOrientedBox& lhs,
			const BoundingOrientedBox& rhs,
			F32                        epsilon = std::numeric_limits<F32>::epsilon()) noexcept;

		/**
		 * @brief 지정한 축 정렬 경계 상자를 감싸는 방향성 경계 상자를 생성합니다.
		 * @param[in] box 변환할 원본 축 정렬 경계 상자
		 * @return 지정한 경계 상자를 포함하는 방향성 경계 상자
		 */
		[[nodiscard]] static BoundingOrientedBox CreateFromBoundingBox(const BoundingBox& box) noexcept;

		/**
		 * @brief 지정한 점 목록을 모두 포함하는 방향성 경계 상자를 생성합니다.
		 * @param[in] points 경계 상자를 계산할 점들의 읽기 전용 범위
		 * @return 지정한 점들을 모두 포함하는 방향성 경계 상자
		 */
		[[nodiscard]] static BoundingOrientedBox CreateFromPoints(std::span<const Vector3D<F32>> points) noexcept;

		/**
		 * @brief 정점 스트라이드 간격으로 배치된 점 배열을 모두 포함하는 방향성 경계 상자를 생성합니다.
		 * @param[in] count 배열에 포함된 점 개수
		 * @param[in] points 점 위치 데이터의 시작 포인터
		 * @param[in] stride 연속된 두 점 위치 사이의 바이트 간격
		 * @return 지정한 점들을 모두 포함하는 방향성 경계 상자
		 */
		[[nodiscard]] static BoundingOrientedBox CreateFromPoints(
			USize                    count,
			const DirectX::XMFLOAT3* points,
			USize                    stride = sizeof(DirectX::XMFLOAT3)) noexcept;

	private:
		/**
		 * @brief 래핑된 DirectX 방향성 경계 상자 데이터.
		 */
		DirectX::BoundingOrientedBox value;
	};
}
