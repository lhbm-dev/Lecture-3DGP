/**
 * @file
 * @brief 게임 객체의 컴포넌트 소유와 생명주기 관리를 담당하는 객체 클래스를 선언합니다.
 */

#pragma once

#include "Component.hpp"

namespace TUK
{
	class Scene;

	/**
	 * @class Object
	 * @brief 게임 객체에 부착된 컴포넌트와 객체의 생명주기를 관리합니다.
	 */
	class Object
	{
	public:
		Object() = default;
		virtual ~Object();

		Object(const Object&) = delete;
		Object& operator=(const Object&) = delete;

		Object(Object&&) = delete;
		Object& operator=(Object&&) = delete;

		/**
		 * @brief 해당 객체의 이름을 반환합니다.
		 * @return 해당 객체의 이름에 대한 참조
		 */
		[[nodiscard]] const std::string& GetName() const;

		/**
		 * @brief 지정한 값으로 해당 객체의 이름을 설정합니다.
		 * @param[in] newName 해당 객체에 붙일 새 이름
		 */
		void SetName(const std::string& newName);

		/**
		 * @brief 해당 객체에 설정된 태그를 반환합니다.
		 * @return 해당 객체에 설정된 태그
		 */
		[[nodiscard]] const std::string& GetTag() const;

		/**
		 * @brief 지정한 값으로 해당 객체의 태그를 설정합니다.
		 * @param[in] newTag 해당 객체에 붙일 새 태그
		 */
		void SetTag(const std::string& newTag);

		/**
		 * @brief 해당 객체가 활성 상태인지 확인합니다.
		 * @return 해당 객체의 활성화 여부
		 */
		[[nodiscard]] bool IsActive() const;

		/**
		 * @brief 지정한 값에 따라 해당 객체의 활성 상태를 설정합니다.
		 * @param active 활성화하려면 true, 비활성화하려면 false
		 */
		void SetActive(bool active);

		/**
		 * @brief 해당 객체에 제거가 요청되었는지 확인합니다.
		 * @return 해당 객체의 제거 요청 여부
		 */
		[[nodiscard]] bool IsDestroyed() const;

		/**
		 * @brief 해당 객체의 제거를 요청합니다.
		 */
		void Destroy();

		/**
		 * @brief 같은 타입의 컴포넌트가 있으면 재사용하고, 없으면 생성해 객체에 부착합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] TComponent* AddComponent();

		/**
		 * @brief 등록된 컴포넌트를 정확한 타입으로 조회합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] TComponent* GetComponent() const;

		/**
		 * @brief 컴포넌트 포함 여부를 확인합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 해당 객체에 지정한 타입의 컴포넌트가 있는지 여부
		 */
		template <std::derived_from<Component> TComponent>
		[[nodiscard]] bool HasComponent() const;

		/**
		 * @brief 컴포넌트를 제거합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 지정한 컴포넌트의 제거 요청 처리 여부
		 */
		template <std::derived_from<Component> TComponent>
		bool RemoveComponent();

		/**
		 * @brief 해당 객체의 위치·회전·크기를 관리하는 변환을 반환합니다.
		 * @return 해당 객체의 변환
		 */
		[[nodiscard]] Transform* GetTransform();

		/**
		 * @brief 해당 객체의 위치·회전·크기를 관리하는 변환을 반환합니다.
		 * @return 해당 객체의 변환
		 */
		[[nodiscard]] const Transform* GetTransform() const;

		/**
		 * @brief 해당 객체가 소속된 장면을 반환합니다.
		 * @return 해당 객체가 소속된 장면
		 */
		[[nodiscard]] Scene* GetCurrentScene() const;

		/**
		 * @brief 지정한 장면을 해당 객체가 소속될 장면으로 설정합니다.
		 * @param[in] scene 해당 객체가 소속될 장면
		 */
		void SetCurrentScene(Scene* scene);

		/**
		 * @brief 객체가 활성화되어 있으면 부착된 컴포넌트를 갱신합니다.
		 */
		void Update();

		/**
		 * @brief 객체가 활성화되어 있으면 부착된 컴포넌트를 렌더링합니다.
		 */
		void Render();

	private:
		/**
		 * @brief 해당 객체의 이름.
		 */
		std::string name{ "???" };

		/**
		 * @brief 해당 객체를 분류하거나 탐색하는 데 쓰는 태그.
		 */
		std::string tag{ "Untagged" };

		/**
		 * @brief 활성화 여부.
		 */
		bool isActive{ true };

		/**
		 * @brief 객체에 제거 요청이 들어왔는지 여부.
		 */
		bool isDestroyed{ false };

		/**
		 * @brief 이 객체가 소유하는 컴포넌트 목록.
		 */
		std::unordered_map<std::type_index, std::unique_ptr<Component>> components;

		/**
		 * @brief 변환.
		 */
		Transform* transform{ nullptr };

		/**
		 * @brief 현재 장면.
		 */
		Scene* currentScene{ nullptr };
	};

	template <std::derived_from<Component> TComponent>
	TComponent* Object::AddComponent()
	{
		auto [iterator, inserted] = components.try_emplace(typeid(TComponent), std::make_unique<TComponent>());

		auto* component = static_cast<TComponent*>(iterator->second.get());
		if (inserted)
		{
			component->Attach(this);

			if constexpr (std::derived_from<TComponent, Transform>)
			{
				transform = component;
			}
		}

		return component;
	}

	template <std::derived_from<Component> TComponent>
	TComponent* Object::GetComponent() const
	{
		const std::type_index typeIndex = typeid(TComponent);
		const auto            iterator = components.find(typeIndex);
		return iterator != components.end() ? static_cast<TComponent*>(iterator->second.get()) : nullptr;
	}

	template <std::derived_from<Component> TComponent>
	bool Object::HasComponent() const
	{
		return components.contains(typeid(TComponent));
	}

	template <std::derived_from<Component> TComponent>
	inline bool Object::RemoveComponent()
	{
		const std::type_index typeIndex = typeid(TComponent);
		const auto            iterator = components.find(typeIndex);
		if (iterator == components.end())
		{
			return false;
		}

		iterator->second->Detach();
		components.erase(iterator);

		if constexpr (std::derived_from<TComponent, Transform>)
		{
			transform = nullptr;
		}

		return true;
	}
}
