#pragma once

#include "../Core/Common.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#define TUK_FRAMEWORK_SCENE using Scene::Scene

namespace TUK
{
	class Camera;
	class DirectionalLight;
	class GameObject;
	class GPUCommandBuffer;
	class ModelAsset;
	class Transform;

	/**
	 * @class Scene
	 * @brief 장면의 게임 객체를 관리하고 갱신 및 렌더링 순서를 조정합니다.
	 */
	class Scene
	{
	public:
		Scene() noexcept = default;
		virtual ~Scene() noexcept = default;

		Scene(const Scene&) = delete;
		Scene& operator=(const Scene&) = delete;

		Scene(Scene&&) = delete;
		Scene& operator=(Scene&&) = delete;

		/**
		 * @brief `Enter`를 처리합니다.
		 */
		void Enter();

		/**
		 * @brief early 갱신을 처리합니다.
		 */
		void EarlyUpdate();

		/**
		 * @brief 고정 시간 간격으로 갱신합니다.
		 */
		void FixedUpdate();

		/**
		 * @brief `Scene`를 갱신합니다.
		 */
		void Update();

		/**
		 * @brief 일반 갱신 뒤에 필요한 후속 처리를 수행합니다.
		 */
		void LateUpdate();

		/**
		 * @brief 렌더링에 앞서 필요한 상태를 준비합니다.
		 * @param commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void PreRender(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief `Scene`를 렌더링합니다.
		 * @param commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void Render(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief 렌더링을 마친 뒤 필요한 후처리를 수행합니다.
		 * @param commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void PostRender(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief `Exit`를 처리합니다.
		 */
		void Exit();

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate();

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] position 위치
		 * @param[in] rotation 회전
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] position 위치
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(const Vector3D<F32>& position);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] rotation 회전
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(const Quaternion<F32>& rotation);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param parent 변환 계층에서 바로 위에 연결된 부모 변환
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(Transform* parent);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] position 위치
		 * @param[in] rotation 회전
		 * @param parent 변환 계층에서 바로 위에 연결된 부모 변환
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(const Vector3D<F32>& position, const Quaternion<F32>& rotation, Transform* parent);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] model 모델
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(const ModelAsset* model);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] model 모델
		 * @param[in] position 위치
		 * @param[in] rotation 회전
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(
			const ModelAsset*      model,
			const Vector3D<F32>&   position,
			const Quaternion<F32>& rotation);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] model 모델
		 * @param[in] position 위치
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(const ModelAsset* model, const Vector3D<F32>& position);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] model 모델
		 * @param[in] rotation 회전
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(const ModelAsset* model, const Quaternion<F32>& rotation);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] model 모델
		 * @param parent 변환 계층에서 바로 위에 연결된 부모 변환
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(const ModelAsset* model, Transform* parent);

		/**
		 * @brief 게임 객체를 생성해 해당 장면에 등록합니다.
		 * @param[in] model 모델
		 * @param[in] position 위치
		 * @param[in] rotation 회전
		 * @param parent 변환 계층에서 바로 위에 연결된 부모 변환
		 * @return 생성한 게임 객체를 가리키는 포인터
		 */
		GameObject* Instantiate(
			const ModelAsset*      model,
			const Vector3D<F32>&   position,
			const Quaternion<F32>& rotation,
			Transform*             parent);

		/**
		 * @brief `Scene`를 제거합니다.
		 * @param gameObject 게임 객체
		 */
		void Destroy(GameObject* gameObject) noexcept;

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
		 * @brief main 조명을 반환합니다.
		 * @return main 조명 포인터
		 */
		[[nodiscard]] DirectionalLight* GetMainLight() noexcept;

		/**
		 * @brief main 조명을 반환합니다.
		 * @return main 조명 포인터
		 */
		[[nodiscard]] const DirectionalLight* GetMainLight() const noexcept;

		/**
		 * @brief extract 지속 객체 목록을 처리합니다.
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] std::vector<std::unique_ptr<GameObject>> ExtractPersistentObjects();

		/**
		 * @brief 넘겨받은 객체 목록을 해당 장면에 편입합니다.
		 * @param adopted 해당 장면에 편입할 객체 목록
		 */
		void AdoptObjects(std::vector<std::unique_ptr<GameObject>>&& adopted);

		/**
		 * @brief 해당 장면에 진입한 상태인지 확인합니다.
		 * @return 해당 장면의 진입 여부
		 */
		[[nodiscard]] bool IsEntered() const noexcept;

		/**
		 * @brief 현재 장면에서 제거되지 않은 객체 중 이름이 일치하는 첫 객체를 찾습니다.
		 * @param name 이름
		 * @return 장면 또는 월드가 소유하는 객체를 가리키는 비소유 포인터
		 * @retval 널 포인터 일치하는 객체가 없는 경우
		 */
		[[nodiscard]] GameObject* FindGameObjectByName(std::string_view name) noexcept;

		/**
		 * @brief 현재 장면에서 제거되지 않은 객체 중 이름이 일치하는 첫 객체를 찾습니다.
		 * @param name 이름
		 * @return 장면 또는 월드가 소유하는 객체를 가리키는 비소유 포인터
		 * @retval 널 포인터 일치하는 객체가 없는 경우
		 */
		[[nodiscard]] const GameObject* FindGameObjectByName(std::string_view name) const noexcept;

		/**
		 * @brief 객체 목록 이름으로 찾습니다.
		 * @param name 이름
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] std::vector<GameObject*> FindObjectsByName(std::string_view name);

		/**
		 * @brief 객체 목록 이름으로 찾습니다.
		 * @param name 이름
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] std::vector<const GameObject*> FindObjectsByName(std::string_view name) const;

		/**
		 * @brief 지정한 태그로 해당 장면에서 삭제되지 않은 객체를 찾습니다.
		 * @param tag 게임 객체를 찾을 때 비교할 태그
		 * @return 태그가 일치하는 첫 번째 게임 객체
		 * @retval 널 포인터 태그가 일치하는 유효한 객체가 없는 경우
		 */
		[[nodiscard]] GameObject* FindGameObjectByTag(std::string_view tag) noexcept;

		/**
		 * @brief 지정한 태그로 해당 장면에서 삭제되지 않은 객체를 찾습니다.
		 * @param tag 게임 객체를 찾을 때 비교할 태그
		 * @return 태그가 일치하는 첫 번째 게임 객체
		 * @retval 널 포인터 태그가 일치하는 유효한 객체가 없는 경우
		 */
		[[nodiscard]] const GameObject* FindGameObjectByTag(std::string_view tag) const noexcept;

		/**
		 * @brief 객체 목록 태그로 찾습니다.
		 * @param tag 태그
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] std::vector<GameObject*> FindObjectsByTag(std::string_view tag);

		/**
		 * @brief 객체 목록 태그로 찾습니다.
		 * @param tag 태그
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] std::vector<const GameObject*> FindObjectsByTag(std::string_view tag) const;

		/**
		 * @brief 객체 목록을 반환합니다.
		 * @return 객체 목록
		 */
		[[nodiscard]] auto GetObjects() noexcept;

		/**
		 * @brief 객체 목록을 반환합니다.
		 * @return 객체 목록
		 */
		[[nodiscard]] auto GetObjects() const noexcept;

		/**
		 * @brief 해당 장면의 렌더링에 사용할 카메라 목록을 반환합니다.
		 * @return 해당 장면에 등록된 카메라 목록
		 */
		[[nodiscard]] std::span<Camera* const> GetCameras() noexcept;

		/**
		 * @brief 해당 장면의 렌더링에 사용할 카메라 목록을 반환합니다.
		 * @return 해당 장면에 등록된 카메라 목록
		 */
		[[nodiscard]] std::span<const Camera* const> GetCameras() const noexcept;

		/**
		 * @brief 해당 장면을 비추는 방향광 목록을 반환합니다.
		 * @return 해당 장면에 등록된 방향광 목록
		 */
		[[nodiscard]] std::span<DirectionalLight* const> GetDirectionalLights() noexcept;

		/**
		 * @brief 해당 장면을 비추는 방향광 목록을 반환합니다.
		 * @return 해당 장면에 등록된 방향광 목록
		 */
		[[nodiscard]] std::span<const DirectionalLight* const> GetDirectionalLights() const noexcept;

	protected:
		/**
		 * @brief 해당 장면에 들어갈 때 호출됩니다.
		 */
		virtual void OnEnter();

		/**
		 * @brief 해당 장면을 벗어날 때 호출됩니다.
		 */
		virtual void OnExit();

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 */
		virtual void OnFixedUpdate();

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		virtual void OnUpdate();

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 */
		virtual void OnLateUpdate();

	private:
		/**
		 * @brief 장면 생명주기 멤버 함수 포인터 타입을 정의합니다.
		 */
		using SceneCallback = void (Scene::*)();

		/**
		 * @brief 게임 오브젝트 생명주기 멤버 함수 포인터 타입을 정의합니다.
		 */
		using GameObjectCallback = void (GameObject::*)();

		/**
		 * @brief 렌더링 단계 호출용 콜백 타입을 정의합니다.
		 */
		using RenderCallback = void (GameObject::*)(GPUCommandBuffer&);

		/**
		 * @brief `RunPhase`를 처리합니다.
		 * @tparam TCallback 콜백에 사용할 타입
		 * @param callback 콜백
		 */
		template <class TCallback>
		void RunPhase(TCallback callback);

		/**
		 * @brief 각 게임 객체에 지정한 작업을 적용합니다.
		 * @tparam TCallback 콜백에 사용할 타입
		 * @param callback 콜백
		 */
		template <class TCallback>
		void ForEachGameObject(TCallback callback);

		/**
		 * @brief 객체 목록을 갱신합니다.
		 * @param sceneCallback 장면 콜백
		 * @param gameObjectCallback 게임 객체 콜백
		 */
		void UpdateObjects(SceneCallback sceneCallback, GameObjectCallback gameObjectCallback);

		/**
		 * @brief 객체 목록을 렌더링합니다.
		 * @param callback 콜백
		 * @param commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void RenderObjects(RenderCallback callback, GPUCommandBuffer& commandBuffer);

		/**
		 * @brief 객체 목록을 제거합니다.
		 */
		void DestroyObjects();

		/**
		 * @brief 객체 목록을 초기화합니다.
		 */
		void ClearObjects();

		/**
		 * @brief `Entered` 여부.
		 */
		bool isEntered = false;

		/**
		 * @brief 실행 중 단계 여부.
		 */
		bool isRunningPhase = false;

		/**
		 * @brief 이 객체가 소유하는 객체 목록.
		 */
		std::vector<std::unique_ptr<GameObject>> objects{};

		/**
		 * @brief 활성 카메라 목록.
		 */
		std::vector<Camera*> activeCameras{};

		/**
		 * @brief 활성 방향성 광원 목록.
		 */
		std::vector<DirectionalLight*> activeDirectionalLights{};
	};

	inline bool Scene::IsEntered() const noexcept
	{
		return isEntered;
	}

	inline auto Scene::GetObjects() noexcept
	{
		return objects | std::views::transform(
							 [](const std::unique_ptr<GameObject>& gameObjectPtr) -> GameObject*
		{
			return gameObjectPtr.get();
		});
	}

	inline auto Scene::GetObjects() const noexcept
	{
		return objects | std::views::transform(
							 [](const std::unique_ptr<GameObject>& gameObjectPtr) -> const GameObject*
		{
			return gameObjectPtr.get();
		});
	}

	inline std::span<Camera* const> Scene::GetCameras() noexcept
	{
		return activeCameras;
	}

	inline std::span<const Camera* const> Scene::GetCameras() const noexcept
	{
		return activeCameras;
	}

	inline std::span<DirectionalLight* const> Scene::GetDirectionalLights() noexcept
	{
		return activeDirectionalLights;
	}

	inline std::span<const DirectionalLight* const> Scene::GetDirectionalLights() const noexcept
	{
		return activeDirectionalLights;
	}

	inline void Scene::OnEnter()
	{
	}

	inline void Scene::OnExit()
	{
	}

	inline void Scene::OnFixedUpdate()
	{
	}

	inline void Scene::OnUpdate()
	{
	}

	inline void Scene::OnLateUpdate()
	{
	}
}
