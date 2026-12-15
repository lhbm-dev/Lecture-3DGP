/**
 * @file
 * @brief 게임 객체의 컴포넌트 소유와 생명주기 갱신·충돌 전파를 담당하는 클래스를 선언합니다.
 */

#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Component.hpp"

namespace TUK
{
	class Scene;

	/**
	 * @class GameObject
	 * @brief 장면 객체의 컴포넌트와 갱신·렌더링 생명주기를 관리합니다.
	 */
	class GameObject final
	{
		friend class Scene;

	public:
		GameObject() = default;
		virtual ~GameObject() = default;

		GameObject(const GameObject&) = delete;
		GameObject& operator=(const GameObject&) = delete;

		/**
		 * @brief 활성화된 모든 컴포넌트의 프레임 갱신을 실행합니다.
		 * @param deltaTime 이전 갱신 이후 경과 시간
		 */
		void Update(float deltaTime);

		/**
		 * @brief 활성화된 모든 컴포넌트의 고정 시간 간격 갱신을 실행합니다.
		 * @param fixedDeltaTime 고정 갱신 단계의 시간 간격
		 */
		void FixedUpdate(float fixedDeltaTime);

		/**
		 * @brief 활성화된 모든 컴포넌트의 렌더링 단계를 실행합니다.
		 */
		void Render();

		/**
		 * @brief 해당 객체의 제거를 요청합니다.
		 */
		void Destroy();

		/**
		 * @brief 충돌 시작 시 모든 활성 컴포넌트에 이벤트를 전달합니다.
		 * @param[in] other 충돌한 상대 충돌체
		 */
		void NotifyCollisionEnter(Collider* other);

		/**
		 * @brief 충돌 유지 중 모든 활성 컴포넌트에 이벤트를 전달합니다.
		 * @param[in] other 충돌 중인 상대 충돌체
		 */
		void NotifyCollisionStay(Collider* other);

		/**
		 * @brief 충돌 종료 시 모든 활성 컴포넌트에 이벤트를 전달합니다.
		 * @param[in] other 분리가 일어난 상대 충돌체
		 */
		void NotifyCollisionExit(Collider* other);

		/**
		 * @brief 생성 인자를 전달해 컴포넌트를 만들고 객체에 부착합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @tparam Args 호출에 전달할 인자의 타입 목록
		 * @param args 호출 대상에 전달할 인자 목록
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 */
		template <class TComponent, class... Args>
		TComponent* AddComponent(Args&&... args);

		/**
		 * @brief 요청한 타입으로 변환 가능한 첫 컴포넌트를 찾습니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <class TComponent>
		TComponent* GetComponent();

		/**
		 * @brief 요청한 타입으로 변환 가능한 첫 컴포넌트를 찾습니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <class TComponent>
		const TComponent* GetComponent() const;

		/**
		 * @brief 컴포넌트를 제거합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 */
		template <class TComponent>
		void RemoveComponent();

		/**
		 * @brief 해당 게임 객체의 이름을 반환합니다.
		 * @return 해당 게임 객체의 이름에 대한 참조
		 */
		[[nodiscard]] const std::wstring& GetName() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 객체의 이름을 설정합니다.
		 * @param[in] newName 해당 객체에 붙일 새 이름
		 */
		void SetName(const std::wstring& newName);

		/**
		 * @brief 해당 객체에 설정된 태그를 반환합니다.
		 * @return 해당 객체에 설정된 태그
		 */
		[[nodiscard]] const std::wstring& GetTag() const noexcept;

		/**
		 * @brief 지정한 값으로 해당 객체의 태그를 설정합니다.
		 * @param[in] newTag 해당 객체에 붙일 새 태그
		 */
		void SetTag(const std::wstring& newTag);

		/**
		 * @brief 해당 객체가 활성 상태인지 확인합니다.
		 * @return 해당 객체의 활성화 여부
		 */
		[[nodiscard]] bool IsActive() const noexcept;

		/**
		 * @brief 지정한 값에 따라 해당 객체의 활성 상태를 설정합니다.
		 * @param newIsActive 활성화하려면 true, 비활성화하려면 false
		 */
		void SetActive(bool newIsActive);

		/**
		 * @brief 해당 객체에 제거가 요청되었는지 확인합니다.
		 * @return 해당 객체의 제거 요청 여부
		 */
		[[nodiscard]] bool IsDestroyed() const noexcept;

		/**
		 * @brief 해당 객체가 소속된 장면을 반환합니다.
		 * @return 해당 객체가 소속된 장면
		 */
		[[nodiscard]] Scene* GetScene() const noexcept;

	private:
		/**
		 * @brief 해당 게임 객체의 이름.
		 */
		std::wstring name{ L"New GameObject" };

		/**
		 * @brief 해당 객체를 분류하거나 탐색하는 데 쓰는 태그.
		 */
		std::wstring tag{ L"Untagged" };

		/**
		 * @brief 활성화 여부.
		 */
		bool isActive{ true };

		/**
		 * @brief 객체에 제거 요청이 들어왔는지 여부.
		 */
		bool isDestroyed{ false };

		/**
		 * @brief 해당 객체가 소속된 장면.
		 */
		Scene* scene{ nullptr };

		/**
		 * @brief 이 객체가 소유하는 컴포넌트 목록.
		 */
		std::vector<std::unique_ptr<Component>> components;
	};

	template <class TComponent, class... Args>
	inline TComponent* GameObject::AddComponent(Args&&... args)
	{
		std::unique_ptr<TComponent> component{ std::make_unique<TComponent>(std::forward<Args>(args)...) };
		component->owner = this;

		TComponent* componentPtr{ component.get() };
		components.emplace_back(std::move(component));

		componentPtr->Awake();
		if (isActive)
		{
			componentPtr->Enable();
		}

		return componentPtr;
	}

	template <class TComponent>
	inline TComponent* GameObject::GetComponent()
	{
		for (const std::unique_ptr<Component>& component : components)
		{
			if (TComponent* casted{ dynamic_cast<TComponent*>(component.get()) }; casted != nullptr)
			{
				return casted;
			}
		}

		return nullptr;
	}

	template <class TComponent>
	inline const TComponent* GameObject::GetComponent() const
	{
		for (const std::unique_ptr<Component>& component : components)
		{
			if (const TComponent* casted{ dynamic_cast<const TComponent*>(component.get()) }; casted != nullptr)
			{
				return casted;
			}
		}

		return nullptr;
	}

	template <class TComponent>
	inline void GameObject::RemoveComponent()
	{
		std::erase_if(
			components,
			[](const std::unique_ptr<Component>& component)
			{
				return dynamic_cast<TComponent*>(component.get()) != nullptr;
			});
	}
}
