/**
 * @file
 * @brief 엔티티·카메라·방향광의 관리와 월드 생명주기 및 렌더링 실행 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

/**
 * @def TUK_FRAMEWORK_WORLD
 * @brief 파생 월드 클래스에서 기반 월드의 생성자를 상속하는 매크로를 정의합니다.
 */
#define TUK_FRAMEWORK_WORLD using World::World

namespace TUK
{
	class BoundingFrustum;
	class Camera;
	class DirectionalLight;
	class Entity;
	class ModelAsset;
	class Transform;
	class SystemContext;
	class WorldSubsystem;

	/**
	 * @class World
	 * @brief 엔티티·카메라·방향광의 관리와 월드 생명주기 및 렌더링 실행 기능을 제공합니다.
	 */
	class World
	{
		friend class Entity;
		friend class WorldSubsystem;

	public:
		World() noexcept = default;
		virtual ~World() noexcept = default;

		World(const World&) = delete;
		World& operator=(const World&) = delete;

		World(World&&) = delete;
		World& operator=(World&&) = delete;

		/**
		 * @brief 해당 월드의 진입 처리를 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void Enter(SystemContext& context);

		/**
		 * @brief 프레임 시작 시점의 사전 갱신을 처리합니다.
		 */
		void EarlyUpdate();

		/**
		 * @brief 고정 시간 간격으로 갱신합니다.
		 */
		void FixedUpdate();

		/**
		 * @brief 일반 갱신 단계의 월드 및 엔티티 갱신을 실행합니다.
		 */
		void Update();

		/**
		 * @brief 일반 갱신 뒤에 필요한 후속 처리를 수행합니다.
		 */
		void LateUpdate();

		/**
		 * @brief 렌더링에 앞서 필요한 상태를 준비합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void PreRender(SystemContext& context);

		/**
		 * @brief 활성 카메라별로 해당 월드의 엔티티를 렌더링합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void Render(SystemContext& context);

		/**
		 * @brief 렌더링을 마친 뒤 필요한 후처리를 수행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void PostRender(SystemContext& context);

		/**
		 * @brief 해당 월드의 퇴장 처리를 실행합니다.
		 */
		void Exit();

		/**
		 * @brief 기본 변환의 엔티티를 생성해 해당 월드에 등록합니다.
		 * @return 생성한 엔티티를 가리키는 포인터
		 * @pre 월드에 진입한 뒤 호출해야 합니다.
		 */
		Entity* Instantiate();

