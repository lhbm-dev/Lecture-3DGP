/**
 * @file
 * @brief 플레이어 투사체의 전진 이동, 수명 만료 및 충돌 처리를 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerProjectile.hpp"

#include "Framework/Framework.hpp"

#include "EnemyController.hpp"

using namespace TUK;

void PlayerProjectile::SetDirection(const Vector3D& newDirection) noexcept
{
	direction = newDirection.GetNormalized();
}

void PlayerProjectile::SetSpeed(float newSpeed) noexcept
{
	speed = std::max(0.0f, newSpeed);
}

void PlayerProjectile::SetLifeTime(float newLifeTime) noexcept
{
	lifeTime = std::max(0.0f, newLifeTime);
}

void PlayerProjectile::OnAwake()
{
	direction = direction.GetNormalized();
}

void PlayerProjectile::OnUpdate()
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

	const Vector3D currentPosition{ transform->GetWorldPosition() };
	transform->SetWorldPosition(currentPosition + direction * speed * TimeSystem::GetInstance().GetDeltaTime());

	if ((elapsedTime += TimeSystem::GetInstance().GetDeltaTime()) >= lifeTime)
	{
		Scene* scene{ owner->GetScene() };
		if (scene != nullptr)
		{
			scene->Destroy(owner);
		}
	}
}

void PlayerProjectile::OnCollisionEnter(Collider* other)
{
	GameObject* const owner{ GetOwner() };
	if (owner == nullptr || other == nullptr)
	{
		return;
	}

	GameObject* const otherOwner{ other->GetOwner() };
	if (otherOwner == nullptr)
	{
		return;
	}

	const std::wstring& otherName{ otherOwner->GetName() };
	const std::wstring& otherTag{ otherOwner->GetTag() };

	const bool isWorldGeometry{ otherTag == L"Wall" || otherTag == L"Floor" || otherTag == L"Stair" ||
								otherName.find(L"Wall") != std::wstring::npos ||
								otherName.find(L"Floor") != std::wstring::npos ||
								otherName.find(L"Stair") != std::wstring::npos };

	if (!isWorldGeometry && otherTag != L"Enemy")
	{
		return;
	}

	Scene* const scene{ owner->GetScene() };
	if (scene == nullptr)
	{
		return;
	}

	if (otherTag == L"Enemy")
	{
		if (EnemyController* const enemyController{ otherOwner->GetComponent<EnemyController>() };
			enemyController != nullptr)
		{
			enemyController->Die();
		}
		else
		{
			scene->Destroy(otherOwner);
		}
	}

	scene->Destroy(owner);
}
