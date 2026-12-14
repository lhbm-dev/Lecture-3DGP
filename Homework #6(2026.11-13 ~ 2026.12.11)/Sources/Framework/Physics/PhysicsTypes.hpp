/**
 * @file
 * @brief 광선, 충돌 레이어 마스크, 광선 적중 결과 및 충돌 정보를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Math/Vector3D.hpp"

namespace TUK
{
	class Collider;
	class Entity;
	class Transform;

	/**
	 * @struct Ray
	 * @brief 시작 위치와 진행 방향을 갖는 광선을 정의합니다.
	 */
	struct Ray final
	{
		/**
		 * @brief 광선 위에서 시작점으로부터 지정한 거리만큼 떨어진 좌표를 반환합니다.
		 * @param[in] distance 시작점으로부터의 거리
		 * @return 광선 위의 월드 좌표
		 */
		[[nodiscard]] Vector3D<F32> GetPoint(F32 distance) const noexcept;

		/**
		 * @brief 광선의 시작 위치.
		 */
		Vector3D<F32> origin = Vector3D<F32>::GetZero();

		/**
		 * @brief 광선의 진행 방향.
		 */
		Vector3D<F32> direction = Vector3D<F32>::GetForward();
	};

	/**
	 * @struct LayerMask
	 * @brief 최대 32개의 물리 레이어를 비트 플래그로 표현하는 필터를 정의합니다.
	 */
	struct LayerMask final
	{
		/**
		 * @brief 지원하는 최대 물리 레이어 개수.
		 */
		static constexpr U8 MAX_LAYER_COUNT = 32;

		/**
		 * @brief 어떤 레이어도 포함하지 않는 마스크 값.
		 */
		static constexpr U32 NONE = 0u;

		/**
		 * @brief 모든 레이어를 포함하는 마스크 값.
		 */
		static constexpr U32 ALL = 0xFFFFFFFFu;

		constexpr LayerMask() noexcept = default;

		/**
		 * @brief 지정한 32비트 마스크 값으로 레이어 필터를 초기화합니다.
		 * @param[in] bitmask 포함할 레이어 비트가 설정된 32비트 마스크 값
		 */
		constexpr explicit LayerMask(U32 bitmask) noexcept;

		/**
		 * @brief 지정한 단일 레이어만 포함하는 마스크를 생성합니다.
		 * @param[in] layer 포함할 레이어 번호(0~31)
		 * @return 해당 레이어 비트가 설정된 마스크
		 */
		[[nodiscard]] static constexpr LayerMask FromLayer(U8 layer) noexcept;

		/**
		 * @brief 지정한 레이어가 마스크에 포함되어 있는지 확인합니다.
		 * @param[in] layer 확인할 레이어 번호(0~31)
		 * @return 포함 여부
		 */
		[[nodiscard]] constexpr bool Contains(U8 layer) const noexcept;

		/**
		 * @brief 내부 비트마스크 값을 반환합니다.
		 * @return 32비트 레이어 마스크
		 */
		[[nodiscard]] constexpr U32 GetValue() const noexcept;

		[[nodiscard]] constexpr LayerMask operator|(LayerMask other) const noexcept;
		[[nodiscard]] constexpr LayerMask operator&(LayerMask other) const noexcept;
		[[nodiscard]] constexpr LayerMask operator~() const noexcept;

	private:
		/**
		 * @brief 레이어 비트마스크 값.
		 */
		U32 value = ALL;
	};

	/**
	 * @struct RaycastHit
	 * @brief 광선 충돌 질의에서 검출한 교차 결과를 정의합니다.
	 */
	struct RaycastHit final
	{
		/**
		 * @brief 충돌한 엔티티.
		 */
		Entity* entity = nullptr;

		/**
		 * @brief 충돌한 콜라이더.
		 */
		Collider* collider = nullptr;

		/**
		 * @brief 충돌한 엔티티의 변환 컴포넌트.
		 */
		Transform* transform = nullptr;

		/**
		 * @brief 광선과 콜라이더가 교차한 월드 좌표.
		 */
		Vector3D<F32> point = Vector3D<F32>::GetZero();

		/**
		 * @brief 광선 시작점에서 교차 지점까지의 거리.
		 */
		F32 distance = 0.0f;
	};

	/**
	 * @struct Collision
	 * @brief 두 비트리거 콜라이더 사이의 충돌 이벤트 정보를 정의합니다.
	 */
	struct Collision final
	{
		/**
		 * @brief 충돌한 상대 엔티티.
		 */
		Entity* entity = nullptr;

		/**
		 * @brief 충돌한 상대 콜라이더.
		 */
		Collider* collider = nullptr;

		/**
		 * @brief 충돌 이벤트가 발생한 자신의 콜라이더.
		 */
		Collider* selfCollider = nullptr;

		/**
		 * @brief 충돌한 상대 엔티티의 변환 컴포넌트.
		 */
		Transform* transform = nullptr;
	};

	inline Vector3D<F32> Ray::GetPoint(F32 distance) const noexcept
	{
		const Vector3D<F32> unitDirection =
			direction.IsZero() ? Vector3D<F32>::GetForward() : direction.GetNormalized();
		return origin + unitDirection * distance;
	}

	constexpr LayerMask::LayerMask(U32 bitmask) noexcept
		: value(bitmask)
	{
	}

	constexpr LayerMask LayerMask::FromLayer(U8 layer) noexcept
	{
		if (layer >= MAX_LAYER_COUNT)
		{
			return LayerMask(NONE);
		}

		return LayerMask(1u << layer);
	}

	constexpr bool LayerMask::Contains(U8 layer) const noexcept
	{
		if (layer >= MAX_LAYER_COUNT)
		{
			return false;
		}

		return (value & (1u << layer)) != 0u;
	}

	constexpr U32 LayerMask::GetValue() const noexcept
	{
		return value;
	}

	constexpr LayerMask LayerMask::operator|(LayerMask other) const noexcept
	{
		return LayerMask(value | other.value);
	}

	constexpr LayerMask LayerMask::operator&(LayerMask other) const noexcept
	{
		return LayerMask(value & other.value);
	}

	constexpr LayerMask LayerMask::operator~() const noexcept
	{
		return LayerMask(~value);
	}
}
