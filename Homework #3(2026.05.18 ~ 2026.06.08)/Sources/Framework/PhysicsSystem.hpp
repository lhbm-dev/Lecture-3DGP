/**
 * @file
 * @brief 공간 분할 격자 기반 충돌 검사 및 광선 캐스팅을 제공하는 `PhysicsSystem` 클래스를 선언합니다.
 */

#pragma once

#include <memory>
#include <set>
#include <string_view>
#include <vector>

#include <DirectXCollision.h>

#include "Singleton.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	class Collider;
	class GameObject;

	/**
	 * @class PhysicsSystem
	 * @brief 충돌체를 관리하고 겹침과 광선 교차를 검사합니다.
	 */
	class PhysicsSystem final : public Singleton<PhysicsSystem>
	{
	public:
		PhysicsSystem() noexcept = default;
		~PhysicsSystem() noexcept override = default;

		/**
		 * @brief 등록된 모든 충돌체 목록과 공간 분할 격자를 초기 상태로 비웁니다.
		 */
		void Reset();

		/**
		 * @brief 대기 중인 충돌체 변경을 반영하고 충돌 쌍 및 이벤트를 갱신합니다.
		 */
		void Update();

		/**
		 * @brief 지정한 충돌체를 물리 검사에 참여하도록 등록합니다.
		 * @param[in,out] newCollider 물리 검사에 등록할 충돌체 포인터
		 */
		void RegisterCollider(Collider* newCollider);

		/**
		 * @brief 지정한 충돌체를 물리 검사에서 제외합니다.
		 * @param[in,out] newCollider 등록을 해제할 충돌체 포인터
		 */
		void UnregisterCollider(Collider* newCollider);

		/**
		 * @brief 지정한 충돌체를 추가 대기 목록에 등록합니다.
		 * @param[in,out] newCollider 충돌 검사 목록에 추가할 충돌체 포인터
		 */
		void AddCollider(Collider* newCollider);

		/**
		 * @brief 지정한 충돌체를 제거 대기 목록에 등록합니다.
		 * @param[in,out] newCollider 충돌 검사 목록에서 제거할 충돌체 포인터
		 */
		void RemoveCollider(Collider* newCollider);

		/**
		 * @brief 지정한 충돌체가 정적 충돌체와 겹치는지 확인합니다.
		 * @param[in] newCollider 정적 충돌 여부를 확인할 충돌체 포인터
		 * @return 지정한 충돌체와 정적 충돌체의 충돌 여부
		 */
		[[nodiscard]] bool CheckCollision(Collider* newCollider) const;

		/**
		 * @brief 지정한 충돌체가 주변 정적 충돌체와 겹치는지 확인합니다.
		 * @param[in] newCollider 정적 충돌 여부를 확인할 충돌체 포인터
		 * @return 지정한 충돌체와 정적 충돌체의 충돌 여부
		 */
		[[nodiscard]] bool IsCollidingWithStatic(Collider* newCollider) const;

		/**
		 * @brief 지정한 충돌체 주변에서 검사 후보인 정적 충돌체를 조회합니다.
		 * @param[in] newCollider 주변 정적 충돌체를 찾을 기준 충돌체 포인터
		 * @return 지정한 충돌체 주변의 정적 충돌체 후보 목록
		 */
		[[nodiscard]] std::vector<Collider*> GetNearbyStaticColliders(Collider* newCollider) const;

		/**
		 * @struct RaycastHit
		 * @brief 광선에 맞은 객체와 교차 정보를 정의합니다.
		 */
		struct RaycastHit
		{
			/**
			 * @brief 광선과 교차한 충돌체 포인터.
			 */
			Collider* collider{ nullptr };

			/**
			 * @brief 교차한 충돌체를 소유한 게임 오브젝트 포인터.
			 */
			GameObject* gameObject{ nullptr };

			/**
			 * @brief 월드 공간에서의 광선 교차 지점 좌표.
			 */
			Vector3D point{ Vector3D::GetZero() };

			/**
			 * @brief 교차 지점에서의 표면 법선 벡터.
			 */
			Vector3D normal{ Vector3D::GetUp() };

			/**
			 * @brief 광선 원점에서 교차 지점까지의 거리.
			 */
			float distance{ 0.0f };
		};

		/**
		 * @brief 시작점에서 지정한 방향으로 광선을 검사하고 상세 교차 정보를 구합니다.
		 * @param[in] rayOrigin 광선의 시작 위치
		 * @param[in] rayDir 광선의 정규화 방향 벡터
		 * @param[out] newHitInfo 가장 가까운 교차 지점 정보를 저장할 구조체
		 * @param[in] maxDistance 검사할 최대 거리
		 * @return 지정한 광선과 검사 범위 내 대상의 충돌 여부
		 */
		[[nodiscard]] bool Raycast(
			const Vector3D& rayOrigin,
			const Vector3D& rayDir,
			RaycastHit&     newHitInfo,
			float           maxDistance = 1000.0f) const;

		/**
		 * @brief 시작점에서 지정한 방향으로 광선 교차 여부만 빠르게 검사합니다.
		 * @param[in] rayOrigin 광선의 시작 위치
		 * @param[in] rayDir 광선의 정규화 방향 벡터
		 * @param[in] maxDistance 검사할 최대 거리
		 * @return 지정한 광선과 검사 범위 내 대상의 충돌 여부
		 */
		[[nodiscard]] bool Raycast(const Vector3D& rayOrigin, const Vector3D& rayDir, float maxDistance = 1000.0f)
			const;

		/**
		 * @brief 시작점에서 지정한 방향으로 광선을 검사해 가장 먼저 맞은 게임 오브젝트를 반환합니다.
		 * @param[in] rayOrigin 광선의 시작 위치
		 * @param[in] rayDir 광선의 정규화 방향 벡터
		 * @param[out] newDistance 교차 지점까지의 거리를 저장할 선택적 출력 포인터
		 * @return 가장 가까운 위치에서 교차한 게임 오브젝트 포인터
		 * @retval nullptr 교차한 충돌체가 없는 경우
		 */
		[[nodiscard]] GameObject* Raycast(
			const Vector3D& rayOrigin,
			const Vector3D& rayDir,
			float*          newDistance = nullptr) const;

		/**
		 * @brief 지정한 경계 상자에 겹치는 충돌체를 조회합니다.
		 * @param[in] center 검사할 상자의 중심 좌표
		 * @param[in] halfExtents 검사할 상자의 축별 반폭 길이
		 * @return 지정한 검사 영역과 겹치는 충돌체 목록
		 */
		[[nodiscard]] std::vector<Collider*> OverlapBox(const Vector3D& center, const Vector3D& halfExtents) const;

		/**
		 * @brief 정적 충돌체들을 공간 분할 격자 셀에 배치합니다.
		 */
		void RegisterStaticObjectsToGrid();

		/**
		 * @brief 등록된 모든 충돌체와 충돌 기록, 공간 분할 격자를 비웁니다.
		 */
		void Clear();

		/**
		 * @brief 대기 중인 충돌체 추가 및 제거 요청을 일괄 반영합니다.
		 */
		void ApplyPendingColliderChanges();

	private:
		/**
		 * @brief 등록된 동적·정적 충돌체 쌍의 겹침을 판정하고 진입·유지·이탈 콜백을 호출합니다.
		 */
		void ProcessPhysics();

		/**
		 * @brief 지정한 충돌체가 포함된 이전 프레임 충돌 기록을 삭제합니다.
		 * @param[in] newCollider 충돌 기록에서 제거할 충돌체 포인터
		 */
		void RemoveColliderFromCollisionHistory(Collider* newCollider);

	private:
		/**
		 * @struct ColliderPair
		 * @brief 충돌 상태를 비교할 충돌체 쌍을 정의합니다.
		 */
		struct ColliderPair
		{
			/**
			 * @brief 정규화된 쌍의 첫 번째 충돌체 포인터.
			 */
			Collider* c1;

			/**
			 * @brief 정규화된 쌍의 두 번째 충돌체 포인터.
			 */
			Collider* c2;

			bool operator<(const ColliderPair& other) const
			{
				if (c1 != other.c1)
				{
					return c1 < other.c1;
				}

				return c2 < other.c2;
			}
		};

		/**
		 * @struct Cell
		 * @brief 공간 분할에서 충돌 검사 후보를 모으는 셀을 정의합니다.
		 */
		struct Cell
		{
			/**
			 * @brief 정적 충돌 검사에 등록한 충돌체 목록.
			 */
			std::vector<Collider*> staticColliders;

			/**
			 * @brief 동적 충돌 검사에 등록한 충돌체 목록.
			 */
			std::vector<Collider*> dynamicColliders;
		};

		/**
		 * @brief 현재 물리 시뮬레이션에 등록된 활성 충돌체 목록.
		 */
		std::vector<Collider*> colliders;

		/**
		 * @brief 다음 반영 시점에 추가될 대기 충돌체 목록.
		 */
		std::vector<Collider*> pendingAddColliders;

		/**
		 * @brief 다음 반영 시점에 제거될 대기 충돌체 목록.
		 */
		std::vector<Collider*> pendingRemoveColliders;

		/**
		 * @brief 직전 물리 단계에서 겹침이 확인된 충돌체 쌍 집합.
		 */
		std::set<ColliderPair> previousCollisions;

		/**
		 * @brief 2차원 평면 기준 공간 분할 셀 격자.
		 */
		std::vector<std::vector<Cell>> grid;

		/**
		 * @brief 공간 분할 격자의 좌하단 기준 월드 원점.
		 */
		Vector3D gridOrigin{ -300.0f, 0.0f, -300.0f };

		/**
		 * @brief 격자 셀 하나의 한 변 크기.
		 */
		float cellSize{ 10.0f };

		/**
		 * @brief 격자의 가로 셀 개수.
		 */
		int gridWidth{ 60 };

		/**
		 * @brief 격자의 세로(깊이) 셀 개수.
		 */
		int gridHeight{ 60 };

		/**
		 * @brief 공간 분할 격자가 초기화되었는지 여부.
		 */
		bool isGridInitialized{ false };
	};
}
