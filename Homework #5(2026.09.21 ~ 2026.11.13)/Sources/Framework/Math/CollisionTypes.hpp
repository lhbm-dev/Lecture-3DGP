/**
 * @file
 * @brief 경계 볼륨 간 교차와 평면 위치 판정 결과 열거형을 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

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
	 * @brief 경계 볼륨이 평면의 어느 쪽에 있는지 또는 평면과 교차하는지를 정의합니다.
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
		 * @brief 평면 방정식 벡터의 유한성과 법선 크기를 검증한 뒤 정규화된 DirectXMath 평면 벡터를 반환합니다.
		 * @param[in] plane 정규화할 평면 계수 `(a, b, c, d)`
		 * @return 정규화된 DirectXMath 평면 벡터
		 */
		[[nodiscard]] DirectX::XMVECTOR NormalizePlane(const Vector4D<F32>& plane) noexcept;

		/**
		 * @brief 방향 벡터의 유한성과 영 벡터 여부를 검증한 뒤 정규화된 DirectXMath 벡터를 반환합니다.
		 * @param[in] direction 정규화할 3차원 방향 벡터
		 * @return 정규화된 DirectXMath 방향 벡터
		 */
		[[nodiscard]] DirectX::XMVECTOR NormalizeDirection(const Vector3D<F32>& direction) noexcept;

		/**
		 * @brief 회전 사원수의 유한성과 영 크기를 검증한 뒤 정규화된 회전을 반환합니다.
		 * @param[in] rotation 정규화할 회전 사원수
		 * @return 정규화된 회전 사원수
		 */
		[[nodiscard]] Quaternion<F32> NormalizeRotation(const Quaternion<F32>& rotation) noexcept;

		/**
		 * @brief 세 꼭짓점이 퇴화하지 않은 유효한 삼각형을 이루는지 단언합니다.
		 * @param[in] v0 삼각형의 첫 번째 꼭짓점
		 * @param[in] v1 삼각형의 두 번째 꼭짓점
		 * @param[in] v2 삼각형의 세 번째 꼭짓점
		 */
		void AssertNonDegenerateTriangle(
			const Vector3D<F32>& v0,
			const Vector3D<F32>& v1,
			const Vector3D<F32>& v2) noexcept;

		/**
		 * @brief 연속된 3차원 벡터 범위를 비어 있지 않음을 검증해 `XMFLOAT3` 포인터로 반환합니다.
		 * @param[in] points 변환할 3차원 점 목록
		 * @return `XMFLOAT3` 배열 시작 포인터
		 */
		[[nodiscard]] const DirectX::XMFLOAT3* AsXMFloat3Pointer(std::span<const Vector3D<F32>> points) noexcept;

		/**
		 * @brief DirectX 경계 상자에서 8개 꼭짓점 좌표를 추출해 배열로 반환합니다.
		 * @tparam TDirectXBox `GetCorners` 메서드를 제공하는 DirectX 경계 상자 타입
		 * @param[in] box 꼭짓점을 추출할 DirectX 경계 상자
		 * @return 8개 꼭짓점의 3차원 좌표 배열
		 */
		template <class TDirectXBox>
		[[nodiscard]] std::array<Vector3D<F32>, 8> ExtractCorners(const TDirectXBox& box) noexcept;

		/**
		 * @brief DirectX 경계 상자의 8개 꼭짓점 좌표를 지정한 범위 버퍼에 기록합니다.
		 * @tparam TDirectXBox `GetCorners` 메서드를 제공하는 DirectX 경계 상자 타입
		 * @param[in] box 꼭짓점을 추출할 DirectX 경계 상자
		 * @param[out] corners 추출한 8개 꼭짓점 좌표를 저장할 출력 범위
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
