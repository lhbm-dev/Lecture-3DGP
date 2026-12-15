/**
 * @file
 * @brief 게임 객체 컴포넌트의 기본 생명주기 훅과 소유자 접근을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Component.hpp"

#include "GameObject.hpp"

namespace TUK
{
	GameObject* Component::GetOwner() const noexcept
	{
		return owner;
	}

	void Component::SetOwner(GameObject* newOwner) noexcept
	{
		owner = newOwner;
	}

	bool Component::IsStarted() const noexcept
	{
		return isStarted;
	}

	bool Component::IsEnabled() const noexcept
	{
		return isEnabled;
	}

	bool Component::IsActive() const noexcept
	{
		return isEnabled && (owner != nullptr) && owner->IsActive();
	}

	void Component::SetEnabled(bool newIsEnabled)
	{
		if (isEnabled == newIsEnabled)
		{
			return;
		}

		isEnabled = newIsEnabled;

		if ((owner != nullptr) && owner->IsActive())
		{
			if (isEnabled)
			{
				Enable();
			}
			else
			{
				Disable();
			}
		}
	}

	void Component::Awake()
	{
		if (owner == nullptr || isDestroyed)
		{
			return;
		}

		OnAwake();
	}

	void Component::Enable()
	{
		if (owner == nullptr || isDestroyed)
		{
			return;
		}

		OnEnable();
	}

	void Component::Start()
	{
		if (owner == nullptr || isDestroyed)
		{
			return;
		}

		OnStart();
	}

	void Component::Update()
	{
		if (!isEnabled || owner == nullptr || isDestroyed)
		{
			return;
		}

		if (!isStarted)
		{
			Start();
			isStarted = true;
		}

		OnUpdate();
	}

	void Component::FixedUpdate()
	{
		if (!isEnabled || owner == nullptr || isDestroyed)
		{
			return;
		}

		OnFixedUpdate();
	}

	void Component::LateUpdate()
	{
		if (!isEnabled || owner == nullptr || isDestroyed)
		{
			return;
		}

		OnLateUpdate();
	}

	void Component::Render()
	{
		if (!isEnabled || owner == nullptr || isDestroyed)
		{
			return;
		}

		OnPreRender();
		OnRender();
		OnPostRender();
	}

	void Component::Disable()
	{
		if (owner == nullptr || isDestroyed)
		{
			return;
		}

		OnDisable();
	}

	void Component::Destroy()
	{
		if (owner == nullptr || isDestroyed)
		{
			return;
		}

		if (isEnabled)
		{
			OnDisable();
		}

		isDestroyed = true;
		OnDestroy();
		owner = nullptr;
		isEnabled = false;
	}

	void Component::CollisionEnter(Collider* other)
	{
		if (!isEnabled || owner == nullptr || isDestroyed)
		{
			return;
		}

		OnCollisionEnter(other);
	}

	void Component::CollisionStay(Collider* other)
	{
		if (!isEnabled || owner == nullptr || isDestroyed)
		{
			return;
		}

		OnCollisionStay(other);
	}

	void Component::CollisionExit(Collider* other)
	{
		if (!isEnabled || owner == nullptr || isDestroyed)
		{
			return;
		}

		OnCollisionExit(other);
	}
}
