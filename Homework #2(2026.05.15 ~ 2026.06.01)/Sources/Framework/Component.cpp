/**
 * @file
 * @brief 게임 객체 컴포넌트의 기본 생명주기 훅과 충돌 이벤트 전달을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Component.hpp"

#include "GameObject.hpp"

namespace TUK
{
	Component::~Component()
	{
		Destroy();
	}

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
		OnAwake();
	}

	void Component::Enable()
	{
		OnEnable();
	}

	void Component::Start()
	{
		OnStart();
	}

	void Component::Update(float deltaTime)
	{
		if (!isEnabled)
		{
			return;
		}

		if (!isStarted)
		{
			Start();
			isStarted = true;
		}

		OnUpdate(deltaTime);
	}

	void Component::FixedUpdate(float fixedDeltaTime)
	{
		if (!isEnabled)
		{
			return;
		}

		OnFixedUpdate(fixedDeltaTime);
	}

	void Component::LateUpdate(float deltaTime)
	{
		if (!isEnabled)
		{
			return;
		}

		OnLateUpdate(deltaTime);
	}

	void Component::Render()
	{
		if (!isEnabled)
		{
			return;
		}

		OnPreRender();
		OnRender();
		OnPostRender();
	}

	void Component::Disable()
	{
		OnDisable();
	}

	void Component::Destroy()
	{
		if (owner == nullptr || isDestroyed)
		{
			return;
		}

		isDestroyed = true;

		if (isEnabled)
		{
			Disable();
		}

		OnDestroy();
		owner = nullptr;
		isEnabled = false;
	}

	void Component::CollisionEnter(Collider* other)
	{
		OnCollisionEnter(other);
	}

	void Component::CollisionStay(Collider* other)
	{
		OnCollisionStay(other);
	}

	void Component::CollisionExit(Collider* other)
	{
		OnCollisionExit(other);
	}
}