		/**
		 * @brief 지정한 위치와 회전으로 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] position 생성할 엔티티의 초기 위치
		 * @param[in] rotation 생성할 엔티티의 초기 회전
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation);

		/**
		 * @brief 지정한 위치로 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] position 생성할 엔티티의 초기 위치
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const Vector3D<F32>& position);

		/**
		 * @brief 지정한 회전으로 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] rotation 생성할 엔티티의 초기 회전
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const Quaternion<F32>& rotation);

		/**
		 * @brief 지정한 부모 아래에 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] parent 변환 계층에서 바로 위에 연결할 부모 변환
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(Transform* parent);

		/**
		 * @brief 지정한 위치·회전 및 부모로 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] position 생성할 엔티티의 초기 위치
		 * @param[in] rotation 생성할 엔티티의 초기 회전
		 * @param[in] parent 변환 계층에서 바로 위에 연결할 부모 변환
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation, Transform* parent);

		/**
		 * @brief 지정한 모델 에셋의 계층을 복제해 엔티티로 생성합니다.
		 * @param[in] model 인스턴스화할 모델 에셋
		 * @return 생성한 루트 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const ModelAsset* model);

		/**
		 * @brief 지정한 모델 에셋을 위치와 회전이 적용된 엔티티로 생성합니다.
		 * @param[in] model 인스턴스화할 모델 에셋
		 * @param[in] position 생성할 루트 엔티티의 초기 위치
		 * @param[in] rotation 생성할 루트 엔티티의 초기 회전
		 * @return 생성한 루트 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const ModelAsset* model, const Vector3D<F32>& position, const Quaternion<F32>& rotation);

		/**
		 * @brief 지정한 모델 에셋을 지정한 위치의 엔티티로 생성합니다.
		 * @param[in] model 인스턴스화할 모델 에셋
		 * @param[in] position 생성할 루트 엔티티의 초기 위치
		 * @return 생성한 루트 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const ModelAsset* model, const Vector3D<F32>& position);

		/**
		 * @brief 지정한 모델 에셋을 지정한 회전의 엔티티로 생성합니다.
		 * @param[in] model 인스턴스화할 모델 에셋
		 * @param[in] rotation 생성할 루트 엔티티의 초기 회전
		 * @return 생성한 루트 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const ModelAsset* model, const Quaternion<F32>& rotation);

		/**
		 * @brief 지정한 모델 에셋을 지정한 부모 아래의 엔티티로 생성합니다.
		 * @param[in] model 인스턴스화할 모델 에셋
		 * @param[in] parent 변환 계층에서 바로 위에 연결할 부모 변환
		 * @return 생성한 루트 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const ModelAsset* model, Transform* parent);

		/**
		 * @brief 지정한 모델 에셋을 위치·회전 및 부모가 적용된 엔티티로 생성합니다.
		 * @param[in] model 인스턴스화할 모델 에셋
		 * @param[in] position 생성할 루트 엔티티의 초기 위치
		 * @param[in] rotation 생성할 루트 엔티티의 초기 회전
		 * @param[in] parent 변환 계층에서 바로 위에 연결할 부모 변환
		 * @return 생성한 루트 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(
			const ModelAsset*      model,
			const Vector3D<F32>&   position,
			const Quaternion<F32>& rotation,
			Transform*             parent);

		/**
		 * @brief 지정한 엔티티에 제거 요청을 표시합니다.
		 * @param[in] entity 제거할 엔티티
		 */
		void Destroy(Entity* entity) noexcept;

		/**
		 * @brief 해당 월드의 렌더링에 참여할 카메라를 등록합니다.
		 * @param[in] camera 활성 목록에 등록할 카메라
		 */
		void AddCamera(Camera* camera);

		/**
		 * @brief 해당 월드의 활성 카메라 목록에서 지정한 카메라를 해제합니다.
		 * @param[in] camera 활성 목록에서 제거할 카메라
		 */
		void RemoveCamera(const Camera* camera);

		/**
		 * @brief 해당 월드의 조명에 참여할 방향광을 등록합니다.
		 * @param[in] light 활성 목록에 등록할 방향광
		 */
		void AddDirectionalLight(DirectionalLight* light);

		/**
		 * @brief 해당 월드의 활성 방향광 목록에서 지정한 방향광을 해제합니다.
		 * @param[in] light 활성 목록에서 제거할 방향광
		 */
		void RemoveDirectionalLight(const DirectionalLight* light);

		/**
		 * @brief 해당 월드의 주 방향광을 반환합니다.
		 * @return 주 방향광 포인터, 등록된 방향광이 없으면 널 값
		 */
		[[nodiscard]] DirectionalLight* GetMainLight() noexcept;

		/**
		 * @brief 해당 월드의 주 방향광을 반환합니다.
		 * @return 주 방향광 포인터, 등록된 방향광이 없으면 널 값
		 */
		[[nodiscard]] const DirectionalLight* GetMainLight() const noexcept;

		/**
		 * @brief 월드 전환 후에도 유지할 지속 엔티티를 분리해 반환합니다.
		 * @return 월드 전환 뒤에도 유지하기 위해 분리한 엔티티 목록
		 */
		[[nodiscard]] std::vector<std::unique_ptr<Entity>> ExtractPersistentEntities();

