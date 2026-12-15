/**
 * @file
 * @brief 공간 분할 격자 기반 충돌 감지와 광선 교차 판정을 제공하는 물리 시스템을 선언합니다.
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
		friend class Singleton<PhysicsSystem>;

	public:
		PhysicsSystem();
		~PhysicsSystem() override = default;

		/**
		 * @brief 고정 시간 간격으로 충돌 검사를 수행하고 충돌 이벤트를 전달합니다.
		 * @param fixedDeltaTime 고정 갱신 단계의 시간 간격
		 */
		void Update(float fixedDeltaTime);

		/**
		 * @brief 지정한 충돌체를 물리 검사에 참여하도록 등록합니다.
		 * @param[in] newCollider 물리 검사에 등록할 충돌체
		 */
		void RegisterCollider(Collider* newCollider);

		/**
		 * @brief 지정한 충돌체를 물리 검사에서 제외합니다.
		 * @param[in] newCollider 등록을 해제할 충돌체
		 */
		void UnregisterCollider(Collider* newCollider);

		/**
		 * @brief 지정한 충돌체를 해당 물리 시스템에 추가합니다.
		 * @param[in] newCollider 충돌 검사 목록에 추가할 충돌체
		 */
		void AddCollider(Collider* newCollider);

		/**
		 * @brief 지정한 충돌체를 해당 물리 시스템에서 제거합니다.
		 * @param[in] newCollider 충돌 검사 목록에서 제거할 충돌체
		 */
		void RemoveCollider(Collider* newCollider);

		/**
		 * @brief 지정한 충돌체가 정적 충돌체와 겹치는지 확인합니다.
		 * @param[in] newCollider 정적 충돌 여부를 확인할 충돌체
		 * @return 지정한 충돌체와 정적 충돌체의 충돌 여부
		 */
		[[nodiscard]] bool CheckCollision(Collider* newCollider) const;

		/**
		 * @brief 지정한 충돌체가 정적 충돌체와 겹치는지 확인합니다.
		 * @param[in] newCollider 정적 충돌 여부를 확인할 충돌체
		 * @return 지정한 충돌체와 정적 충돌체의 충돌 여부
		 */
		[[nodiscard]] bool IsCollidingWithStatic(Collider* newCollider) const;

		/**
		 * @brief 지정한 충돌체 주변에서 검사 후보인 정적 충돌체를 조회합니다.
		 * @param[in] newCollider 주변 정적 충돌체를 찾을 기준 충돌체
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
			 * @brief 광선과 교차한 충돌체.
			 */
			Collider* collider{ nullptr };

			/**
			 * @brief 게임 객체.
			 */
			GameObject* gameObject{ nullptr };

			/**
			 * @brief 월드 공간의 교차 위치.
			 */
			Vector3D point{ Vector3D::GetZero() };

			/**
			 * @brief 표면의 법선 벡터.
			 */
			Vector3D normal{ Vector3D::GetUp() };

			/**
			 * @brief 교차 지점까지 거리.
			 */
			float distance{ 0.0f };
		};

		/**
		 * @brief 시작점에서 지정한 방향으로 광선을 검사하고 교차 정보를 구합니다.
		 * @param[in] rayOrigin 광선의 시작 위치
		 * @param[in] rayDir 광선의 방향
		 * @param[out] newHitInfo 교차 정보를 저장할 구조체
		 * @param maxDistance 검사할 최대 거리
		 * @return 지정한 광선과 검사 범위 내 대상의 충돌 여부
		 */
		[[nodiscard]] bool Raycast(
			const Vector3D& rayOrigin,
			const Vector3D& rayDir,
			RaycastHit&     newHitInfo,
			float           maxDistance = 1000.0f) const;

		/**
		 * @brief 시작점에서 지정한 방향으로 광선을 검사하고 교차 여부를 반환합니다.
		 * @param[in] rayOrigin 광선의 시작 위치
		 * @param[in] rayDir 광선의 방향
		 * @param maxDistance 검사할 최대 거리
		 * @return 지정한 광선과 검사 범위 내 대상의 충돌 여부
		 */
		[[nodiscard]] bool Raycast(const Vector3D& rayOrigin, const Vector3D& rayDir, float maxDistance = 1000.0f)
			const;

		/**
		 * @brief 시작점에서 지정한 방향으로 광선을 검사하고 가장 가까운 게임 객체를 반환합니다.
		 * @param[in] rayOrigin 광선의 시작 위치
		 * @param[in] rayDir 광선의 방향
		 * @param[out] newDistance 가장 가까운 교차 지점까지의 거리를 저장할 포인터
		 * @return 광선과 교차한 게임 객체 포인터
		 * @retval nullptr 교차한 대상이 없는 경우
		 */
		[[nodiscard]] GameObject* Raycast(
			const Vector3D& rayOrigin,
			const Vector3D& rayDir,
			float*          newDistance = nullptr) const;

		/**
		 * @brief 지정한 경계 상자에 겹치는 충돌체를 조회합니다.
		 * @param[in] center 검사할 상자의 중심 좌표
		 * @param[in] halfExtents 검사할 상자의 축별 반길이
		 * @return 지정한 검사 영역과 겹치는 충돌체 목록
		 */
		[[nodiscard]] std::vector<Collider*> OverlapBox(const Vector3D& center, const Vector3D& halfExtents) const;

		/**
		 * @brief 정적 객체를 격자에 등록합니다.
		 */
		void RegisterStaticObjectsToGrid();

		/**
		 * @brief 등록된 모든 충돌체와 충돌 기록, 공간 분할 격자를 초기화합니다.
		 */
		void Clear();

	private:
		/**
		 * @brief 등록된 충돌체 간의 겹침을 검사하고 충돌 시작·유지·종료 이벤트를 전달합니다.
		 * @param fixedDeltaTime 고정 갱신 단계의 시간 간격
		 */
		void ProcessPhysics(float fixedDeltaTime);

		/**
		 * @brief 격자를 생성합니다.
		 */
		void CreateGrid();

		/**
		 * @brief 대기 중인 충돌체 변경 사항을 적용합니다.
		 */
		void ApplyPendingColliderChanges();

		/**
		 * @brief 지정한 충돌체가 포함된 충돌 기록을 지웁니다.
		 * @param[in] newCollider 충돌 기록에서 제거할 충돌체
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
			 * @brief 충돌 쌍의 첫 번째 충돌체.
			 */
			Collider* c1;

			/**
			 * @brief 충돌 쌍의 두 번째 충돌체.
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
		 * @brief 물리 시스템에 등록된 전체 충돌체 목록.
		 */
		std::vector<Collider*> colliders;

		/**
		 * @brief 물리 처리 중 추가가 예약된 충돌체 목록.
		 */
		std::vector<Collider*> pendingAddColliders;

		/**
		 * @brief 물리 처리 중 제거가 예약된 충돌체 목록.
		 */
		std::vector<Collider*> pendingRemoveColliders;

		/**
		 * @brief 이전 고정 갱신 단계에서 충돌 중이던 충돌체 쌍 집합.
		 */
		std::set<ColliderPair> previousCollisions;

		/**
		 * @brief 격자 목록.
		 */
		std::vector<std::vector<Cell>> grid;

		/**
		 * @brief 격자 원점.
		 */
		Vector3D gridOrigin{ -100.0f, 0.0f, -100.0f };

		/**
		 * @brief 셀 크기.
		 */
		float cellSize{ 10.0f };

		/**
		 * @brief 격자 너비.
		 */
		int gridWidth{ 20 };

		/**
		 * @brief 격자 높이.
		 */
		int gridHeight{ 20 };

		/**
		 * @brief 공간 분할 격자가 초기화되었는지 여부.
		 */
		bool isGridInitialized{ false };

		/**
		 * @brief 현재 물리 충돌 판정 루프가 실행 중인지 여부.
		 */
		bool isProcessingPhysics{ false };
	};
}
