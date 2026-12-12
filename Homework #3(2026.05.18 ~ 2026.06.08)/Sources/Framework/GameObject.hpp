#pragma once

#include <algorithm>
#include <cassert>
#include <memory>
#include <string>
#include <vector>

#include "Component.hpp"
#include "Matrix4x4.hpp"

namespace TUK
{
	class Scene;

	/**
	 * @struct ObjectConstants
	 * @brief 개별 객체의 월드 행렬을 셰이더에 전달하는 상수 레이아웃을 정의합니다.
	 */
	struct alignas(256) ObjectConstants final
	{
		/**
		 * @brief 로컬 좌표를 월드 좌표로 변환하는 행렬.
		 */
		Matrix4x4 worldMatrix;
	};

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

		/**
		 * @brief `GameObject`를 갱신합니다.
		 */
		void Update();

		/**
		 * @brief 일반 갱신 뒤에 필요한 후속 처리를 수행합니다.
		 */
		void LateUpdate();

		/**
		 * @brief 고정 시간 간격으로 갱신합니다.
		 */
		void FixedUpdate();

		/**
		 * @brief `GameObject`를 렌더링합니다.
		 */
		void Render();

		/**
		 * @brief 해당 객체의 제거를 요청합니다.
		 */
		void Destroy();

		/**
		 * @brief `NotifyCollisionEnter`를 처리합니다.
		 * @param other 연산 또는 비교에 사용할 상대 값
		 */
		void NotifyCollisionEnter(Collider* other);

		/**
		 * @brief `NotifyCollisionStay`를 처리합니다.
		 * @param other 연산 또는 비교에 사용할 상대 값
		 */
		void NotifyCollisionStay(Collider* other);

		/**
		 * @brief `NotifyCollisionExit`를 처리합니다.
		 * @param other 연산 또는 비교에 사용할 상대 값
		 */
		void NotifyCollisionExit(Collider* other);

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
		 * @param newIsActive 활성화하려면 참, 비활성화하려면 거짓
		 */
		void SetActive(bool newIsActive);

		/**
		 * @brief 해당 객체에 제거가 요청되었는지 확인합니다.
		 * @return 해당 객체의 제거 요청 여부
		 */
		[[nodiscard]] bool IsDestroyed() const noexcept;

		/**
		 * @brief 제거 대기 중 상태에 해당하는지 확인합니다.
		 * @return 해당 객체의 파괴 예약 여부
		 */
		[[nodiscard]] bool IsDestroyPending() const noexcept;

		/**
		 * @brief 해당 객체가 소속된 장면을 반환합니다.
		 * @return 해당 객체가 소속된 장면
		 */
		[[nodiscard]] Scene* GetScene() const noexcept;

		/**
		 * @brief 새 컴포넌트를 생성해 다음 반영 단계까지 추가 대기열에 보관합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 */
		template <class TComponent>
		TComponent* AddComponent();

		/**
		 * @brief 제거 대기 중인 항목을 제외하고 요청한 타입에 맞는 컴포넌트를 찾습니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 * @retval 널 포인터 일치하는 컴포넌트가 없는 경우
		 */
		template <class TComponent>
		TComponent* GetComponent();

		/**
		 * @brief 제거 대기 중인 항목을 제외하고 요청한 타입에 맞는 컴포넌트를 찾습니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @return 객체가 소유하는 컴포넌트를 가리키는 비소유 포인터
		 * @retval 널 포인터 일치하는 컴포넌트가 없는 경우
		 */
		template <class TComponent>
		const TComponent* GetComponent() const;

		/**
		 * @brief 컴포넌트를 처리할 수 있는지 검사하고 가능하면 작업을 시도합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @param newComponent 컴포넌트
		 * @return 지정한 타입의 컴포넌트 조회 및 출력 인자 저장 성공 여부
		 */
		template <class TComponent>
		bool TryGetComponent(TComponent** newComponent);

		/**
		 * @brief 컴포넌트를 처리할 수 있는지 검사하고 가능하면 작업을 시도합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 * @param[in] newComponent 컴포넌트
		 * @return 지정한 타입의 컴포넌트 조회 및 출력 인자 저장 성공 여부
		 */
		template <class TComponent>
		bool TryGetComponent(const TComponent** newComponent) const;

		/**
		 * @brief 컴포넌트를 제거합니다.
		 * @tparam TComponent 부착하거나 조회할 컴포넌트 타입
		 */
		template <class TComponent>
		void RemoveComponent();

	private:
		/**
		 * @brief 대기 중 컴포넌트 목록에 대해 남은 작업을 처리합니다.
		 */
		void FlushPendingComponents();

		/**
		 * @brief 컴포넌트 대기 중 removal 상태에 해당하는지 확인합니다.
		 * @param[in] newComponent 컴포넌트
		 * @return 지정한 컴포넌트의 제거 예약 여부
		 */
		[[nodiscard]] bool IsComponentPendingRemoval(const Component* newComponent) const noexcept;

