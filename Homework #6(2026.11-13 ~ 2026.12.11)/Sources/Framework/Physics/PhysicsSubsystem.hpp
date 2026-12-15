/**
 * @file
 * @brief 활성 충돌체를 관리하고 공간 질의와 고정 시간 간격 충돌 이벤트를 선언합니다.
 */

#pragma once

#include <array>
#include <compare>
#include <functional>
#include <limits>
#include <map>
#include <span>
#include <unordered_set>
#include <vector>

#include "../Core/AppSubsystem.hpp"
#include "../Core/Delegate.hpp"
#include "../Core/Types.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "PhysicsTypes.hpp"

namespace TUK
{
	class Collider;

	/**
	 * @class PhysicsSubsystem
	 * @brief 활성 충돌체를 관리하고 공간 질의와 고정 시간 간격 충돌 이벤트를 제공합니다.
	 */
	class PhysicsSubsystem final : public AppSubsystem
	{
	public:
		PhysicsSubsystem() noexcept;

		/**
		 * @brief 지정한 콜라이더를 물리 검사 목록에 추가합니다.
		 * @param[in] collider 추가할 콜라이더 포인터
		 */
		void AddCollider(Collider* collider);

		/**
		 * @brief 지정한 콜라이더를 물리 검사 목록과 활성 접촉 쌍에서 제거합니다.
		 * @param[in] collider 제거할 콜라이더 포인터
		 */
		void RemoveCollider(Collider* collider) noexcept;

		/**
		 * @brief 현재 등록된 콜라이더 목록을 반환합니다.
		 * @return 등록된 콜라이더 포인터 범위
		 */
		[[nodiscard]] std::span<Collider* const> GetColliders() const noexcept;

		/**
		 * @brief 두 물리 레이어 사이의 충돌 검사 활성화 여부를 설정합니다.
		 * @param[in] layerA 첫 번째 레이어 번호(0~31)
		 * @param[in] layerB 두 번째 레이어 번호(0~31)
		 * @param[in] enabled 충돌을 허용하려면 참, 무시하려면 거짓
		 */
		void SetLayerCollision(U8 layerA, U8 layerB, bool enabled) noexcept;

		/**
		 * @brief 두 물리 레이어가 서로 충돌 검사 대상인지 확인합니다.
		 * @param[in] layerA 첫 번째 레이어 번호(0~31)
		 * @param[in] layerB 두 번째 레이어 번호(0~31)
		 * @return 충돌 허용 여부
		 */
		[[nodiscard]] bool CanLayersCollide(U8 layerA, U8 layerB) const noexcept;

		/**
		 * @brief 지정한 광선과 가장 먼저 교차하는 콜라이더를 찾습니다.
		 * @param[in] ray 검사할 광선
		 * @param[out] outHit 가장 가까운 교차 결과
		 * @param[in] maxDistance 검사할 최대 거리
		 * @param[in] layerMask 검사에 포함할 레이어 마스크
		 * @param[in] accept 검사 전에 적용할 선택적 콜라이더 필터
		 * @return 교차한 콜라이더가 있으면 참, 없으면 거짓
		 * @note 필터는 질의 중 콜라이더 등록 상태를 변경하지 않아야 합니다.
		 */
		[[nodiscard]] bool Raycast(
			const Ray&                        ray,
			RaycastHit&                       outHit,
			F32                               maxDistance = std::numeric_limits<F32>::max(),
			LayerMask                         layerMask = LayerMask(LayerMask::ALL),
			const Predicate<const Collider*>& accept = {}) const;

		/**
		 * @brief 지정한 시작점과 방향의 광선과 가장 먼저 교차하는 콜라이더를 찾습니다.
		 * @param[in] origin 광선 시작 위치
		 * @param[in] direction 광선 진행 방향
		 * @param[out] outHit 가장 가까운 교차 결과
		 * @param[in] maxDistance 검사할 최대 거리
		 * @param[in] layerMask 검사에 포함할 레이어 마스크
		 * @return 교차한 콜라이더가 있으면 참, 없으면 거짓
		 */
		[[nodiscard]] bool Raycast(
			const Vector3D<F32>& origin,
			const Vector3D<F32>& direction,
			RaycastHit&          outHit,
			F32                  maxDistance = std::numeric_limits<F32>::max(),
			LayerMask            layerMask = LayerMask(LayerMask::ALL)) const noexcept;

