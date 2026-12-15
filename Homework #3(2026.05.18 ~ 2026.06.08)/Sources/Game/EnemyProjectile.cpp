/**
 * @file
 * @brief 적 투사체의 전진 이동, 수명 만료 및 충돌 처리를 정의합니다.
 */

#include "Precompiled.hpp"
#include "EnemyProjectile.hpp"

#include "Framework/Framework.hpp"

using namespace TUK;

void EnemyProjectile::SetDirection(const Vector3D& newDirection) noexcept
{
	direction = newDirection.GetNormalized();
}

void EnemyProjectile::SetSpeed(float newSpeed) noexcept
{
	speed = std::max(0.0f, newSpeed);
}

void EnemyProjectile::SetLifeTime(float newLifeTime) noexcept
{
	lifeTime = std::max(0.0f, newLifeTime);
}

void EnemyProjectile::OnAwake()
{
	direction = direction.GetNormalized();
}

void EnemyProjectile::OnUpdate()
{
	GameObject* const owner{ GetOwner() };
	if (owner == nullptr)
	{
		return;
	}

	Transform* const transform{ owner->GetComponent<Transform>() };
	if (transform == nullptr)
	{
		return;
	}

	transform->SetWorldPosition(
		transform->GetWorldPosition() + direction * speed * TimeSystem::GetInstance().GetDeltaTime());

	if ((elapsedTime += TimeSystem::GetInstance().GetDeltaTime()) >= lifeTime)
	{
		if (Scene* const scene{ owner->GetScene() })
		{
			scene->Destroy(owner);
		}
	}
}

void EnemyProjectile::OnCollisionEnter(Collider* other)
{
	GameObject* const owner{ GetOwner() };
	if (owner == nullptr || other == nullptr || other->GetOwner() == nullptr)
	{
		return;
	}

	GameObject* const   otherOwner{ other->GetOwner() };
	const std::wstring& otherName{ otherOwner->GetName() };
	const std::wstring& otherTag{ otherOwner->GetTag() };

	const bool isWorldGeometry{ otherTag == L"Wall" || otherTag == L"Floor" || otherTag == L"Stair" ||
								otherName.find(L"Wall") != std::wstring::npos ||
								otherName.find(L"Floor") != std::wstring::npos ||
								otherName.find(L"Stair") != std::wstring::npos };

	if (isWorldGeometry || otherTag == L"Player")
	{
		if (Scene* const scene{ owner->GetScene() })
		{
			scene->Destroy(owner);
		}
	}
}