		/**
		 * @brief 지정한 엔티티 목록을 해당 월드에 편입합니다.
		 * @param[in] adopted 기존 월드에서 넘겨받아 편입할 엔티티 목록
		 */
		void AdoptEntities(std::vector<std::unique_ptr<Entity>>&& adopted);

		/**
		 * @brief 해당 월드에 진입한 상태인지 확인합니다.
		 * @return 해당 월드의 진입 여부
		 */
		[[nodiscard]] bool IsEntered() const noexcept;

		/**
		 * @brief 해당 월드에서 제거되지 않은 엔티티 중 이름이 일치하는 첫 엔티티를 찾습니다.
		 * @param[in] name 찾을 엔티티의 이름
		 * @return 해당 월드가 소유하는 엔티티의 비소유 포인터
		 * @retval nullptr 일치하는 엔티티가 없는 경우
		 */
		[[nodiscard]] Entity* FindEntityByName(std::string_view name) noexcept;

		/**
		 * @brief 해당 월드에서 제거되지 않은 엔티티 중 이름이 일치하는 첫 엔티티를 찾습니다.
		 * @param[in] name 찾을 엔티티의 이름
		 * @return 해당 월드가 소유하는 엔티티의 읽기 전용 포인터
		 * @retval nullptr 일치하는 엔티티가 없는 경우
		 */
		[[nodiscard]] const Entity* FindEntityByName(std::string_view name) const noexcept;

		/**
		 * @brief 지정한 이름과 일치하는 모든 엔티티를 해당 월드에서 찾습니다.
		 * @param[in] name 찾을 엔티티의 이름
		 * @return 지정한 이름과 일치하는 월드 내 엔티티 목록
		 */
		[[nodiscard]] std::vector<Entity*> FindEntitiesByName(std::string_view name);

		/**
		 * @brief 지정한 이름과 일치하는 모든 엔티티를 해당 월드에서 찾습니다.
		 * @param[in] name 찾을 엔티티의 이름
		 * @return 지정한 이름과 일치하는 월드 내 엔티티 목록
		 */
		[[nodiscard]] std::vector<const Entity*> FindEntitiesByName(std::string_view name) const;

		/**
		 * @brief 지정한 태그로 해당 월드에서 삭제되지 않은 첫 엔티티를 찾습니다.
		 * @param[in] tag 엔티티를 찾을 때 비교할 태그
		 * @return 태그가 일치하는 첫 번째 엔티티
		 * @retval nullptr 태그가 일치하는 유효한 엔티티가 없는 경우
		 */
		[[nodiscard]] Entity* FindEntityByTag(std::string_view tag) noexcept;

		/**
		 * @brief 지정한 태그로 해당 월드에서 삭제되지 않은 첫 엔티티를 찾습니다.
		 * @param[in] tag 엔티티를 찾을 때 비교할 태그
		 * @return 태그가 일치하는 첫 번째 엔티티
		 * @retval nullptr 태그가 일치하는 유효한 엔티티가 없는 경우
		 */
		[[nodiscard]] const Entity* FindEntityByTag(std::string_view tag) const noexcept;

		/**
		 * @brief 지정한 태그가 붙은 모든 엔티티를 해당 월드에서 찾습니다.
		 * @param[in] tag 엔티티를 찾을 때 비교할 태그
		 * @return 지정한 태그가 붙은 월드 내 엔티티 목록
		 */
		[[nodiscard]] std::vector<Entity*> FindEntitiesByTag(std::string_view tag);

		/**
		 * @brief 지정한 태그가 붙은 모든 엔티티를 해당 월드에서 찾습니다.
		 * @param[in] tag 엔티티를 찾을 때 비교할 태그
		 * @return 지정한 태그가 붙은 월드 내 엔티티 목록
		 */
		[[nodiscard]] std::vector<const Entity*> FindEntitiesByTag(std::string_view tag) const;

