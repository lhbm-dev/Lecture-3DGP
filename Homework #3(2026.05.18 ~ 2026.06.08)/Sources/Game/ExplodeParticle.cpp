/**
 * @file
 * @brief 폭발 효과 파티클의 중력 가속 이동과 자동 소멸을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ExplodeParticle.hpp"

#include "Framework/Framework.hpp"

using namespace TUK;

void ExplodeParticle::SetVelocity(const Vector3D& newVelocity) noexcept
{
	velocity = newVelocity;
}

void ExplodeParticle::SetLifeTime(float newLifeTime) noexcept
{
	lifeTime = std::max(0.0f, newLifeTime);
}

void ExplodeParticle::SetGravity(float newGravity) noexcept
{
	gravity = newGravity;
}

void ExplodeParticle::OnUpdate()
{
	GameObject* owner{ GetOwner() };
	if (owner == nullptr)
	{
		return;
	}

	Transform* transform{ owner->GetComponent<Transform>() };
	if (transform == nullptr)
	{
		return;
	}

	const float deltaTime{ TimeSystem::GetInstance().GetDeltaTime() };
	velocity.y += gravity * deltaTime;
	transform->SetWorldPosition(transform->GetWorldPosition() + velocity * deltaTime);

	elapsedTime += deltaTime;
	if (elapsedTime >= lifeTime)
	{
		Scene* scene{ owner->GetScene() };
		if (scene != nullptr)
		{
			scene->Destroy(owner);
		}
	}
}
