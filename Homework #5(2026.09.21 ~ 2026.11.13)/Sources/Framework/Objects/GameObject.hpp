/**
 * @file
 * @brief 컴포넌트 소유와 갱신·렌더링 생명주기를 관리하는 게임 객체 클래스를 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "Component.hpp"

namespace TUK
{
	class Scene;

	/**
	 * @class GameObject
	 * @brief 장면 객체의 컴포넌트와 갱신·렌더링 생명주기를 관리합니다.
	 */
	class GameObject
	{
	public:
		/**
		 * @brief 지정한 장면 소속으로 게임 객체를 생성합니다.
		 * @param[in,out] scene 해당 객체가 소속될 장면
		 */
		explicit GameObject(Scene* scene) noexcept;
		/**
		 * @brief 지정한 장면 소속과 이름으로 게임 객체를 생성합니다.
		 * @param[in,out] scene 해당 객체가 소속될 장면
		 * @param[in] name 해당 객체에 붙일 이름
		 */
		explicit GameObject(Scene* scene, std::string_view name) noexcept;
		/**
		 * @brief 지정한 장면 소속, 이름, 태그로 게임 객체를 생성합니다.
		 * @param[in,out] scene 해당 객체가 소속될 장면
		 * @param[in] name 해당 객체에 붙일 이름
		 * @param[in] tag 해당 객체에 붙일 태그
		 */
		explicit GameObject(Scene* scene, std::string_view name, std::string_view tag) noexcept;
		virtual ~GameObject() noexcept;

		GameObject(const GameObject&) = delete;
		GameObject& operator=(const GameObject&) = delete;

		GameObject(GameObject&&) noexcept = default;
		GameObject& operator=(GameObject&&) noexcept = default;

		/**
		 * @brief 고정 시간 간격으로 갱신합니다.
		 */
		void FixedUpdate();

		/**
		 * @brief 매 프레임 해당 게임 객체와 활성 컴포넌트를 갱신합니다.
		 */
		void Update();

		/**
		 * @brief 일반 갱신 뒤에 필요한 후속 처리를 수행합니다.
		 */
		void LateUpdate();

		/**
		 * @brief 렌더링에 앞서 필요한 상태를 준비합니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void PreRender(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief 해당 게임 객체와 활성 컴포넌트를 렌더링합니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void Render(GPUCommandBuffer& commandBuffer);

		/**
		 * @brief 렌더링을 마친 뒤 필요한 후처리를 수행합니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void PostRender(GPUCommandBuffer& commandBuffer);
#ifdef _DEBUG
		/**
		 * @brief 디버깅에 사용하는 기즈모의 렌더링 명령을 기록합니다.
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void DrawGizmos(GPUCommandBuffer& commandBuffer);
#endif

		/**
		 * @brief 해당 게임 객체의 이름을 반환합니다.
		 * @return 해당 게임 객체의 이름에 대한 참조
		 */
		[[nodiscard]] const std::string& GetName() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 객체의 이름을 설정합니다.
		 * @param[in] value 해당 객체에 붙일 새 이름
		 */
		void SetName(std::string_view value) noexcept;

		/**
		 * @brief 해당 객체에 설정된 태그를 반환합니다.
		 * @return 해당 객체에 설정된 태그
		 */
		[[nodiscard]] const std::string& GetTag() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 객체의 태그를 설정합니다.
		 * @param[in] value 해당 객체에 붙일 새 태그
		 */
		void SetTag(std::string_view value) noexcept;

		/**
		 * @brief 지정한 값이 해당 객체의 태그와 일치하는지 확인합니다.
		 * @param[in] value 현재 태그와 비교할 값
		 * @return 현재 태그와 입력값의 일치 여부
		 */
		[[nodiscard]] bool CompareTag(std::string_view value) const noexcept;

		/**
		 * @brief 해당 객체가 소속된 장면을 반환합니다.
		 * @return 해당 객체가 소속된 장면
		 */
		[[nodiscard]] const Scene* GetScene() const noexcept;

		/**
		 * @brief 해당 객체가 소속된 장면을 반환합니다.
		 * @return 해당 객체가 소속된 장면
		 */
		[[nodiscard]] Scene* GetScene() noexcept;

		/**
		 * @brief 활성 상태에 해당하는지 확인합니다.
		 * @return 해당 게임 객체의 활성화 여부
		 */
		[[nodiscard]] bool IsEnabled() const noexcept;