		/**
		 * @brief 해당 월드가 소유하는 엔티티들을 순회할 수 있는 범위를 반환합니다.
		 * @return 등록된 엔티티 포인터의 순회 범위
		 */
		[[nodiscard]] auto GetEntities() noexcept;

		/**
		 * @brief 해당 월드가 소유하는 엔티티들을 순회할 수 있는 읽기 전용 범위를 반환합니다.
		 * @return 등록된 읽기 전용 엔티티 포인터의 순회 범위
		 */
		[[nodiscard]] auto GetEntities() const noexcept;

		/**
		 * @brief 해당 월드를 그릴 때 사용할 카메라 목록을 반환합니다.
		 * @return 해당 월드의 렌더링에 등록된 카메라 목록
		 */
		[[nodiscard]] std::span<Camera* const> GetCameras() noexcept;

		/**
		 * @brief 해당 월드를 그릴 때 사용할 카메라 목록을 반환합니다.
		 * @return 해당 월드의 렌더링에 등록된 카메라 목록
		 */
		[[nodiscard]] std::span<const Camera* const> GetCameras() const noexcept;

		/**
		 * @brief 엔티티를 그리는 데 사용 중인 카메라의 프러스텀을 조회합니다.
		 * @return 현재 렌더 콜백 동안 유효한 프러스텀, 해당 단계 밖에서는 널 값
		 */
		[[nodiscard]] const BoundingFrustum* GetRenderFrustum() const noexcept;

		/**
		 * @brief 해당 월드에 등록된 방향광 목록을 반환합니다.
		 * @return 해당 월드의 렌더링에 등록된 방향광 목록
		 */
		[[nodiscard]] std::span<DirectionalLight* const> GetDirectionalLights() noexcept;

		/**
		 * @brief 해당 월드에 등록된 방향광 목록을 반환합니다.
		 * @return 해당 월드의 렌더링에 등록된 방향광 목록
		 */
		[[nodiscard]] std::span<const DirectionalLight* const> GetDirectionalLights() const noexcept;

	protected:
		/**
		 * @brief 해당 월드가 등록된 서브시스템을 반환합니다.
		 * @return 등록된 서브시스템, 등록 전이면 널 값
		 */
		[[nodiscard]] WorldSubsystem* GetWorldSubsystem() noexcept;

		/**
		 * @brief 시스템 실행 컨텍스트를 반환합니다.
		 * @return 시스템 실행 컨텍스트 참조
		 */
		[[nodiscard]] SystemContext& GetSystemContext() const noexcept;

		/**
		 * @brief 해당 월드에 들어갈 때 호출됩니다.
		 */
		virtual void OnEnter(SystemContext&);

		/**
		 * @brief 해당 월드를 벗어날 때 호출됩니다.
		 */
		virtual void OnExit(SystemContext&);

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 */
		virtual void OnFixedUpdate(SystemContext&);

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		virtual void OnUpdate(SystemContext&);

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 */
		virtual void OnLateUpdate(SystemContext&);

	private:
		/**
		 * @brief 월드 생명주기 멤버 함수 포인터 타입을 정의합니다.
		 */
		using WorldCallback = void (World::*)(SystemContext&);

		/**
		 * @brief 엔티티 생명주기 멤버 함수 포인터 타입을 정의합니다.
		 */
		using EntityCallback = void (Entity::*)();

		/**
		 * @brief 렌더링 단계 호출용 콜백 타입을 정의합니다.
		 */
		using RenderCallback = void (Entity::*)(SystemContext&);

		/**
		 * @brief 해당 월드에서 정해진 생명주기 단계의 콜백을 실행합니다.
		 * @tparam TCallback 실행할 콜백 함수 객체 타입
		 * @param[in] callback 해당 단계에서 실행할 콜백
		 */
		template <class TCallback>
		void RunPhase(TCallback callback);

