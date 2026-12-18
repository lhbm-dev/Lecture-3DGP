/**
 * @file
 * @brief 월드 안에서 컴포넌트 소유, 계층 탐색 및 생명주기 갱신 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Actor.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

#include "Transform.hpp"
#include "WorldBase.hpp"

namespace TUK
{
	Actor::~Actor() noexcept
	{
		DestroyAllComponents();
	}

	void Actor::Destroy() noexcept
	{
		if (isDestroyed)
		{
			return;
		}

		isDestroyed = true;
		if (transform)
		{
			for (Transform* child : transform->GetChildren())
			{
				child->GetOwner()->Destroy();
			}
		}
	}

	SystemContext& Actor::GetSystemContext() const noexcept
	{
		ASSERT_FMT(world, "Actor has no world.");

		return world->GetSystemContext();
	}

	void ComponentBase::Destroy() noexcept
	{
		if (GetOwner()->GetTransform() == this)
		{
			return;
		}

		isDestroyed = true;
	}

	const Transform* ComponentBase::GetTransform() const noexcept
	{
		return GetOwner()->GetTransform();
	}

	Transform* ComponentBase::GetTransform() noexcept
	{
		return GetOwner()->GetTransform();
	}

	const WorldBase* ComponentBase::GetWorld() const noexcept
	{
		return GetOwner()->GetWorld();
	}

	WorldBase* ComponentBase::GetWorld() noexcept
	{
		return GetOwner()->GetWorld();
	}

	bool ComponentBase::CompareTag(std::string_view value) const noexcept
	{
		return GetOwner()->CompareTag(value);
	}

	U8 ComponentBase::GetLayer() const noexcept
	{
		return GetOwner()->GetLayer();
	}

	SystemContext& ComponentBase::GetSystemContext() const noexcept
	{
		ASSERT_FMT(owner, "ComponentBase has no owner.");

		return owner->GetSystemContext();
	}

	void Actor::FixedUpdate()
	{
		RunUpdatePhase(&Actor::OnFixedUpdate, &ComponentBase::OnFixedUpdate);
	}

	void Actor::Update()
	{
		RunUpdatePhase(&Actor::OnUpdate, &ComponentBase::OnUpdate);
	}

	void Actor::LateUpdate()
	{
		RunUpdatePhase(&Actor::OnLateUpdate, &ComponentBase::OnLateUpdate);
	}

	void Actor::PreRender(SystemContext& context)
	{
		RenderComponents(&ComponentBase::OnPreRender, context);
	}

	void Actor::Render(SystemContext& context)
	{
		RenderComponents(&ComponentBase::OnRender, context);
	}

	void Actor::PostRender(SystemContext& context)
	{
		RenderComponents(&ComponentBase::OnPostRender, context);
	}

#ifdef _DEBUG
	void Actor::DrawGizmos(SystemContext& context)
	{
		RenderComponents(&ComponentBase::OnDrawGizmos, context);
	}
#endif

	void Actor::OnStart(SystemContext&)
	{
	}

	void Actor::OnFixedUpdate(SystemContext&)
	{
	}

	void Actor::OnUpdate(SystemContext&)
	{
	}

	void Actor::OnLateUpdate(SystemContext&)
	{
	}

	void Actor::OnDestroy(SystemContext&)
	{
	}

	void Actor::RunUpdatePhase(ActorCallback actorCallback, ComponentCallback componentCallback)
	{
		ASSERT_FMT(actorCallback, "액터 갱신 콜백이 nullptr입니다.");
		ASSERT_FMT(componentCallback, "컴포넌트 갱신 콜백이 nullptr입니다.");
		ASSERT_FMT(world, "액터의 월드가 nullptr입니다.");

		if (!world->IsEntered() || isDestroyed)
		{
			return;
		}

		DestroyComponents();
		if (!world->IsEntered() || !isEnabled || isDestroyed)
		{
			return;
		}

		SystemContext& context = GetSystemContext();

		if (!isStarted)
		{
			isStarted = true;
			OnStart(context);
			if (!world->IsEntered() || !isEnabled || isDestroyed)
			{
				return;
			}
		}

		(this->*actorCallback)(context);

		const USize count = components.size();
		for (USize index = 0; index < count && world->IsEntered() && isEnabled && !isDestroyed; ++index)
		{
			ComponentBase* component = components[index].get();
			if (!component->IsEnabled() || component->IsDestroyed())
			{
				continue;
			}

			if (!component->IsStarted())
			{
				component->SetStarted(true);
				component->OnStart(GetSystemContext());
				if (!world->IsEntered() || !isEnabled || isDestroyed || !component->IsEnabled() ||
					component->IsDestroyed())
				{
					continue;
				}
			}

			(component->*componentCallback)(GetSystemContext());
		}
	}

	void Actor::RenderComponents(ComponentCallback callback, SystemContext& context)
	{
		ASSERT_FMT(callback, "callback이 비어 있습니다.");

		const USize count = components.size();
		for (USize index = 0; index < count && world->IsEntered() && isEnabled && !isDestroyed; ++index)
		{
			ComponentBase* component = components[index].get();
			if (component->IsStarted() && component->IsEnabled() && !component->IsDestroyed())
			{
				(component->*callback)(context);
			}
		}
	}

	void Actor::DestroyComponents()
	{
		const auto destroyedCount = std::ranges::count_if(
			components,
			[](const auto& component)
			{
				return component->IsDestroyed();
			});
		if (destroyedCount == 0)
		{
			return;
		}

		std::vector<std::unique_ptr<ComponentBase>> destroyed;
		destroyed.reserve(static_cast<USize>(destroyedCount));
		std::erase_if(
			componentsByType,
			[](const auto& entry)
			{
				return entry.second->IsDestroyed();
			});

		USize remainingCount = 0;
		for (USize index = 0; index < components.size(); ++index)
		{
			if (components[index]->IsDestroyed())
			{
				destroyed.push_back(std::move(components[index]));
			}
			else
			{
				if (remainingCount != index)
				{
					components[remainingCount] = std::move(components[index]);
				}

				++remainingCount;
			}
		}

		components.resize(remainingCount);

		for (const auto& component : components)
		{
			componentsByType[std::type_index(typeid(*component))] = component.get();
		}

		for (const auto& component : destroyed)
		{
			if (component->IsEnabled())
			{
				component->OnDisable(GetSystemContext());
			}

			component->OnDestroy(GetSystemContext());
		}
	}

	void Actor::DestroyAllComponents()
	{
		if (components.empty())
		{
			return;
		}

		isDestroyed = true;
		componentsByType.clear();
		std::vector<std::unique_ptr<ComponentBase>> removing = std::move(components);
		components.clear();

		for (const auto& component : removing | std::views::reverse)
		{
			const bool wasEnabled = component->IsEnabled();
			if (component.get() != transform)
			{
				component->Destroy();
			}

			if (wasEnabled)
			{
				component->OnDisable(GetSystemContext());
			}

			component->OnDestroy(GetSystemContext());
		}

		transform = nullptr;
	}
}
