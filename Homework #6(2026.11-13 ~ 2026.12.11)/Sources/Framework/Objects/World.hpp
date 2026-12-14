#pragma once

#include "../Core/Types.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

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
	 * @brief 엔티티, 활성 카메라와 광원을 보관하며 월드의 갱신 및 렌더링 순서를 관리합니다.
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
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void Enter(SystemContext& systemContext);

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
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void PreRender(SystemContext& systemContext);

		/**
		 * @brief 활성 카메라별로 해당 월드의 엔티티를 렌더링합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void Render(SystemContext& systemContext);

		/**
		 * @brief 렌더링을 마친 뒤 필요한 후처리를 수행합니다.
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void PostRender(SystemContext& systemContext);

		/**
		 * @brief 해당 월드의 퇴장 처리를 실행합니다.
		 */
		void Exit();

		/**
		 * @brief 엔티티를 생성해 해당 월드에 등록합니다.
		 * @return 생성한 엔티티를 가리키는 포인터
		 * @pre 월드에 진입한 뒤 호출해야 합니다.
		 */
		Entity* Instantiate();

		/**
		 * @brief 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] position 위치
		 * @param[in] rotation 회전
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation);

		/**
		 * @brief 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] position 위치
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const Vector3D<F32>& position);

		/**
		 * @brief 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] rotation 회전
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const Quaternion<F32>& rotation);

		/**
		 * @brief 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param parent 변환 계층에서 바로 위에 연결된 부모 변환
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(Transform* parent);

		/**
		 * @brief 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] position 위치
		 * @param[in] rotation 회전
		 * @param parent 변환 계층에서 바로 위에 연결된 부모 변환
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation, Transform* parent);

		/**
		 * @brief 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] model 모델
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const ModelAsset* model);

		/**
		 * @brief 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] model 모델
		 * @param[in] position 위치
		 * @param[in] rotation 회전
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const ModelAsset* model, const Vector3D<F32>& position, const Quaternion<F32>& rotation);

		/**
		 * @brief 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] model 모델
		 * @param[in] position 위치
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const ModelAsset* model, const Vector3D<F32>& position);

		/**
		 * @brief 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] model 모델
		 * @param[in] rotation 회전
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const ModelAsset* model, const Quaternion<F32>& rotation);

		/**
		 * @brief 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] model 모델
		 * @param parent 변환 계층에서 바로 위에 연결된 부모 변환
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(const ModelAsset* model, Transform* parent);

		/**
		 * @brief 엔티티를 생성해 해당 월드에 등록합니다.
		 * @param[in] model 모델
		 * @param[in] position 위치
		 * @param[in] rotation 회전
		 * @param parent 변환 계층에서 바로 위에 연결된 부모 변환
		 * @return 생성한 엔티티를 가리키는 포인터
		 */
		Entity* Instantiate(
			const ModelAsset*      model,
			const Vector3D<F32>&   position,
			const Quaternion<F32>& rotation,
			Transform*             parent);

		/**
		 * @brief 지정한 엔티티에 제거 요청을 표시합니다.
		 * @param entity 제거할 엔티티
		 */
		void Destroy(Entity* entity) noexcept;

		/**
		 * @brief 카메라를 추가합니다.
		 * @param camera 카메라
		 */
		void AddCamera(Camera* camera);

		/**
		 * @brief 카메라를 제거합니다.
		 * @param[in] camera 카메라
		 */
		void RemoveCamera(const Camera* camera);

		/**
		 * @brief 방향성 조명을 추가합니다.
		 * @param light 조명
		 */
		void AddDirectionalLight(DirectionalLight* light);

		/**
		 * @brief 방향성 조명을 제거합니다.
		 * @param[in] light 조명
		 */
		void RemoveDirectionalLight(const DirectionalLight* light);

		/**
		 * @brief 주 방향광을 반환합니다.
		 * @return 주 방향광 포인터
		 */
		[[nodiscard]] DirectionalLight* GetMainLight() noexcept;

		/**
		 * @brief 주 방향광을 반환합니다.
		 * @return 주 방향광 포인터
		 */
		[[nodiscard]] const DirectionalLight* GetMainLight() const noexcept;

		/**
		 * @brief 월드 전환 후에도 유지할 지속 엔티티를 분리해 반환합니다.
		 * @return 월드 전환 뒤에도 유지하기 위해 분리한 엔티티 목록
		 */
		[[nodiscard]] std::vector<std::unique_ptr<Entity>> ExtractPersistentEntities();

		/**
		 * @brief 지정한 엔티티 목록을 해당 월드에 편입합니다.
		 * @param adopted 기존 월드에서 넘겨받아 편입할 엔티티 목록
		 */
		void AdoptEntities(std::vector<std::unique_ptr<Entity>>&& adopted);

		/**
		 * @brief 해당 월드에 진입한 상태인지 확인합니다.
		 * @return 해당 월드의 진입 여부
		 */
		[[nodiscard]] bool IsEntered() const noexcept;

		/**
		 * @brief 현재 월드에서 제거되지 않은 객체 중 이름이 일치하는 첫 객체를 찾습니다.
		 * @param name 이름
		 * @return 장면 또는 월드가 소유하는 객체를 가리키는 비소유 포인터
		 * @retval 널 포인터 일치하는 객체가 없는 경우
		 */
		[[nodiscard]] Entity* FindEntityByName(std::string_view name) noexcept;

		/**
		 * @brief 현재 월드에서 제거되지 않은 객체 중 이름이 일치하는 첫 객체를 찾습니다.
		 * @param name 이름
		 * @return 장면 또는 월드가 소유하는 객체를 가리키는 비소유 포인터
		 * @retval 널 포인터 일치하는 객체가 없는 경우
		 */
		[[nodiscard]] const Entity* FindEntityByName(std::string_view name) const noexcept;

		/**
		 * @brief 엔티티 목록 이름으로 찾습니다.
		 * @param name 이름
		 * @return 지정한 이름과 일치하는 월드 내 엔티티 목록
		 */
		[[nodiscard]] std::vector<Entity*> FindEntitiesByName(std::string_view name);

		/**
		 * @brief 엔티티 목록 이름으로 찾습니다.
		 * @param name 이름
		 * @return 지정한 이름과 일치하는 월드 내 엔티티 목록
		 */
		[[nodiscard]] std::vector<const Entity*> FindEntitiesByName(std::string_view name) const;

		/**
		 * @brief 지정한 태그로 해당 월드에서 삭제되지 않은 엔티티를 찾습니다.
		 * @param tag 엔티티를 찾을 때 비교할 태그
		 * @return 태그가 일치하는 첫 번째 엔티티
		 * @retval 널 포인터 태그가 일치하는 유효한 엔티티가 없는 경우
		 */
		[[nodiscard]] Entity* FindEntityByTag(std::string_view tag) noexcept;

		/**
		 * @brief 지정한 태그로 해당 월드에서 삭제되지 않은 엔티티를 찾습니다.
		 * @param tag 엔티티를 찾을 때 비교할 태그
		 * @return 태그가 일치하는 첫 번째 엔티티
		 * @retval 널 포인터 태그가 일치하는 유효한 엔티티가 없는 경우
		 */
		[[nodiscard]] const Entity* FindEntityByTag(std::string_view tag) const noexcept;

		/**
		 * @brief 엔티티 목록 태그로 찾습니다.
		 * @param tag 태그
		 * @return 지정한 태그가 붙은 월드 내 엔티티 목록
		 */
		[[nodiscard]] std::vector<Entity*> FindEntitiesByTag(std::string_view tag);

		/**
		 * @brief 엔티티 목록 태그로 찾습니다.
		 * @param tag 태그
		 * @return 지정한 태그가 붙은 월드 내 엔티티 목록
		 */
		[[nodiscard]] std::vector<const Entity*> FindEntitiesByTag(std::string_view tag) const;

		/**
		 * @brief 엔티티 목록을 반환합니다.
		 * @return 엔티티 목록
		 */
		[[nodiscard]] auto GetEntities() noexcept;

		/**
		 * @brief 엔티티 목록을 반환합니다.
		 * @return 엔티티 목록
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
		 * @tparam TCallback 콜백에 사용할 타입
		 * @param callback 해당 단계에서 대상 엔티티에 실행할 콜백
		 */
		template <class TCallback>
		void RunPhase(TCallback callback);

		/**
		 * @brief 각 엔티티에 지정한 작업을 적용합니다.
		 * @tparam TCallback 콜백에 사용할 타입
		 * @param callback 콜백
		 */
		template <class TCallback>
		void ForEachEntity(TCallback callback);

		/**
		 * @brief 엔티티 목록을 갱신합니다.
		 * @param worldCallback 월드 콜백
		 * @param entityCallback 엔티티 콜백
		 */
		void UpdateEntities(WorldCallback worldCallback, EntityCallback entityCallback);

		/**
		 * @brief 엔티티 목록을 렌더링합니다.
		 * @param callback 콜백
		 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void RenderEntities(RenderCallback callback, SystemContext& systemContext);

		/**
		 * @brief 엔티티 목록을 제거합니다.
		 */
		void DestroyEntities();

		/**
		 * @brief 엔티티 목록을 초기화합니다.
		 */
		void ClearEntities();

		/**
		 * @brief 실행 컨텍스트.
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
		 * @brief 실행 중 단계 여부.
		 */
		bool isRunningPhase = false;

		/**
		 * @brief 이 객체가 소유하는 객체 목록.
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