		/**
		 * @brief 해당 월드의 각 엔티티에 지정한 작업을 적용합니다.
		 * @tparam TCallback 엔티티별로 호출할 콜백 타입
		 * @param[in] callback 각 엔티티에 실행할 콜백
		 */
		template <class TCallback>
		void ForEachEntity(TCallback callback);

		/**
		 * @brief 월드와 모든 활성 엔티티의 갱신 콜백을 순서대로 실행합니다.
		 * @param[in] worldCallback 해당 월드에 호출할 갱신 멤버 함수
		 * @param[in] entityCallback 각 활성 엔티티에 호출할 갱신 멤버 함수
		 */
		void UpdateEntities(WorldCallback worldCallback, EntityCallback entityCallback);

		/**
		 * @brief 모든 활성 엔티티에 지정한 렌더링 단계 콜백을 실행합니다.
		 * @param[in] callback 각 활성 엔티티에 호출할 렌더링 멤버 함수
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void RenderEntities(RenderCallback callback, SystemContext& context);

		/**
		 * @brief 제거가 요청된 엔티티를 해당 월드에서 정리합니다.
		 */
		void DestroyEntities();

		/**
		 * @brief 해당 월드의 모든 엔티티를 종료하고 비웁니다.
		 */
		void ClearEntities();

		/**
		 * @brief 해당 월드가 참조하는 시스템 실행 컨텍스트.
		 */
		SystemContext* context = nullptr;

		/**
		 * @brief 해당 월드를 소유하는 서브시스템.
		 */
		WorldSubsystem* worldSubsystem = nullptr;

		/**
		 * @brief 해당 월드의 진입 완료 여부.
		 */
		bool isEntered = false;

		/**
		 * @brief 현재 월드 생명주기 단계를 순회 실행 중인지 여부.
		 */
		bool isRunningPhase = false;

		/**
		 * @brief 해당 월드가 소유하는 엔티티 목록.
		 */
		std::vector<std::unique_ptr<Entity>> objects{};

		/**
		 * @brief 활성 카메라 목록.
		 */
		std::vector<Camera*> activeCameras{};

		/**
		 * @brief 현재 엔티티 렌더 단계에서 사용하는 카메라 프러스텀.
		 */
		const BoundingFrustum* renderFrustum = nullptr;

		/**
		 * @brief 활성 방향성 광원 목록.
		 */
		std::vector<DirectionalLight*> activeDirectionalLights{};
	};

	inline WorldSubsystem* World::GetWorldSubsystem() noexcept
	{
		return worldSubsystem;
	}

	inline bool World::IsEntered() const noexcept
	{
		return isEntered;
	}

	inline auto World::GetEntities() noexcept
	{
		return objects | std::views::transform(
							 [](const std::unique_ptr<Entity>& entityPtr) -> Entity*
							 {
								 return entityPtr.get();
							 });
	}

	inline auto World::GetEntities() const noexcept
	{
		return objects | std::views::transform(
							 [](const std::unique_ptr<Entity>& entityPtr) -> const Entity*
							 {
								 return entityPtr.get();
							 });
	}

	inline std::span<Camera* const> World::GetCameras() noexcept
	{
		return activeCameras;
	}

	inline std::span<const Camera* const> World::GetCameras() const noexcept
	{
		return activeCameras;
	}

	inline std::span<DirectionalLight* const> World::GetDirectionalLights() noexcept
	{
		return activeDirectionalLights;
	}

	inline std::span<const DirectionalLight* const> World::GetDirectionalLights() const noexcept
	{
		return activeDirectionalLights;
	}

	inline void World::OnEnter(SystemContext&)
	{
	}

	inline void World::OnExit(SystemContext&)
	{
	}

	inline void World::OnFixedUpdate(SystemContext&)
	{
	}

	inline void World::OnUpdate(SystemContext&)
	{
	}

	inline void World::OnLateUpdate(SystemContext&)
	{
	}
}
