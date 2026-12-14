/**
 * @file
 * @brief 월드 안에서 컴포넌트 소유, 계층 탐색 및 생명주기 갱신 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

#include "Component.hpp"

namespace TUK
{
	class Transform;
	class World;

	/**
	 * @class Entity
	 * @brief 월드 안에서 컴포넌트 소유, 계층 탐색 및 생명주기 갱신 기능을 제공합니다.
	 */
	class Entity
	{
		friend class World;
		friend class Component;

	public:
		/**
		 * @brief 지정한 월드에 소속된 기본 이름의 엔티티를 초기화합니다.
		 * @param[in] world 해당 엔티티가 소속될 월드
		 */
		explicit Entity(World* world) noexcept;

		/**
		 * @brief 지정한 월드와 이름으로 엔티티를 초기화합니다.
		 * @param[in] world 해당 엔티티가 소속될 월드
		 * @param[in] name 해당 엔티티에 부여할 이름
		 */
		explicit Entity(World* world, std::string_view name) noexcept;

		/**
		 * @brief 지정한 월드, 이름 및 태그로 엔티티를 초기화합니다.
		 * @param[in] world 해당 엔티티가 소속될 월드
		 * @param[in] name 해당 엔티티에 부여할 이름
		 * @param[in] tag 해당 엔티티에 부여할 분류 태그
		 */
		explicit Entity(World* world, std::string_view name, std::string_view tag) noexcept;
		virtual ~Entity() noexcept;

		Entity(const Entity&) = delete;
		Entity& operator=(const Entity&) = delete;

		Entity(Entity&&) noexcept = default;
		Entity& operator=(Entity&&) noexcept = default;

		/**
		 * @brief 고정 시간 간격으로 갱신합니다.
		 */
		void FixedUpdate();

		/**
		 * @brief 부착된 활성 컴포넌트의 일반 갱신을 실행합니다.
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
		 * @brief 부착된 활성 컴포넌트의 렌더링을 실행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void Render(SystemContext& context);

		/**
		 * @brief 렌더링을 마친 뒤 필요한 후처리를 수행합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void PostRender(SystemContext& context);
#ifdef _DEBUG
		/**
		 * @brief 디버깅에 사용하는 기즈모의 렌더링 명령을 기록합니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void DrawGizmos(SystemContext& context);
#endif

		/**
		 * @brief 해당 엔티티의 이름을 반환합니다.
		 * @return 해당 엔티티에 설정된 이름
		 */
		[[nodiscard]] const std::string& GetName() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 엔티티의 이름을 설정합니다.
		 * @param[in] value 해당 엔티티에 붙일 새 이름
		 */
		void SetName(std::string_view value) noexcept;

		/**
		 * @brief 해당 엔티티의 분류 태그를 반환합니다.
		 * @return 해당 엔티티에 설정된 태그
		 */
		[[nodiscard]] const std::string& GetTag() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 엔티티의 태그를 설정합니다.
		 * @param[in] value 해당 엔티티에 붙일 새 태그
		 */
		void SetTag(std::string_view value) noexcept;

		/**
		 * @brief 해당 엔티티의 태그가 지정한 문자열과 일치하는지 확인합니다.
		 * @param[in] value 현재 태그와 비교할 문자열
		 * @return 현재 태그와 지정한 문자열의 일치 여부
		 */
		[[nodiscard]] bool CompareTag(std::string_view value) const noexcept;

		/**
		 * @brief 해당 엔티티의 물리 레이어 번호를 반환합니다.
		 * @return 물리 레이어 번호(0~31)
		 */
		[[nodiscard]] U8 GetLayer() const noexcept;

		/**
		 * @brief 지정한 번호로 해당 엔티티의 물리 레이어를 설정합니다.
		 * @param[in] value 새로 설정할 물리 레이어 번호(0~31)
		 */
		void SetLayer(U8 value) noexcept;

		/**
		 * @brief 현재 객체가 소속된 월드를 조회합니다.
		 * @return 해당 엔티티가 소속된 월드
		 */
		[[nodiscard]] const World* GetWorld() const noexcept;

		/**
		 * @brief 현재 객체가 소속된 월드를 조회합니다.
		 * @return 해당 엔티티가 소속된 월드
		 */
		[[nodiscard]] World* GetWorld() noexcept;

		/**
		 * @brief 해당 엔티티의 변환 컴포넌트를 반환합니다.
		 * @return 해당 엔티티의 Transform 포인터
		 */
		[[nodiscard]] const Transform* GetTransform() const noexcept;

		/**
		 * @brief 해당 엔티티의 변환 컴포넌트를 반환합니다.
		 * @return 해당 엔티티의 Transform 포인터
		 */
		[[nodiscard]] Transform* GetTransform() noexcept;

		/**
		 * @brief 해당 엔티티의 활성화 상태를 확인합니다.
		 * @return 해당 엔티티의 활성화 여부
		 */
		[[nodiscard]] bool IsEnabled() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 엔티티의 활성 상태를 설정합니다.
		 * @param[in] value 활성화하려면 참, 비활성화하려면 거짓
		 */
		void SetEnabled(bool value) noexcept;

		/**
		 * @brief 월드 전환 시 해당 엔티티를 유지하는지 확인합니다.
		 * @return 월드를 바꾼 뒤 해당 엔티티를 유지하는지 여부
		 */
		[[nodiscard]] bool ShouldDontDestoryOnLoad() const noexcept;

		/**
		 * @brief 월드 전환 시 해당 엔티티와 자식 계층을 유지할지 설정합니다.
		 * @param[in] value 월드 전환 후에도 유지할지 여부
		 */
		void SetDontDestroyOnLoad(bool value) noexcept;

		/**
		 * @brief 해당 엔티티에 제거가 요청되었는지 확인합니다.
		 * @return 해당 엔티티의 파괴 요청 여부
		 */
		[[nodiscard]] bool IsDestroyed() const noexcept;

		/**
		 * @brief 해당 엔티티와 자식 계층 전체에 제거 요청을 표시합니다.
		 */
		void Destroy() noexcept;

		/**
		 * @brief 지정한 타입의 컴포넌트를 해당 엔티티에 부착하고 초기화 콜백을 즉시 실행합니다.
		 * @tparam TComponent 생성할 컴포넌트 타입
		 * @return 해당 엔티티가 소유하는 컴포넌트의 비소유 포인터
		 */
		template <std::derived_from<Component> TComponent>
		TComponent* AddComponent();

		/**
		 * @brief 요청한 타입으로 등록되어 있고 제거되지 않은 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @return 해당 엔티티가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] TComponent* GetComponent() noexcept;

		/**
		 * @brief 요청한 타입으로 등록되어 있고 제거되지 않은 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @return 해당 엔티티가 소유하는 컴포넌트를 가리키는 읽기 전용 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] const TComponent* GetComponent() const noexcept;

		/**
		 * @brief 지정한 타입의 컴포넌트를 조회해 출력 포인터에 저장합니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[out] outComponent 찾은 컴포넌트 포인터, 없으면 널 값
		 * @return 컴포넌트를 찾았는지 여부
		 */
		template <std::derived_from<Component> TComponent>
		bool TryGetComponent(TComponent*& outComponent) noexcept;

		/**
		 * @brief 지정한 타입의 컴포넌트를 조회해 출력 포인터에 저장합니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[out] outComponent 찾은 컴포넌트 포인터, 없으면 널 값
		 * @return 컴포넌트를 찾았는지 여부
		 */
		template <std::derived_from<Component> TComponent>
		bool TryGetComponent(const TComponent*& outComponent) const noexcept;

		/**
		 * @brief 자신과 자식 계층에서 지정한 타입의 첫 번째 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 엔티티와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터, 없으면 널 값
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] TComponent* GetComponentInChildren(bool includeInactive = false) noexcept;

		/**
		 * @brief 자신과 자식 계층에서 지정한 타입의 첫 번째 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 엔티티와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터, 없으면 널 값
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] const TComponent* GetComponentInChildren(bool includeInactive = false) const noexcept;

		/**
		 * @brief 자신과 자식 계층에서 지정한 타입의 모든 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 엔티티와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터 목록
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] std::vector<TComponent*> GetComponentsInChildren(bool includeInactive = false);

		/**
		 * @brief 자신과 자식 계층에서 지정한 타입의 모든 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 엔티티와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터 목록
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] std::vector<const TComponent*> GetComponentsInChildren(bool includeInactive = false) const;

		/**
		 * @brief 자신과 부모 계층에서 지정한 타입의 첫 번째 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 엔티티와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터, 없으면 널 값
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] TComponent* GetComponentInParent(bool includeInactive = false) noexcept;

		/**
		 * @brief 자신과 부모 계층에서 지정한 타입의 첫 번째 컴포넌트를 찾습니다.
		 * @tparam TComponent 조회할 컴포넌트 타입
		 * @param[in] includeInactive 비활성 엔티티와 컴포넌트까지 포함하려면 참
		 * @return 찾은 컴포넌트 포인터, 없으면 널 값
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] const TComponent* GetComponentInParent(bool includeInactive = false) const noexcept;

		/**
		 * @brief 해당 엔티티에 지정한 타입의 컴포넌트가 부착되어 있는지 확인합니다.
		 * @tparam TComponent 보유 여부를 확인할 컴포넌트 타입
		 * @return 지정한 타입의 컴포넌트 보유 여부
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] bool HasComponent() const noexcept;

		/**
		 * @brief 해당 엔티티에서 지정한 타입의 컴포넌트에 제거를 요청합니다.
		 * @tparam TComponent 제거할 컴포넌트 타입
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
		/**
		 * @brief 컴포넌트 생명주기 멤버 함수 포인터 타입을 정의합니다.
		 */
		using ComponentCallback = void (Component::*)(SystemContext&);

		/**
		 * @brief 소속 월드의 시스템 실행 컨텍스트를 반환합니다.
		 * @return 해당 엔티티가 속한 월드의 실행 컨텍스트
		 */
		[[nodiscard]] SystemContext& GetSystemContext() const noexcept;

		/**
		 * @brief 부착된 활성 컴포넌트들에 지정한 갱신 콜백을 실행합니다.
		 * @param[in] callback 갱신 단계에서 각 컴포넌트에 호출할 멤버 함수
		 */
		void UpdateComponents(ComponentCallback callback);

		/**
		 * @brief 부착된 활성 컴포넌트들에 지정한 렌더링 콜백을 실행합니다.
		 * @param[in] callback 렌더링 단계에서 각 컴포넌트에 호출할 멤버 함수
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void RenderComponents(ComponentCallback callback, SystemContext& context);

		/**
		 * @brief 제거가 요청된 컴포넌트를 정리합니다.
		 */
		void DestroyComponents();

		/**
		 * @brief 부착된 모든 컴포넌트를 종료하고 제거합니다.
		 */
		void DestroyAllComponents();

		/**
		 * @brief 해당 엔티티의 이름.
		 */
		std::string name{ "New GameObject" };

		/**
		 * @brief 해당 엔티티를 분류하거나 검색할 때 사용하는 태그 문자열.
		 */
		std::string tag{ "Untagged" };

		/**
		 * @brief 물리 충돌 및 공간 질의 필터링에 사용하는 레이어 번호(0~31).
		 */
		U8 layer = 0;

		/**
		 * @brief 해당 엔티티가 소유하는 컴포넌트 목록.
		 */
		std::vector<std::unique_ptr<Component>> components;

		/**
		 * @brief 타입별로 부착된 컴포넌트를 빠르게 조회하는 색인.
		 */
		std::unordered_map<std::type_index, Component*> componentsByType;

		/**
		 * @brief 해당 엔티티가 소속된 월드.
		 */
		World* world = nullptr;

		/**
		 * @brief 해당 엔티티에 기본 부착된 변환 컴포넌트.
		 */
		Transform* transform = nullptr;

		/**
		 * @brief 해당 엔티티의 활성화 여부.
		 */
		bool isEnabled = true;

		/**
		 * @brief 월드 전환 시 해당 엔티티의 유지 여부.
		 */
		bool dontDestroyOnLoad = false;

		/**
		 * @brief 해당 엔티티에 제거 요청이 들어왔는지 여부.
		 */
		bool isDestroyed = false;
	};

	inline Entity::Entity(World* world) noexcept
		: world(world)
	{
		ASSERT_FMT(this->world, "엔티티의 월드가 nullptr입니다.");
	}

	inline Entity::Entity(World* world, std::string_view name) noexcept
		: name(name)
		, world(world)
	{
		ASSERT_FMT(this->world, "엔티티의 월드가 nullptr입니다.");
	}

	inline Entity::Entity(World* world, std::string_view name, std::string_view tag) noexcept
		: name(name)
		, tag(tag)
		, world(world)
	{
		ASSERT_FMT(this->world, "엔티티의 월드가 nullptr입니다.");
	}

	inline const std::string& Entity::GetName() const noexcept
	{
		return name;
	}

	inline void Entity::SetName(std::string_view value) noexcept
	{
		name = value;
	}

	inline const std::string& Entity::GetTag() const noexcept
	{
		return tag;
	}

	inline void Entity::SetTag(std::string_view value) noexcept
	{
		tag = value;
	}

	inline bool Entity::CompareTag(std::string_view value) const noexcept
	{
		return std::string_view(tag) == value;
	}

	inline U8 Entity::GetLayer() const noexcept
	{
		return layer;
	}

	inline void Entity::SetLayer(U8 value) noexcept
	{
		ASSERT_FMT(value < 32, "물리 레이어 번호는 0 이상 31 이하이어야 합니다.");
		layer = value;
	}

	inline const World* Entity::GetWorld() const noexcept
	{
		ASSERT_FMT(world, "엔티티의 월드가 nullptr입니다.");
		return world;
	}

	inline World* Entity::GetWorld() noexcept
	{
		ASSERT_FMT(world, "엔티티의 월드가 nullptr입니다.");
		return world;
	}

	inline const Transform* Entity::GetTransform() const noexcept
	{
		ASSERT_FMT(transform, "엔티티의 Transform이 nullptr입니다.");
		return transform;
	}

	inline Transform* Entity::GetTransform() noexcept
	{
		ASSERT_FMT(transform, "엔티티의 Transform이 nullptr입니다.");
		return transform;
	}

	inline bool Entity::IsEnabled() const noexcept
	{
		return isEnabled;
	}

	inline void Entity::SetEnabled(bool value) noexcept
	{
		isEnabled = value;
	}

	inline bool Entity::ShouldDontDestoryOnLoad() const noexcept
	{
		return dontDestroyOnLoad;
	}

	inline void Entity::SetDontDestroyOnLoad(bool value) noexcept
	{
		dontDestroyOnLoad = value;
	}

	inline bool Entity::IsDestroyed() const noexcept
	{
		return isDestroyed;
	}

	template <std::derived_from<Component> TComponent>
	TComponent* Entity::AddComponent()
	{
		ASSERT_FMT(!isDestroyed, "파괴된 엔티티에 컴포넌트를 추가할 수 없습니다.");
		const std::type_index typeIndex(typeid(TComponent));
		if constexpr (std::same_as<TComponent, Transform>)
		{
			if (TComponent* existing = GetComponent<TComponent>())
			{
				return existing;
			}
		}

		auto        component = std::make_unique<TComponent>(this);
		TComponent* componentPtr = component.get();

		components.push_back(std::move(component));
		componentsByType[typeIndex] = componentPtr;
		if constexpr (std::same_as<TComponent, Transform>)
		{
			transform = componentPtr;
		}

		Component& addedComponent = *componentPtr;
		addedComponent.OnAwake(GetSystemContext());
		if (addedComponent.IsEnabled() && !addedComponent.IsDestroyed())
		{
			addedComponent.OnEnable(GetSystemContext());
		}

		return componentPtr;
	}

	template <std::derived_from<Component> TComponent>
	TComponent* Entity::GetComponent() noexcept
	{
		const auto result = componentsByType.find(std::type_index(typeid(TComponent)));
		if (result != componentsByType.end() && !result->second->IsDestroyed())
		{
			return static_cast<TComponent*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<Component> TComponent>
	const TComponent* Entity::GetComponent() const noexcept
	{
		const auto result = componentsByType.find(std::type_index(typeid(TComponent)));
		if (result != componentsByType.end() && !result->second->IsDestroyed())
		{
			return static_cast<const TComponent*>(result->second);
		}

		return nullptr;
	}

	template <std::derived_from<Component> TComponent>
	bool Entity::TryGetComponent(TComponent*& outComponent) noexcept
	{
		outComponent = GetComponent<TComponent>();
		return outComponent != nullptr;
	}

	template <std::derived_from<Component> TComponent>
	bool Entity::TryGetComponent(const TComponent*& outComponent) const noexcept
	{
		outComponent = GetComponent<TComponent>();
		return outComponent != nullptr;
	}

	template <std::derived_from<Component> TComponent>
	bool Entity::HasComponent() const noexcept
	{
		return GetComponent<TComponent>() != nullptr;
	}

	template <std::derived_from<Component> TComponent>
	bool Entity::RemoveComponent() noexcept
	{
		if constexpr (std::same_as<TComponent, Transform>)
		{
			return false;
		}

		TComponent* component = GetComponent<TComponent>();
		if (!component)
		{
			return false;
		}

		component->Destroy();
		return true;
	}

	inline auto Entity::GetComponents() noexcept
	{
		return components | std::views::transform(
								[](const std::unique_ptr<Component>& componentPtr) -> Component*
		{
			return componentPtr.get();
		});
	}

	inline auto Entity::GetComponents() const noexcept
	{
		return components | std::views::transform(
								[](const std::unique_ptr<Component>& componentPtr) -> const Component*
		{
			return componentPtr.get();
		});
	}

	template <std::derived_from<Component> TComponent>
	TComponent* Component::AddComponent()
	{
		return GetOwner()->AddComponent<TComponent>();
	}

	template <std::derived_from<Component> TComponent>
	TComponent* Component::GetComponent() noexcept
	{
		return GetOwner()->GetComponent<TComponent>();
	}

	template <std::derived_from<Component> TComponent>
	const TComponent* Component::GetComponent() const noexcept
	{
		return GetOwner()->GetComponent<TComponent>();
	}

	template <std::derived_from<Component> TComponent>
	bool Component::TryGetComponent(TComponent*& outComponent) noexcept
	{
		return GetOwner()->TryGetComponent<TComponent>(outComponent);
	}

	template <std::derived_from<Component> TComponent>
	bool Component::TryGetComponent(const TComponent*& outComponent) const noexcept
	{
		return GetOwner()->TryGetComponent<TComponent>(outComponent);
	}

	template <std::derived_from<Component> TComponent>
	bool Component::HasComponent() const noexcept
	{
		return GetOwner()->HasComponent<TComponent>();
	}
}
