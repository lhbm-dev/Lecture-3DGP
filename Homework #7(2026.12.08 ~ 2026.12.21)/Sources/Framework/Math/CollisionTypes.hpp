/**
 * @file
 * @brief 경계 볼륨 사이의 분리, 교차 및 포함 관계를 선언합니다.
 */

#pragma once

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

#include "Quaternion.hpp"
#include "Vector3D.hpp"
#include "Vector4D.hpp"

namespace TUK
{
	/**
	 * @enum ContainmentType
	 * @brief 경계 볼륨 사이의 분리, 교차 및 포함 관계를 정의합니다.
	 */
	enum class ContainmentType : U8
	{
		/**
		 * @brief 검사 대상과 서로 겹치지 않는 관계를 의미합니다.
		 */
		DISJOINT = DirectX::ContainmentType::DISJOINT,

		/**
		 * @brief 검사 대상과 일부가 겹치는 관계를 의미합니다.
		 */
		INTERSECTS = DirectX::ContainmentType::INTERSECTS,

		/**
		 * @brief 검사 대상을 완전히 포함하는 관계를 의미합니다.
		 */
		CONTAINS = DirectX::ContainmentType::CONTAINS
	};

	/**
	 * @enum PlaneIntersectionType
	 * @brief 경계 볼륨과 평면 사이의 앞·뒤 위치 및 교차 상태를 정의합니다.
	 */
	enum class PlaneIntersectionType : U8
	{
		/**
		 * @brief 평면의 법선 방향 쪽에 위치한 상태를 의미합니다.
		 */
		FRONT = DirectX::PlaneIntersectionType::FRONT,

		/**
		 * @brief 평면과 교차하는 상태를 의미합니다.
		 */
		INTERSECTING = DirectX::PlaneIntersectionType::INTERSECTING,

		/**
		 * @brief 평면의 법선 반대쪽에 위치한 상태를 의미합니다.
		 */
		BACK = DirectX::PlaneIntersectionType::BACK
	};

	namespace Detail
	{
		/**
		 * @brief 지정한 평면 방정식 계수를 정규화해 SIMD 벡터로 반환합니다.
		 * @param[in] plane 법선과 원점 거리를 담은 평면 계수 벡터
		 * @return 정규화된 평면 계수 SIMD 벡터
		 */
		[[nodiscard]] DirectX::XMVECTOR NormalizePlane(const Vector4D<F32>& plane) noexcept;

		/**
		 * @brief 지정한 방향 벡터를 정규화해 SIMD 벡터로 반환합니다.
		 * @param[in] direction 정규화할 3차원 방향 벡터
		 * @return 길이가 1로 정규화된 방향 SIMD 벡터
		 */
		[[nodiscard]] DirectX::XMVECTOR NormalizeDirection(const Vector3D<F32>& direction) noexcept;

		/**
		 * @brief 지정한 회전 쿼터니언의 유효성을 검사하고 정규화해 반환합니다.
		 * @param[in] rotation 정규화할 회전 쿼터니언
		 * @return 크기가 1로 정규화된 회전 쿼터니언
		 */
		[[nodiscard]] Quaternion<F32> NormalizeRotation(const Quaternion<F32>& rotation) noexcept;

		/**
		 * @brief 지정한 세 정점이 넓이가 0인 퇴화 삼각형이 아닌지 검사합니다.
		 * @param[in] v0 삼각형의 첫 번째 정점
		 * @param[in] v1 삼각형의 두 번째 정점
		 * @param[in] v2 삼각형의 세 번째 정점
		 */
		void AssertNonDegenerateTriangle(
			const Vector3D<F32>& v0,
			const Vector3D<F32>& v1,
			const Vector3D<F32>& v2) noexcept;

		/**
		 * @brief 연속된 3차원 벡터 목록을 DirectXMath 정점 포인터로 해석해 반환합니다.
		 * @param[in] points 비어 있지 않은 3차원 정점 목록
		 * @return 첫 번째 정점을 가리키는 DirectX::XMFLOAT3 포인터
		 */
		[[nodiscard]] const DirectX::XMFLOAT3* AsXMFloat3Pointer(std::span<const Vector3D<F32>> points) noexcept;