		GameObject(const GameObject&) = delete;
		GameObject& operator=(const GameObject&) = delete;

		GameObject(GameObject&&) = delete;
		GameObject& operator=(GameObject&&) = delete;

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
		 * @brief 제거 대기 중 여부.
		 */
		bool isDestroyPending{ false };

		/**
		 * @brief 해당 객체가 소속된 장면.
		 */
		Scene* scene{ nullptr };

		/**
		 * @brief 이 객체가 소유하는 컴포넌트 목록.
		 */
		std::vector<std::unique_ptr<Component>> components;

		/**
		 * @brief 이 객체가 소유하는 add 컴포넌트 목록.
		 */
		std::vector<std::unique_ptr<Component>> addComponents;

		/**
		 * @brief 제거 컴포넌트 목록.
		 */
		std::vector<Component*> removeComponents;
	};

	template <class TComponent>
	inline TComponent* GameObject::AddComponent()
	{
		std::unique_ptr<TComponent> component{ std::make_unique<TComponent>() };
		component->owner = this;

		TComponent* componentPtr{ component.get() };
		addComponents.emplace_back(std::move(component));

		return componentPtr;
	}

	template <class TComponent>
	inline TComponent* GameObject::GetComponent()
	{
		for (const std::unique_ptr<Component>& component : components)
		{
			if (IsComponentPendingRemoval(component.get()))
			{
				continue;
			}

			if (TComponent* casted{ dynamic_cast<TComponent*>(component.get()) }; casted != nullptr)
			{
				return casted;
			}
		}

		for (const std::unique_ptr<Component>& component : addComponents)
		{
			if (TComponent* casted{ dynamic_cast<TComponent*>(component.get()) }; casted != nullptr)
			{
				return casted;
			}
		}

		assert(false && "Required component missing!");
		return nullptr;
	}

	template <class TComponent>
	inline const TComponent* GameObject::GetComponent() const
	{
		for (const std::unique_ptr<Component>& component : components)
		{
			if (IsComponentPendingRemoval(component.get()))
			{
				continue;
			}

			if (const TComponent* casted{ dynamic_cast<const TComponent*>(component.get()) }; casted != nullptr)
			{
				return casted;
			}
		}

		for (const std::unique_ptr<Component>& component : addComponents)
		{
			if (const TComponent* casted{ dynamic_cast<const TComponent*>(component.get()) }; casted != nullptr)
			{
				return casted;
			}
		}

		assert(false && "Required component missing!");
		return nullptr;
	}

	template <class TComponent>
	inline bool GameObject::TryGetComponent(TComponent** newComponent)
	{
		for (const std::unique_ptr<Component>& component : components)
		{
			if (IsComponentPendingRemoval(component.get()))
			{
				continue;
			}

			if (TComponent* casted{ dynamic_cast<TComponent*>(component.get()) }; casted != nullptr)
			{
				if (newComponent != nullptr)
				{
					*newComponent = casted;
				}
				return true;
			}
		}

		for (const std::unique_ptr<Component>& component : addComponents)
		{
			if (TComponent* casted{ dynamic_cast<TComponent*>(component.get()) }; casted != nullptr)
			{
				if (newComponent != nullptr)
				{
					*newComponent = casted;
				}
				return true;
			}
		}

		if (newComponent != nullptr)
		{
			*newComponent = nullptr;
		}
		return false;
	}

	template <class TComponent>
	inline bool GameObject::TryGetComponent(const TComponent** newComponent) const
	{
		for (const std::unique_ptr<Component>& component : components)
		{
			if (IsComponentPendingRemoval(component.get()))
			{
				continue;
			}

			if (const TComponent* casted{ dynamic_cast<const TComponent*>(component.get()) }; casted != nullptr)
			{
				if (newComponent != nullptr)
				{
					*newComponent = casted;
				}
				return true;
			}
		}

		for (const std::unique_ptr<Component>& component : addComponents)
		{
			if (const TComponent* casted{ dynamic_cast<const TComponent*>(component.get()) }; casted != nullptr)
			{
				if (newComponent != nullptr)
				{
					*newComponent = casted;
				}
				return true;
			}
		}

		if (newComponent != nullptr)
		{
			*newComponent = nullptr;
		}
		return false;
	}

	template <class TComponent>
	inline void GameObject::RemoveComponent()
	{
		std::erase_if(
			addComponents,
			[](const std::unique_ptr<Component>& component)
		{
			if (dynamic_cast<TComponent*>(component.get()) == nullptr)
			{
				return false;
			}

			component->Destroy();
			return true;
		});

		for (const std::unique_ptr<Component>& component : components)
		{
			if (dynamic_cast<TComponent*>(component.get()) == nullptr)
			{
				continue;
			}

			if (std::ranges::find(removeComponents, component.get()) == removeComponents.end())
			{
				removeComponents.emplace_back(component.get());
			}
		}
	}
}
