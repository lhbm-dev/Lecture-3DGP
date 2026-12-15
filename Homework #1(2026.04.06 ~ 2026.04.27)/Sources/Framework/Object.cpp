/**
 * @file
 * @brief 게임 객체의 컴포넌트 갱신·렌더링 및 수명 관리를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Object.hpp"

#include "Scene.hpp"

namespace TUK
{
	Object::~Object()
	{
		for (auto& [typeIndex, component] : components)
		{
			(void)typeIndex;
			if (component)
			{
				component->Detach();
			}
		}
	}

	Transform* Object::GetTransform()
	{
		return transform;
	}

	const Transform* Object::GetTransform() const
	{
		return transform;
	}

	Scene* Object::GetCurrentScene() const
	{
		return currentScene;
	}

	void Object::SetCurrentScene(Scene* scene)
	{
		currentScene = scene;
	}

	void Object::Update()
	{
		for (const std::unique_ptr<Component>& component : components | std::views::values)
		{
			if (component->IsEnabled())
			{
				component->Update();
			}
		}
	}

	void Object::Render()
	{
		for (const std::unique_ptr<Component>& component : components | std::views::values)
		{
			if (component->IsEnabled())
			{
				component->Render();
			}
		}
	}

	const std::string& Object::GetName() const
	{
		return name;
	}

	void Object::SetName(const std::string& newName)
	{
		name = newName;
	}

	const std::string& Object::GetTag() const
	{
		return tag;
	}

	void Object::SetTag(const std::string& newTag)
	{
		tag = newTag;
	}

	bool Object::IsActive() const
	{
		return isActive;
	}

	void Object::SetActive(bool active)
	{
		isActive = active;
	}

	bool Object::IsDestroyed() const
	{
		return isDestroyed;
	}

	void Object::Destroy()
	{
		isDestroyed = true;
		isActive = false;
	}
}
