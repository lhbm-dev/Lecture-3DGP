/**
 * @file
 * @brief 게임 객체의 컴포넌트 관리와 생명주기 갱신 전파를 정의합니다.
 */

#include "Precompiled.hpp"
#include "GameObject.hpp"

#include "Component.hpp"

namespace TUK
{
	const std::wstring& GameObject::GetName() const noexcept
	{
		return name;
	}

	void GameObject::SetName(const std::wstring& newName)
	{
		name = newName;
	}

	const std::wstring& GameObject::GetTag() const noexcept
	{
		return tag;
	}

	void GameObject::SetTag(const std::wstring& newTag)
	{
		tag = newTag;
	}

	bool GameObject::IsActive() const noexcept
	{
		return isActive;
	}

	void GameObject::SetActive(bool newIsActive)
	{
		if (isActive == newIsActive)
		{
			return;
		}

		isActive = newIsActive;

		for (const std::unique_ptr<Component>& component : components)
		{
			if (isActive)
			{
				component->Enable();
			}
			else
			{
				component->Disable();
			}
		}
	}

	bool GameObject::IsDestroyed() const noexcept
	{
		return isDestroyed;
	}

	void GameObject::Destroy()
	{
		if (isDestroyed)
		{
			return;
		}

		isDestroyed = true;

		for (const std::unique_ptr<Component>& component : components)
		{
			component->Destroy();
		}
	}

	Scene* GameObject::GetScene() const noexcept
	{
		return scene;
	}

	void GameObject::Update(float deltaTime)
	{
		if (!isActive)
		{
			return;
		}

		for (const std::unique_ptr<Component>& component : components)
		{
			component->Update(deltaTime);
		}

		for (const std::unique_ptr<Component>& component : components)
		{
			component->LateUpdate(deltaTime);
		}
	}

	void GameObject::FixedUpdate(float fixedDeltaTime)
	{
		if (!isActive)
		{
			return;
		}

		for (const std::unique_ptr<Component>& component : components)
		{
			component->FixedUpdate(fixedDeltaTime);
		}
	}

	void GameObject::Render()
	{
		if (!isActive)
		{
			return;
		}

		for (const std::unique_ptr<Component>& component : components)
		{
			component->Render();
		}
	}

	void GameObject::NotifyCollisionEnter(Collider* other)
	{
		if (isDestroyed)
		{
			return;
		}

		for (const std::unique_ptr<Component>& component : components)
		{
			component->CollisionEnter(other);
		}
	}

	void GameObject::NotifyCollisionStay(Collider* other)
	{
		if (isDestroyed)
		{
			return;
		}

		for (const std::unique_ptr<Component>& component : components)
		{
			component->CollisionStay(other);
		}
	}

	void GameObject::NotifyCollisionExit(Collider* other)
	{
		if (isDestroyed)
		{
			return;
		}

		for (const std::unique_ptr<Component>& component : components)
		{
			component->CollisionExit(other);
		}
	}
}