		/**
		 * @brief 지정한 광선과 교차하는 모든 콜라이더를 거리 오름차순으로 반환합니다.
		 * @param[in] ray 검사할 광선
		 * @param[in] maxDistance 검사할 최대 거리
		 * @param[in] layerMask 검사에 포함할 레이어 마스크
		 * @return 거리순으로 정렬된 교차 결과 목록
		 */
		[[nodiscard]] std::vector<RaycastHit> RaycastAll(
			const Ray& ray,
			F32        maxDistance = std::numeric_limits<F32>::max(),
			LayerMask  layerMask = LayerMask(LayerMask::ALL)) const;

		/**
		 * @brief 지정한 구 영역과 겹치는 모든 콜라이더를 찾습니다.
		 * @param[in] center 구의 월드 중심 좌표
		 * @param[in] radius 구의 반지름
		 * @param[in] layerMask 검사에 포함할 레이어 마스크
		 * @return 겹치는 콜라이더 포인터 목록
		 */
		[[nodiscard]] std::vector<Collider*> OverlapSphere(
			const Vector3D<F32>& center,
			F32                  radius,
			LayerMask            layerMask = LayerMask(LayerMask::ALL)) const;

		/**
		 * @brief 지정한 방향성 상자 영역과 겹치는 모든 콜라이더를 찾습니다.
		 * @param[in] center 상자의 월드 중심 좌표
		 * @param[in] halfExtents 각 축의 반크기
		 * @param[in] rotation 상자의 월드 회전
		 * @param[in] layerMask 검사에 포함할 레이어 마스크
		 * @return 겹치는 콜라이더 포인터 목록
		 */
		[[nodiscard]] std::vector<Collider*> OverlapBox(
			const Vector3D<F32>&   center,
			const Vector3D<F32>&   halfExtents,
			const Quaternion<F32>& rotation = Quaternion<F32>::GetIdentity(),
			LayerMask              layerMask = LayerMask(LayerMask::ALL)) const;

		/**
		 * @brief 지정한 구 영역과 겹치는 콜라이더가 하나 이상 있는지 확인합니다.
		 * @param[in] center 구의 월드 중심 좌표
		 * @param[in] radius 구의 반지름
		 * @param[in] layerMask 검사에 포함할 레이어 마스크
		 * @return 겹치는 콜라이더 존재 여부
		 */
		[[nodiscard]] bool CheckSphere(
			const Vector3D<F32>& center,
			F32                  radius,
			LayerMask            layerMask = LayerMask(LayerMask::ALL)) const noexcept;

		/**
		 * @brief 지정한 방향성 상자 영역과 겹치는 콜라이더가 하나 이상 있는지 확인합니다.
		 * @param[in] center 상자의 월드 중심 좌표
		 * @param[in] halfExtents 각 축의 반크기
		 * @param[in] rotation 상자의 월드 회전
		 * @param[in] layerMask 검사에 포함할 레이어 마스크
		 * @return 겹치는 콜라이더 존재 여부
		 */
		[[nodiscard]] bool CheckBox(
			const Vector3D<F32>&   center,
			const Vector3D<F32>&   halfExtents,
			const Quaternion<F32>& rotation = Quaternion<F32>::GetIdentity(),
			LayerMask              layerMask = LayerMask(LayerMask::ALL)) const noexcept;

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 실행 상태
		 */
		SystemStatus OnStartup(SystemContext& context) override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnShutdown(SystemContext& context) override;

		/**
		 * @brief 앱의 프레임 갱신이 시작될 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 실행 상태
		 */
		SystemStatus OnEarlyUpdate(SystemContext& context) override;

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 실행 상태
		 */
		SystemStatus OnFixedUpdate(SystemContext& context) override;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 실행 상태
		 */
		SystemStatus OnUpdate(SystemContext& context) override;

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 실행 상태
		 */
		SystemStatus OnLateUpdate(SystemContext& context) override;

	private:
		/**
		 * @struct ColliderPair
		 * @brief 순서를 정규화한 두 콜라이더의 접촉 쌍 키를 정의합니다.
		 */
		struct ColliderPair final
		{
			[[nodiscard]] bool operator==(const ColliderPair& other) const noexcept = default;
			[[nodiscard]] bool operator!=(const ColliderPair& other) const noexcept;