		/**
		 * @brief 해당 게임 객체의 활성화 여부를 설정합니다.
		 * @param[in] value 설정할 활성화 여부
		 */
		void SetEnabled(bool value) noexcept;

		/**
		 * @brief 장면이 바뀌어도 이 객체를 유지하는지 확인합니다.
		 * @return 장면을 바꾼 뒤 해당 게임 객체를 유지하는지 여부
		 */
		[[nodiscard]] bool ShouldDontDestoryOnLoad() const noexcept;

		/**
		 * @brief 장면이 바뀔 때 이 객체를 유지할지 지정합니다.
		 * @param[in] value 장면 전환 후에도 유지할지 여부
		 */
		void SetDontDestroyOnLoad(bool value) noexcept;

		/**
		 * @brief 해당 객체에 제거가 요청되었는지 확인합니다.
		 * @return 해당 객체의 제거 요청 여부
		 */
		[[nodiscard]] bool IsDestroyed() const noexcept;

		/**
		 * @brief 해당 객체의 제거를 요청합니다.
		 */
		void Destroy() noexcept;

		/**
		 * @brief 컴포넌트를 생성해 객체에 부착합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 */
		template <std::derived_from<Component> TComponent>
		TComponent* AddComponent();

		/**
		 * @brief 요청한 타입으로 등록되어 있고 제거되지 않은 컴포넌트를 찾습니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] TComponent* GetComponent() noexcept;

		/**
		 * @brief 요청한 타입으로 등록되어 있고 제거되지 않은 컴포넌트를 찾습니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] const TComponent* GetComponent() const noexcept;

		/**
		 * @brief 컴포넌트 포함 여부를 확인합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 해당 객체에 지정한 타입의 컴포넌트가 있는지 여부
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] bool HasComponent() const noexcept;

		/**
		 * @brief 컴포넌트를 제거합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 지정한 컴포넌트의 제거 요청 처리 여부
		 */
		template <std::derived_from<Component> TComponent>
		bool RemoveComponent() noexcept;

		/**
		 * @brief 부착된 컴포넌트를 순회할 수 있도록 제공합니다.
		 * @return 부착된 컴포넌트를 순회할 수 있는 범위
		 */
		[[nodiscard]] auto GetComponents() noexcept;

		/**
		 * @brief 부착된 컴포넌트를 순회할 수 있도록 제공합니다.
		 * @return 부착된 컴포넌트를 순회할 수 있는 범위
		 */
		[[nodiscard]] auto GetComponents() const noexcept;

	private:
		friend class Scene;

		/**
		 * @brief 컴포넌트 생명주기 멤버 함수 포인터 타입을 정의합니다.
		 */
		using ComponentCallback = void (Component::*)();

		/**
		 * @brief 렌더링 단계 호출용 콜백 타입을 정의합니다.
		 */
		using RenderCallback = void (Component::*)(GPUCommandBuffer&);

		/**
		 * @brief 컴포넌트 목록을 갱신합니다.
		 * @param[in] callback 각 활성 컴포넌트에 호출할 생명주기 멤버 함수 포인터
		 */
		void UpdateComponents(ComponentCallback callback);

		/**
		 * @brief 컴포넌트 목록을 렌더링합니다.
		 * @param[in] callback 각 활성 컴포넌트에 호출할 렌더링 멤버 함수 포인터
		 * @param[in,out] commandBuffer 그래픽 장치 명령을 기록할 커맨드 버퍼
		 */
		void RenderComponents(RenderCallback callback, GPUCommandBuffer& commandBuffer);

		/**
		 * @brief 제거가 요청된 컴포넌트를 정리합니다.
		 */
		void DestroyComponents();

		/**
		 * @brief 부착된 모든 컴포넌트를 정리합니다.
		 */
		void DestroyAllComponents();

		/**
		 * @brief 해당 게임 객체의 이름.
		 */
		std::string name{ "New GameObject" };

		/**
		 * @brief 해당 객체를 분류하거나 탐색하는 데 쓰는 태그.
		 */
		std::string tag{ "Untagged" };

		/**
		 * @brief 이 객체가 소유하는 컴포넌트 목록.
		 */
		std::vector<std::unique_ptr<Component>> components;

		/**
		 * @brief 컴포넌트 타입별 빠른 조회를 위한 매핑 테이블.
		 */
		std::unordered_map<std::type_index, Component*> componentsByType;

