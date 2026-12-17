/**
 * @file
 * @brief 플레이어 기체의 체력 수리 동작을 정의합니다.
 */

#include "Precompiled.hpp"
#include "AutoRepairComponent.hpp"

#include <algorithm>

#include "HealthComponent.hpp"

using namespace TUK;

bool AutoRepairComponent::Repair(F64 deltaTime)
{
	HealthComponent* health = GetComponent<HealthComponent>();
	if (!health || !health->IsAlive())
	{
		return false;
	}

	const I32 currentHealth = health->GetHealth();
	const I32 missingHealth = health->GetMaxHealth() - currentHealth;
	if (missingHealth <= 0)
	{
		pendingHealth = 0.0;
		return false;
	}

	constexpr F64 HEALTH_PER_SECOND = 1.0;
	pendingHealth = std::min(pendingHealth + deltaTime * HEALTH_PER_SECOND, static_cast<F64>(missingHealth));
	const I32 recoveredHealth = static_cast<I32>(pendingHealth);
	if (recoveredHealth == 0)
	{
		return true;
	}

	pendingHealth -= recoveredHealth;
	health->SetHealth(currentHealth + recoveredHealth);
	return recoveredHealth < missingHealth;
}
