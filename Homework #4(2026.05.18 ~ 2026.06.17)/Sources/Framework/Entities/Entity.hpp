/**
 * @file
 * @brief 컴포넌트를 소유하고 관리하는 `Entity` 클래스를 선언합니다.
 */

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
		 * @brief 소속 월드를 지정해 엔티티를 초기화합니다.
		 * @param[in,out] world 해당 엔티티가 속할 월드
		 */
		explicit Entity(World& world) noexcept;
		/**
		 * @brief 소속 월드와 이름을 지정해 엔티티를 초기화합니다.
		 * @param[in,out] world 해당 엔티티가 속할 월드
		 * @param[in] name 설정할 엔티티 이름
		 */
		explicit Entity(World& world, std::string_view name) noexcept;
		/**
		 * @brief 소속 월드, 이름, 태그를 지정해 엔티티를 초기화합니다.
		 * @param[in,out] world 해당 엔티티가 속할 월드
		 * @param[in] name 설정할 엔티티 이름
		 * @param[in] tag 설정할 엔티티 태그
		 */
		explicit Entity(World& world, std::string_view name, std::string_view tag) noexcept;
		virtual ~Entity() noexcept;

		Entity(const Entity&) = delete;
		Entity& operator=(const Entity&) = delete;

		Entity(Entity&&) noexcept = default;
		Entity& operator=(Entity&&) noexcept = default;

		/**
		 * @brief 해당 엔티티의 이름을 반환합니다.
		 * @return 해당 엔티티의 이름에 대한 상수 참조
		 */
		[[nodiscard]] const std::string& GetName() const noexcept;

		/**
		 * @brief 해당 엔티티의 이름을 설정합니다.
		 * @param[in] value 새로 설정할 엔티티 이름
		 */
		void SetName(std::string_view value) noexcept;

		/**
		 * @brief 해당 엔티티의 태그를 반환합니다.
		 * @return 해당 엔티티의 태그에 대한 상수 참조
		 */
		[[nodiscard]] const std::string& GetTag() const noexcept;

		/**
		 * @brief 해당 엔티티의 태그를 설정합니다.
		 * @param[in] value 새로 설정할 엔티티 태그
		 */
		void SetTag(std::string_view value) noexcept;

		/**
		 * @brief 해당 엔티티가 속한 월드의 읽기 전용 참조를 반환합니다.
		 * @return 소속 월드의 상수 참조
		 */
		[[nodiscard]] const World& GetWorld() const noexcept;

		/**
		 * @brief 해당 엔티티가 속한 월드의 참조를 반환합니다.
		 * @return 소속 월드 참조
		 */
		[[nodiscard]] World& GetWorld() noexcept;

		/**
		 * @brief 해당 엔티티의 활성 상태를 확인합니다.
		 * @return 해당 엔티티의 활성화 여부
		 */
		[[nodiscard]] bool IsEnabled() const noexcept;

		/**
		 * @brief 해당 엔티티의 활성 상태를 설정합니다.
		 * @param[in] value 설정할 활성화 여부
		 */
		void SetEnabled(bool value) noexcept;

		/**
		 * @brief 해당 엔티티에 제거가 요청되었는지 확인합니다.
		 * @return 해당 엔티티의 제거 요청 여부
		 */
		[[nodiscard]] bool IsDestroyed() const noexcept;

		/**
		 * @brief 해당 엔티티에 제거를 요청합니다.
		 */
		void Destroy() noexcept;

		/**
		 * @brief 지정한 형식의 컴포넌트를 생성해 해당 엔티티에 부착합니다.
		 * @tparam TComponent 부착할 컴포넌트 형식
		 * @tparam TArgs 컴포넌트 생성자에 전달할 인자 형식 목록
		 * @param[in] args 컴포넌트 생성자에 전달할 인자 목록
		 * @return 엔티티가 소유하는 새 컴포넌트의 비소유 포인터
		 */
		template <std::derived_from<Component> TComponent, class... TArgs>
		requires std::constructible_from<TComponent, Entity&, TArgs...> TComponent* AddComponent(TArgs&&... args);

		/**
		 * @brief 지정한 형식으로 등록되어 있고 제거 요청되지 않은 컴포넌트를 조회합니다.
		 * @tparam TComponent 조회할 컴포넌트 형식
		 * @return 일치하는 컴포넌트의 비소유 포인터
		 * @retval nullptr 일치하는 유효한 컴포넌트가 없는 경우
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] TComponent* GetComponent() noexcept;

		/**
		 * @brief 지정한 형식으로 등록되어 있고 제거 요청되지 않은 컴포넌트를 조회합니다.
		 * @tparam TComponent 조회할 컴포넌트 형식
		 * @return 일치하는 컴포넌트의 비소유 상수 포인터
		 * @retval nullptr 일치하는 유효한 컴포넌트가 없는 경우
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] const TComponent* GetComponent() const noexcept;

		/**
		 * @brief 지정한 형식의 유효한 컴포넌트 포함 여부를 확인합니다.
		 * @tparam TComponent 확인할 컴포넌트 형식
		 * @return 지정한 형식의 제거되지 않은 컴포넌트 보유 여부
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] bool HasComponent() const noexcept;

		/**
		 * @brief 지정한 형식의 컴포넌트에 제거를 요청합니다.
		 * @tparam TComponent 제거를 요청할 컴포넌트 형식
		 * @return 일치하는 컴포넌트를 찾아 제거를 요청했는지 여부
		 */
		template <std::derived_from<Component> TComponent>
		bool RemoveComponent() noexcept;

		/**
		 * @brief 부착된 컴포넌트 목록의 읽기 전용 뷰를 반환합니다.
		 * @return 내부 컴포넌트 소유 포인터 배열에 대한 뷰
		 */
		[[nodiscard]] std::span<const std::unique_ptr<Component>> GetComponents() const noexcept;

		/**
		 * @brief 제거가 요청된 컴포넌트들을 실제로 파기하고 목록에서 정리합니다.
		 */
		void DestroyComponents();

	private:
		/**
		 * @brief 부착된 모든 컴포넌트를 비활성화하고 즉시 제거합니다.
		 */
		void DestroyAllComponents();

		/**
		 * @brief 해당 엔티티의 이름.
		 */
		std::string name{ "New Entity" };

		/**
		 * @brief 해당 엔티티의 태그.
		 */
		std::string tag{ "Untagged" };

		/**
		 * @brief 해당 엔티티가 소유하는 컴포넌트 목록.
		 */
		std::vector<std::unique_ptr<Component>> components;

		/**
		 * @brief 유형별 컴포넌트 조회를 위한 연관 컨테이너.
		 */
		std::unordered_map<std::type_index, Component*> componentsByType;

		/**
		 * @brief 해당 엔티티가 속한 월드 참조.
		 */
		World& world;

		/**
		 * @brief 활성화 여부.
		 */
		bool isEnabled = true;

		/**
		 * @brief 제거 요청 여부.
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
