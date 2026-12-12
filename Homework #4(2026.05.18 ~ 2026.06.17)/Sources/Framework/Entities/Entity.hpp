#pragma once

#include <concepts>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../Core/Common.hpp"

#include "Component.hpp"

namespace TUK
{
	class World;

	/**
	 * @class Entity
	 * @brief 월드 안에서 컴포넌트를 소유하고 갱신과 제거를 조정합니다.
	 */
	class Entity
	{
	public:
		/**
		 * @brief `Entity` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param world 월드
		 */
		explicit Entity(World& world) noexcept;
		/**
		 * @brief `Entity` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param world 월드
		 * @param name 이름
		 */
		explicit Entity(World& world, std::string_view name) noexcept;
		/**
		 * @brief `Entity` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param world 월드
		 * @param name 이름
		 * @param tag 태그
		 */
		explicit Entity(World& world, std::string_view name, std::string_view tag) noexcept;
		virtual ~Entity() noexcept;

		Entity(const Entity&) = delete;
		Entity& operator=(const Entity&) = delete;

		Entity(Entity&&) noexcept = default;
		Entity& operator=(Entity&&) noexcept = default;

		/**
		 * @brief 해당 엔티티의 이름을 반환합니다.
		 * @return 해당 엔티티의 이름에 대한 참조
		 */
		[[nodiscard]] const std::string& GetName() const noexcept;

		/**
		 * @brief 이름을 지정합니다.
		 * @param value 새로 설정할 이름
		 */
		void SetName(std::string_view value) noexcept;

		/**
		 * @brief 태그를 반환합니다.
		 * @return 태그 참조
		 */
		[[nodiscard]] const std::string& GetTag() const noexcept;

		/**
		 * @brief 태그를 지정합니다.
		 * @param value 새로 설정할 태그
		 */
		void SetTag(std::string_view value) noexcept;

		/**
		 * @brief 현재 객체가 소속된 월드를 조회합니다.
		 * @return 월드 참조
		 */
		[[nodiscard]] const World& GetWorld() const noexcept;

		/**
		 * @brief 현재 객체가 소속된 월드를 조회합니다.
		 * @return 월드 참조
		 */
		[[nodiscard]] World& GetWorld() noexcept;

		/**
		 * @brief 활성 상태에 해당하는지 확인합니다.
		 * @return 해당 엔티티의 활성화 여부
		 */
		[[nodiscard]] bool IsEnabled() const noexcept;

		/**
		 * @brief 이 객체 또는 구성 요소를 활성화할지 지정합니다.
		 * @param value 새로 설정할 활성
		 */
		void SetEnabled(bool value) noexcept;

		/**
		 * @brief 이 객체에 제거가 요청되었는지 확인합니다.
		 * @return 해당 엔티티의 파괴 여부
		 */
		[[nodiscard]] bool IsDestroyed() const noexcept;

		/**
		 * @brief `Entity`를 제거합니다.
		 */
		void Destroy() noexcept;

		/**
		 * @brief 컴포넌트를 생성해 객체에 부착합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @tparam TArgs 호출에 전달할 인자의 타입 목록
		 * @param args 호출 대상에 전달할 인자 목록
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 */
		template <std::derived_from<Component> TComponent, class... TArgs>
		requires std::constructible_from<TComponent, Entity&, TArgs...> TComponent* AddComponent(TArgs&&... args);

		/**
		 * @brief 요청한 타입으로 등록되어 있고 제거되지 않은 컴포넌트를 찾습니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 * @retval 널 포인터 일치하는 컴포넌트가 없는 경우
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] TComponent* GetComponent() noexcept;

		/**
		 * @brief 요청한 타입으로 등록되어 있고 제거되지 않은 컴포넌트를 찾습니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 * @retval 널 포인터 일치하는 컴포넌트가 없는 경우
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
		 * @return 기존 저장소를 참조하는 소유권 없는 범위
		 */
		[[nodiscard]] std::span<const std::unique_ptr<Component>> GetComponents() const noexcept;

		/**
		 * @brief 컴포넌트 목록을 제거합니다.
		 */
		void DestroyComponents();

	private:
		/**
		 * @brief all 컴포넌트 목록을 제거합니다.
		 */
		void DestroyAllComponents();

		/**
		 * @brief 해당 엔티티의 이름.
		 */
		std::string name{ "New Entity" };

		/**
		 * @brief 태그.
		 */
		std::string tag{ "Untagged" };

		/**
		 * @brief 이 객체가 소유하는 컴포넌트 목록.
		 */
		std::vector<std::unique_ptr<Component>> components;

		/**
		 * @brief 컴포넌트 목록 by 유형를 찾기 위한 연관 자료구조.
		 */
		std::unordered_map<std::type_index, Component*> componentsByType;

		/**
		 * @brief 월드.
		 */
		World& world;

		/**
		 * @brief 활성화 여부.
		 */
		bool isEnabled = true;

		/**
		 * @brief 객체에 제거 요청이 들어왔는지 여부.
		 */
		bool isDestroyed = false;
	};

	inline Entity::Entity(World& world) noexcept
		: world(world)
	{
	}

	inline Entity::Entity(World& world, std::string_view name) noexcept
		: name(name)
		, world(world)
	{
	}

	inline Entity::Entity(World& world, std::string_view name, std::string_view tag) noexcept
		: name(name)
		, tag(tag)
		, world(world)
	{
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

	inline const World& Entity::GetWorld() const noexcept
	{
		return world;
	}

	inline World& Entity::GetWorld() noexcept
	{
		return world;
	}

	inline bool Entity::IsEnabled() const noexcept
	{
		return isEnabled;
	}

	inline void Entity::SetEnabled(bool value) noexcept
	{
		isEnabled = value;
	}

	inline bool Entity::IsDestroyed() const noexcept
	{
		return isDestroyed;
	}

	inline void Entity::Destroy() noexcept
	{
		isDestroyed = true;
	}

	template <std::derived_from<Component> TComponent, class... TArgs>
	requires std::constructible_from<TComponent, Entity&, TArgs...> TComponent* Entity::AddComponent(TArgs&&... args)
	{
		auto        component = std::make_unique<TComponent>(*this, std::forward<TArgs>(args)...);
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
	bool Entity::HasComponent() const noexcept
	{
		return GetComponent<TComponent>() != nullptr;
	}

	template <std::derived_from<Component> TComponent>
	bool Entity::RemoveComponent() noexcept
	{
		TComponent* component = GetComponent<TComponent>();
		if (!component)
		{
			return false;
		}

		component->Destroy();
		return true;
	}

	inline std::span<const std::unique_ptr<Component>> Entity::GetComponents() const noexcept
	{
		return components;
	}
}