			[[nodiscard]] std::strong_ordering operator<=>(const ColliderPair& other) const noexcept;

			/**
			 * @brief 주소가 작은 쪽 콜라이더.
			 */
			Collider* first = nullptr;

			/**
			 * @brief 주소가 큰 쪽 콜라이더.
			 */
			Collider* second = nullptr;
		};

		/**
		 * @enum EContactPhase
		 * @brief 접촉 쌍의 진입·유지·이탈 단계를 정의합니다.
		 */
		enum class EContactPhase
		{
			/**
			 * @brief 접촉이 처음 시작된 단계를 의미합니다.
			 */
			ENTER,

			/**
			 * @brief 이전 스텝에 이어 접촉이 유지되는 단계를 의미합니다.
			 */
			STAY,

			/**
			 * @brief 이전 스텝의 접촉이 끝난 단계를 의미합니다.
			 */
			EXIT
		};

		/**
		 * @brief 두 콜라이더 포인터의 주소를 기준으로 정규화된 쌍을 만듭니다.
		 * @param[in] a 첫 번째 콜라이더
		 * @param[in] b 두 번째 콜라이더
		 * @return 정규화된 콜라이더 쌍
		 */
		[[nodiscard]] static ColliderPair MakePair(Collider* a, Collider* b) noexcept;

		/**
		 * @brief 접촉 쌍의 양쪽 엔티티 컴포넌트에 트리거 또는 충돌 콜백을 전달합니다.
		 * @param[in] pair 대상 콜라이더 쌍
		 * @param[in] isTrigger 트리거 이벤트로 전달하려면 참
		 * @param[in] phase 진입·유지·이탈 단계
		 */
		void DispatchContactEvent(const ColliderPair& pair, bool isTrigger, EContactPhase phase);

		/**
		 * @brief 한쪽 엔티티의 활성 컴포넌트들에 트리거 또는 충돌 콜백을 전달합니다.
		 * @param[in] selfCollider 이벤트가 발생한 자신의 콜라이더
		 * @param[in] otherCollider 접촉한 상대 콜라이더
		 * @param[in] isTrigger 트리거 이벤트로 전달하려면 참
		 * @param[in] phase 진입·유지·이탈 단계
		 */
		void NotifyEntity(Collider* selfCollider, Collider* otherCollider, bool isTrigger, EContactPhase phase);

		/**
		 * @brief 콜백 실행 도중 제거된 콜라이더인지 확인합니다.
		 * @param[in] collider 확인할 콜라이더
		 * @return 아직 등록되어 있으면 참
		 */
		[[nodiscard]] bool IsRegistered(const Collider* collider) const noexcept;

		/**
		 * @brief 비활성 상태를 포함한 등록 콜라이더 목록.
		 */
		std::vector<Collider*> colliders;

		/**
		 * @brief 콜백 실행 중 등록 여부를 확인할 콜라이더 색인.
		 */
		std::unordered_set<const Collider*> registeredColliders;

		/**
		 * @brief 직전 고정 스텝에서 접촉 중이던 콜라이더 쌍과 트리거 여부.
		 */
		std::map<ColliderPair, bool> activePairs;

		/**
		 * @brief 32×32 물리 레이어 충돌 허용 비트 행렬.
		 */
		std::array<U32, LayerMask::MAX_LAYER_COUNT> collisionMatrix{};
	};

	inline std::span<Collider* const> PhysicsSubsystem::GetColliders() const noexcept
	{
		return colliders;
	}

	inline bool PhysicsSubsystem::ColliderPair::operator!=(const ColliderPair& other) const noexcept
	{
		return !(*this == other);
	}

	inline std::strong_ordering PhysicsSubsystem::ColliderPair::operator<=>(const ColliderPair& other) const noexcept
	{
		const std::less<const Collider*> less{};
		if (first != other.first)
		{
			return less(first, other.first) ? std::strong_ordering::less : std::strong_ordering::greater;
		}

		if (second != other.second)
		{
			return less(second, other.second) ? std::strong_ordering::less : std::strong_ordering::greater;
		}

		return std::strong_ordering::equal;
	}
}