		/**
		 * @brief 해당 객체가 소속된 장면.
		 */
		Scene* scene = nullptr;

		/**
		 * @brief 활성화 여부.
		 */
		bool isEnabled = true;

		/**
		 * @brief 장면 전환 시 파괴하지 않고 유지할지 여부.
		 */
		bool dontDestroyOnLoad = false;

		/**
		 * @brief 객체에 제거 요청이 들어왔는지 여부.
		 */
		bool isDestroyed = false;
	};

	inline GameObject::GameObject(Scene* scene) noexcept
		: scene(scene)
	{
		ASSERT_FMT(scene, "엔티티의 월드가 nullptr입니다.");
	}

	inline GameObject::GameObject(Scene* scene, std::string_view name) noexcept
		: name(name)
		, scene(scene)
	{
		ASSERT_FMT(scene, "엔티티의 월드가 nullptr입니다.");
	}

	inline GameObject::GameObject(Scene* scene, std::string_view name, std::string_view tag) noexcept
		: name(name)
		, tag(tag)
		, scene(scene)
	{
		ASSERT_FMT(scene, "엔티티의 월드가 nullptr입니다.");
	}

	inline const std::string& GameObject::GetName() const noexcept
	{
		return name;
	}

	inline void GameObject::SetName(std::string_view value) noexcept
	{
		name = value;
	}

	inline const std::string& GameObject::GetTag() const noexcept
	{
		return tag;
	}

	inline void GameObject::SetTag(std::string_view value) noexcept
	{
		tag = value;
	}

	inline bool GameObject::CompareTag(std::string_view value) const noexcept
	{
		return std::string_view(tag) == value;
	}

	inline const Scene* GameObject::GetScene() const noexcept
	{
		return scene;
	}

	inline Scene* GameObject::GetScene() noexcept
	{
		return scene;
	}

	inline bool GameObject::IsEnabled() const noexcept
	{
		return isEnabled;
	}

	inline void GameObject::SetEnabled(bool value) noexcept
	{
		isEnabled = value;
	}

	inline bool GameObject::ShouldDontDestoryOnLoad() const noexcept
	{
		return dontDestroyOnLoad;
	}

	inline void GameObject::SetDontDestroyOnLoad(bool value) noexcept
	{
		dontDestroyOnLoad = value;
	}

	inline bool GameObject::IsDestroyed() const noexcept
	{
		return isDestroyed;
	}

	inline void GameObject::Destroy() noexcept
	{
		isDestroyed = true;
	}

	template <std::derived_from<Component> TComponent>
	TComponent* GameObject::AddComponent()
	{
		auto        component = std::make_unique<TComponent>(this);
		TComponent* componentPtr = component.get();

		components.push_back(std::move(component));
		componentsByType[std::type_index(typeid(TComponent))] = componentPtr;

		Component& addedComponent = *componentPtr;
		addedComponent.OnAwake();
		if (addedComponent.IsEnabled() && !addedComponent.IsDestroyed())
		{
			addedComponent.OnEnable();
		}

		return componentPtr;
	}

	template <std::derived_from<Component> TComponent>
	TComponent* GameObject::GetComponent() noexcept
	{
		const auto result = componentsByType.find(std::type_index(typeid(TComponent)));
		if (result != componentsByType.end() && !result->second->IsDestroyed())
		{
			return static_cast<TComponent*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<Component> TComponent>
	const TComponent* GameObject::GetComponent() const noexcept
	{
		const auto result = componentsByType.find(std::type_index(typeid(TComponent)));
		if (result != componentsByType.end() && !result->second->IsDestroyed())
		{
			return static_cast<const TComponent*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<Component> TComponent>
	bool GameObject::HasComponent() const noexcept
	{
		return GetComponent<TComponent>() != nullptr;
	}

	template <std::derived_from<Component> TComponent>
	bool GameObject::RemoveComponent() noexcept
	{
		TComponent* component = GetComponent<TComponent>();
		if (!component)
		{
			return false;
		}

		component->Destroy();
		return true;
	}

	inline auto GameObject::GetComponents() noexcept
	{
		return components | std::views::transform(
								[](const std::unique_ptr<Component>& componentPtr) -> Component*
		{
			return componentPtr.get();
		});
	}

	inline auto GameObject::GetComponents() const noexcept
	{
		return components | std::views::transform(
								[](const std::unique_ptr<Component>& componentPtr) -> const Component*
		{
			return componentPtr.get();
		});
	}
}