		/**
		 * @brief 지정한 DirectX 경계 상자의 여덟 꼭짓점 좌표를 추출해 반환합니다.
		 * @tparam TDirectXBox 꼭짓점을 조회할 DirectX 경계 상자 타입
		 * @param[in] box 꼭짓점을 추출할 DirectX 경계 상자
		 * @return 경계 상자의 여덟 꼭짓점 좌표 배열
		 */
		template <class TDirectXBox>
		[[nodiscard]] std::array<Vector3D<F32>, 8> ExtractCorners(const TDirectXBox& box) noexcept;

		/**
		 * @brief 지정한 DirectX 경계 상자의 여덟 꼭짓점 좌표를 출력 버퍼에 기록합니다.
		 * @tparam TDirectXBox 꼭짓점을 조회할 DirectX 경계 상자 타입
		 * @param[in] box 꼭짓점을 추출할 DirectX 경계 상자
		 * @param[out] corners 추출한 여덟 꼭짓점 좌표를 저장할 출력 버퍼
		 */
		template <class TDirectXBox>
		void ExtractCorners(const TDirectXBox& box, std::span<Vector3D<F32>, 8> corners) noexcept;

		inline DirectX::XMVECTOR NormalizePlane(const Vector4D<F32>& plane) noexcept
		{
			const Vector3D<F32> normal(plane.GetX(), plane.GetY(), plane.GetZ());
			ASSERT_FMT(plane.IsFinite(), "plane의 성분이 유한한 값이 아닙니다.");
			ASSERT_FMT(normal.GetSqrMagnitude() > std::numeric_limits<F32>::epsilon(), "plane의 법선 벡터가 0입니다.");

			return DirectX::XMPlaneNormalize(Vector4D<F32>::Load(plane));
		}

		inline DirectX::XMVECTOR NormalizeDirection(const Vector3D<F32>& direction) noexcept
		{
			ASSERT_FMT(direction.IsFinite(), "direction의 성분이 유한한 값이 아닙니다.");
			ASSERT_FMT(direction.GetSqrMagnitude() > std::numeric_limits<F32>::epsilon(), "direction이 0 벡터입니다.");

			return Vector3D<F32>::Load(Vector3D<F32>::Normalize(direction));
		}

		inline Quaternion<F32> NormalizeRotation(const Quaternion<F32>& rotation) noexcept
		{
			ASSERT_FMT(rotation.IsFinite(), "rotation의 성분이 유한한 값이 아닙니다.");
			ASSERT_FMT(
				rotation.GetSqrMagnitude() > std::numeric_limits<F32>::epsilon(),
				"rotation이 0 쿼터니언입니다.");

			return Quaternion<F32>::Normalize(rotation);
		}

		inline void AssertNonDegenerateTriangle(
			const Vector3D<F32>& v0,
			const Vector3D<F32>& v1,
			const Vector3D<F32>& v2) noexcept
		{
			const Vector3D<F32> normal = Vector3D<F32>::Cross(v1 - v0, v2 - v0);
			ASSERT_FMT(normal.GetSqrMagnitude() > 0.0f, "삼각형이 퇴화(degenerate) 상태입니다.");
		}

		inline const DirectX::XMFLOAT3* AsXMFloat3Pointer(std::span<const Vector3D<F32>> points) noexcept
		{
			static_assert(sizeof(Vector3D<F32>) == sizeof(DirectX::XMFLOAT3));
			static_assert(alignof(Vector3D<F32>) == alignof(DirectX::XMFLOAT3));
			static_assert(std::is_standard_layout_v<Vector3D<F32>>);

			ASSERT_FMT(!points.empty(), "points가 비어 있습니다.");

			return reinterpret_cast<const DirectX::XMFLOAT3*>(points.data());
		}

		template <class TDirectXBox>
		std::array<Vector3D<F32>, 8> ExtractCorners(const TDirectXBox& box) noexcept
		{
			std::array<Vector3D<F32>, 8> corners{};
			ExtractCorners(box, corners);
			return corners;
		}

		template <class TDirectXBox>
		void ExtractCorners(const TDirectXBox& box, std::span<Vector3D<F32>, 8> corners) noexcept
		{
			std::array<DirectX::XMFLOAT3, 8> rawCorners{};
			box.GetCorners(rawCorners.data());

			for (USize index = 0; index < rawCorners.size(); ++index)
			{
				corners[index] = Vector3D<F32>(rawCorners[index]);
			}
		}
	}
}
