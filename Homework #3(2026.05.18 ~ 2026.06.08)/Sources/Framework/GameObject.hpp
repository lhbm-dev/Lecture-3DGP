/**
 * @file
 * @brief 장면 객체의 컴포넌트 소유와 생명주기 관리를 담당하는 `GameObject` 클래스를 선언합니다.
 */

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
		 * @brief 활성화된 모든 컴포넌트의 일반 프레임 갱신을 실행하고 대기열을 반영합니다.
		 */
		void Update();

		/**
		 * @brief 활성화된 모든 컴포넌트의 후속 프레임 갱신(`LateUpdate`)을 실행합니다.
		 */
		void LateUpdate();

		/**
		 * @brief 활성화된 모든 컴포넌트의 고정 시간 간격 갱신(`FixedUpdate`)을 실행합니다.
		 */
		void FixedUpdate();

		/**
		 * @brief 활성화된 모든 컴포넌트의 렌더링을 실행합니다.
		 */
		void Render();

		/**
		 * @brief 해당 게임 오브젝트와 소유 컴포넌트들에 제거를 요청합니다.
		 */
		void Destroy();

		/**
		 * @brief 충돌 진입 이벤트를 소유 컴포넌트들에 전달합니다.
		 * @param[in,out] other 충돌한 상대 충돌체 포인터
		 */
		void NotifyCollisionEnter(Collider* other);

		/**
		 * @brief 충돌 유지 이벤트를 소유 컴포넌트들에 전달합니다.
		 * @param[in,out] other 충돌 중인 상대 충돌체 포인터
		 */
		void NotifyCollisionStay(Collider* other);

		/**
		 * @brief 충돌 이탈 이벤트를 소유 컴포넌트들에 전달합니다.
		 * @param[in,out] other 분리가 일어난 상대 충돌체 포인터
		 */
		void NotifyCollisionExit(Collider* other);

		/**
		 * @brief 해당 게임 오브젝트의 이름을 반환합니다.
		 * @return 해당 게임 오브젝트의 이름 상수 참조
		 */
		[[nodiscard]] const std::wstring& GetName() const noexcept;

		/**
		 * @brief 해당 게임 오브젝트의 이름을 설정합니다.
		 * @param[in] newName 설정할 새 이름
		 */
		void SetName(const std::wstring& newName);

		/**
		 * @brief 해당 게임 오브젝트에 설정된 태그를 반환합니다.
		 * @return 해당 게임 오브젝트의 태그 상수 참조
		 */
		[[nodiscard]] const std::wstring& GetTag() const noexcept;

		/**
		 * @brief 해당 게임 오브젝트의 태그를 설정합니다.
		 * @param[in] newTag 설정할 새 태그
		 */
		void SetTag(const std::wstring& newTag);

		/**
		 * @brief 해당 게임 오브젝트의 활성 상태를 확인합니다.
		 * @return 해당 게임 오브젝트의 활성화 여부
		 */
		[[nodiscard]] bool IsActive() const noexcept;

		/**
		 * @brief 해당 게임 오브젝트의 활성 상태를 설정하고 컴포넌트 활성/비활성 콜백을 호출합니다.
		 * @param[in] newIsActive 활성화하려면 참, 비활성화하려면 거짓
		 */
		void SetActive(bool newIsActive);

		/**
		 * @brief 해당 게임 오브젝트의 제거가 완료되었는지 확인합니다.
		 * @return 제거 완료 여부
		 */
		[[nodiscard]] bool IsDestroyed() const noexcept;

		/**
		 * @brief 다음 정리 단계에서 제거되도록 예약되었는지 확인합니다.
		 * @return 제거 예약 여부
		 */
		[[nodiscard]] bool IsDestroyPending() const noexcept;

		/**
		 * @brief 해당 게임 오브젝트가 소속된 장면 포인터를 반환합니다.
		 * @return 소속 장면 포인터
		 * @retval nullptr 장면에 소속되어 있지 않은 경우
		 */
		[[nodiscard]] Scene* GetScene() const noexcept;

		/**
		 * @brief 지정한 형식의 컴포넌트를 생성해 추가 대기열에 등록합니다.
		 * @tparam TComponent 생성해 부착할 컴포넌트 형식
		 * @return 생성된 컴포넌트의 비소유 포인터
		 */
		template <class TComponent>
		TComponent* AddComponent();

		/**
		 * @brief 제거 대기 중인 항목을 제외하고 지정한 형식의 컴포넌트를 조회합니다.
		 * @tparam TComponent 조회할 컴포넌트 형식
		 * @return 일치하는 컴포넌트의 비소유 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <class TComponent>
		TComponent* GetComponent();

		/**
		 * @brief 제거 대기 중인 항목을 제외하고 지정한 형식의 컴포넌트를 조회합니다.
		 * @tparam TComponent 조회할 컴포넌트 형식
		 * @return 일치하는 컴포넌트의 비소유 상수 포인터
		 * @retval nullptr 일치하는 컴포넌트가 없는 경우
		 */
		template <class TComponent>
		const TComponent* GetComponent() const;

		/**
		 * @brief 지정한 형식의 컴포넌트를 조회해 출력 포인터에 저장합니다.
		 * @tparam TComponent 조회할 컴포넌트 형식
		 * @param[out] newComponent 찾은 컴포넌트 포인터를 받을 포인터 주소
		 * @return 일치하는 컴포넌트를 찾아 저장했는지 여부
		 */
		template <class TComponent>
		bool TryGetComponent(TComponent** newComponent);

		/**
		 * @brief 지정한 형식의 상수 컴포넌트를 조회해 출력 포인터에 저장합니다.
		 * @tparam TComponent 조회할 컴포넌트 형식
		 * @param[out] newComponent 찾은 상수 컴포넌트 포인터를 받을 포인터 주소
		 * @return 일치하는 컴포넌트를 찾아 저장했는지 여부
		 */
		template <class TComponent>
		bool TryGetComponent(const TComponent** newComponent) const;

		/**
		 * @brief 지정한 형식의 컴포넌트를 제거 대기 목록에 등록합니다.
		 * @tparam TComponent 제거할 컴포넌트 형식
		 */
		template <class TComponent>
		void RemoveComponent();

	private:
		/**
		 * @brief 추가 및 제거 대기열에 쌓인 컴포넌트들을 실제 목록에 반영합니다.
		 */
		void FlushPendingComponents();

		/**
		 * @brief 지정한 컴포넌트가 제거 대기 목록에 포함되어 있는지 확인합니다.
		 * @param[in] newComponent 제거 예약 여부를 확인할 컴포넌트 포인터
		 * @return 제거 대기 목록 포함 여부
		 */
		[[nodiscard]] bool IsComponentPendingRemoval(const Component* newComponent) const noexcept;

		GameObject(const GameObject&) = delete;
		GameObject& operator=(const GameObject&) = delete;

		GameObject(GameObject&&) = delete;
		GameObject& operator=(GameObject&&) = delete;

		/**
		 * @brief 해당 게임 오브젝트의 이름.
		 */
		std::wstring name{ L"New GameObject" };

		/**
		 * @brief 해당 게임 오브젝트를 분류하거나 탐색하는 데 쓰는 태그.
		 */
		std::wstring tag{ L"Untagged" };

		/**
		 * @brief 활성화 여부.
		 */
		bool isActive{ true };

		/**
		 * @brief 제거가 완료되었는지 여부.
		 */
		bool isDestroyed{ false };

		/**
		 * @brief 다음 정리 단계에 제거할지 여부.
		 */
		bool isDestroyPending{ false };

		/**
		 * @brief 해당 게임 오브젝트가 소속된 장면 포인터.
		 */
		Scene* scene{ nullptr };

		/**
		 * @brief 해당 게임 오브젝트가 소유하는 컴포넌트 목록.
		 */
		std::vector<std::unique_ptr<Component>> components;

		/**
		 * @brief 다음 반영 단계에서 추가될 컴포넌트 대기 목록.
		 */
		std::vector<std::unique_ptr<Component>> addComponents;

		/**
		 * @brief 다음 반영 단계에서 제거될 컴포넌트 대기 목록.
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
