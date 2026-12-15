/**
 * @file
 * @brief 객체 컴포넌트의 연결·갱신·렌더링 및 제거 생명주기 처리를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Component.hpp"

#include "Object.hpp"

namespace TUK
{
	bool Component::IsAttached() const
	{
		return owner != nullptr;
	}

	bool Component::IsEnabled() const
	{
		return isEnabled;
	}

	void Component::SetEnabled(bool enabled)
	{
		isEnabled = enabled;
	}

	bool Component::IsDestroyed() const
	{
		return isDestroyed;
	}

	void Component::Destroy()
	{
		isDestroyed = true;
	}

	Object* Component::GetOwner() const
	{
		return owner;
	}

	Transform* Component::GetTransform() const
	{
		return owner ? owner->GetTransform() : nullptr;
	}

	void Component::Attach(Object* newOwner)
	{
		if (owner == newOwner)
		{
			return;
		}

		if (owner)
		{
			Detach();
		}

		owner = newOwner;
		if (owner)
		{
			OnAttach();
		}
	}

	void Component::Update()
	{
		OnUpdate();
		OnLateUpdate();
	}

	void Component::Render()
	{
		OnPreRender();
		OnRender();
	}

	void Component::Detach()
	{
		if (!owner)
		{
			return;
		}

		OnDetach();
		owner = nullptr;
	}
}
