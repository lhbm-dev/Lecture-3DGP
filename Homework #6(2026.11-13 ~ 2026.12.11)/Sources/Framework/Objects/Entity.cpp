/**
 * @file
 * @brief 월드 안에서 컴포넌트 소유, 계층 탐색 및 생명주기 갱신 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Entity.hpp"

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

#include "Transform.hpp"
#include "World.hpp"

namespace TUK
{
	Entity::~Entity() noexcept
	{
		DestroyAllComponents();
	}

	void Entity::Destroy() noexcept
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

	SystemContext& Entity::GetSystemContext() const noexcept
	{
		ASSERT_FMT(world, "Entity has no world.");

		return world->GetSystemContext();
	}

	void Component::Destroy() noexcept
	{
		if (GetOwner()->GetTransform() == this)
		{
			return;
		}

		isDestroyed = true;
	}

	const Transform* Component::GetTransform() const noexcept
	{
		return GetOwner()->GetTransform();
	}

	Transform* Component::GetTransform() noexcept
	{
		return GetOwner()->GetTransform();
	}

	const World* Component::GetWorld() const noexcept
	{
		return GetOwner()->GetWorld();
	}

	World* Component::GetWorld() noexcept
	{
		return GetOwner()->GetWorld();
	}

	bool Component::CompareTag(std::string_view value) const noexcept
	{
		return GetOwner()->CompareTag(value);
	}

	U8 Component::GetLayer() const noexcept
	{
		return GetOwner()->GetLayer();
	}

	SystemContext& Component::GetSystemContext() const noexcept
	{
		ASSERT_FMT(owner, "Component has no owner.");

		return owner->GetSystemContext();
	}

	void Entity::FixedUpdate()
	{
		UpdateComponents(&Component::OnFixedUpdate);
	}

	void Entity::Update()
	{
		UpdateComponents(&Component::OnUpdate);
	}

	void Entity::LateUpdate()
	{
		UpdateComponents(&Component::OnLateUpdate);
	}

	void Entity::PreRender(SystemContext& context)
	{
		RenderComponents(&Component::OnPreRender, context);
	}

	void Entity::Render(SystemContext& context)
	{
		RenderComponents(&Component::OnRender, context);
	}

	void Entity::PostRender(SystemContext& context)
	{
		RenderComponents(&Component::OnPostRender, context);
	}

#ifdef _DEBUG
	void Entity::DrawGizmos(SystemContext& context)
	{
		RenderComponents(&Component::OnDrawGizmos, context);
	}
#endif

	void Entity::UpdateComponents(ComponentCallback callback)
	{
		ASSERT_FMT(callback, "callback이 비어 있습니다.");
		ASSERT_FMT(world, "엔티티의 월드가 nullptr입니다.");

		if (!world->IsEntered() || isDestroyed)
		{
			return;
		}

		DestroyComponents();

		const USize count = components.size();
		for (USize index = 0; index < count && world->IsEntered() && isEnabled && !isDestroyed; ++index)
		{
			Component* component = components[index].get();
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

			(component->*callback)(GetSystemContext());
		}
	}

	void Entity::RenderComponents(ComponentCallback callback, SystemContext& context)
	{
		ASSERT_FMT(callback, "callback이 비어 있습니다.");

		const USize count = components.size();
		for (USize index = 0; index < count && world->IsEntered() && isEnabled && !isDestroyed; ++index)
		{
			Component* component = components[index].get();
			if (component->IsStarted() && component->IsEnabled() && !component->IsDestroyed())
			{
				(component->*callback)(context);
			}
		}
	}

	void Entity::DestroyComponents()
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

		std::vector<std::unique_ptr<Component>> destroyed;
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

	void Entity::DestroyAllComponents()
	{
		if (components.empty())
		{
			return;
		}

		isDestroyed = true;
		componentsByType.clear();
		std::vector<std::unique_ptr<Component>> removing = std::move(components);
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
