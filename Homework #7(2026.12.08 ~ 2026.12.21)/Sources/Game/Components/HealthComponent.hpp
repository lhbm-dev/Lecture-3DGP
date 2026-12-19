/**
 * @file
 * @brief 액터의 체력 보관, 피해 적용 및 체력 변경·사망 이벤트 통지 인터페이스를 선언합니다.
 */

#pragma once

#include <algorithm>

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"

/**
 * @class HealthComponent
 * @brief 액터의 체력 보관, 피해 적용 및 체력 변경·사망 이벤트 통지 기능을 제공합니다.
 * @note 생성 시 한 번 초기화합니다. 사망하거나 체력 이벤트를 통지하는 동안에는 체력 변경 요청을 무시합니다.
 */
class HealthComponent final : public TUK::ComponentBase
{
public:
	using ComponentBase::ComponentBase;

	/**
	 * @brief 해당 컴포넌트가 제거될 때 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnDestroy([[maybe_unused]] TUK::SystemContext& context) override;

	/**
	 * @brief 현재 체력과 최대 체력을 한 번에 초기화합니다.
	 * @param[in] initialMaxHealth 양수인 초기 최대 체력
	 * @note 초기화가 끝난 뒤의 재호출은 무시합니다.
	 */
	void InitializeHealth(TUK::I32 initialMaxHealth) noexcept;

	/**
	 * @brief 현재 체력을 반환합니다.
	 * @return 현재 체력
	 */
	[[nodiscard]] TUK::I32 GetHealth() const noexcept;

	/**
	 * @brief 현재 체력을 설정하고 값이 바뀌면 변경 및 사망 이벤트를 통지합니다.
	 * @param[in] value 적용할 체력
	 */
	void SetHealth(TUK::I32 value) noexcept;

	/**
	 * @brief 최대 체력을 반환합니다.
	 * @return 최대 체력
	 */
	[[nodiscard]] TUK::I32 GetMaxHealth() const noexcept;

	/**
	 * @brief 최대 체력을 설정하고 현재 체력이 최대치를 넘지 않도록 보정합니다.
	 * @param[in] value 적용할 최대 체력
	 */
	void SetMaxHealth(TUK::I32 value) noexcept;

	/**
	 * @brief 남은 체력이 있는지 확인합니다.
	 * @return 현재 생존 여부
	 */
	[[nodiscard]] bool IsAlive() const noexcept;

	/**
	 * @brief 지정한 피해량을 현재 체력에서 뺍니다.
	 * @param[in] amount 차감할 피해량
	 */
	void TakeDamage(TUK::I32 amount = 1) noexcept;

	/**
	 * @brief 다음 한 번의 피해로 사망하는 체력 상한을 설정합니다.
	 * @param[in] value 치명상이 되는 현재 체력의 상한, 0이면 일반 피해 계산을 사용
	 * @note 양수로 설정하면 상한을 넘는 체력에서 받은 피해는 체력을 최소 1로 유지합니다.
	 */
	void SetFatalHitHealthThreshold(TUK::I32 value) noexcept;

	/**
	 * @brief 현재 체력을 즉시 0으로 만들고 사망 이벤트를 통지합니다.
	 */
	void Kill() noexcept;

	/**
	 * @brief 현재 체력 또는 최대 체력이 바뀔 때 호출되는 이벤트를 반환합니다.
	 * @return 현재 체력과 최대 체력을 전달하는 델리게이트
	 */
	[[nodiscard]] TUK::Delegate<TUK::I32, TUK::I32>& OnValueChanged() noexcept;

	/**
	 * @brief 구독자에게 현재 체력 상태를 전달한 뒤 변경 이벤트를 연결합니다.
	 * @param[in] listener 현재 체력과 최대 체력을 받을 콜백
	 * @return 변경 이벤트 구독 식별자
	 */
	[[nodiscard]] TUK::I32 SubscribeToValueChanged(const TUK::Action<TUK::I32, TUK::I32>& listener);

	/**
	 * @brief 체력이 양수에서 0으로 떨어졌을 때 1회 호출되는 이벤트를 반환합니다.
	 * @return 사망 통지 델리게이트
	 */
	[[nodiscard]] TUK::Delegate<>& OnDead() noexcept;

private:
	/**
	 * @brief 체력을 유효한 범위로 보정해 저장하고 변경과 사망을 통지합니다.
	 * @param[in] nextHealth 적용할 현재 체력
	 * @param[in] nextMaxHealth 적용할 최대 체력
	 */
	void ApplyHealth(TUK::I32 nextHealth, TUK::I32 nextMaxHealth) noexcept;

	/**
	 * @brief 액터의 현재 체력.
	 */
	TUK::I32 health = 0;

	/**
	 * @brief 액터의 최대 체력.
	 */
	TUK::I32 maxHealth = 0;

	/**
	 * @brief 최초 체력 설정 완료 여부.
	 */
	bool isInitialized = false;

	/**
	 * @brief 체력 변경 또는 사망 이벤트 통지 진행 여부.
	 */
	bool isNotifying = false;

	/**
	 * @brief 다음 피해로 사망하는 체력 상한. 0이면 일반 피해 계산을 사용합니다.
	 */
	TUK::I32 fatalHitHealthThreshold = 0;

	/**
	 * @brief 체력 값 변경 시 통지하는 이벤트.
	 */
	TUK::Delegate<TUK::I32, TUK::I32> onValueChanged;

	/**
	 * @brief 체력이 0이 되었을 때 통지하는 이벤트.
	 */
	TUK::Delegate<> onDead;
};

inline TUK::I32 HealthComponent::SubscribeToValueChanged(const TUK::Action<TUK::I32, TUK::I32>& listener)
{
	listener(health, maxHealth);
	return onValueChanged.AddListener(listener);
}

inline void HealthComponent::OnDestroy([[maybe_unused]] TUK::SystemContext& context)
{
	onValueChanged.Clear();
	onDead.Clear();
}

inline void HealthComponent::InitializeHealth(TUK::I32 initialMaxHealth) noexcept
{
	if (isInitialized)
	{
		return;
	}

	ASSERT_FMT(initialMaxHealth > 0, "초기 최대 체력은 양수여야 합니다.");

	isInitialized = true;
	ApplyHealth(initialMaxHealth, initialMaxHealth);
}

inline TUK::I32 HealthComponent::GetHealth() const noexcept
{
	return health;
}

inline void HealthComponent::SetHealth(TUK::I32 value) noexcept
{
	if (IsAlive())
	{
		ApplyHealth(value, maxHealth);
	}
}

inline TUK::I32 HealthComponent::GetMaxHealth() const noexcept
{
	return maxHealth;
}

inline void HealthComponent::SetMaxHealth(TUK::I32 value) noexcept
{
	if (IsAlive())
	{
		ApplyHealth(health, value);
	}
}

inline bool HealthComponent::IsAlive() const noexcept
{
	return health > 0;
}

inline void HealthComponent::TakeDamage(TUK::I32 amount) noexcept
{
	if (amount <= 0)
	{
		return;
	}

	const TUK::I32 nextHealth = health - amount;
	if (fatalHitHealthThreshold == 0)
	{
		SetHealth(nextHealth);
		return;
	}

	if (health <= fatalHitHealthThreshold)
	{
		Kill();
		return;
	}

	SetHealth(std::max(1, nextHealth));
}

inline void HealthComponent::SetFatalHitHealthThreshold(TUK::I32 value) noexcept
{
	fatalHitHealthThreshold = std::max(0, value);
}

inline void HealthComponent::Kill() noexcept
{
	SetHealth(0);
}

inline TUK::Delegate<TUK::I32, TUK::I32>& HealthComponent::OnValueChanged() noexcept
{
	return onValueChanged;
}

inline TUK::Delegate<>& HealthComponent::OnDead() noexcept
{
	return onDead;
}

inline void HealthComponent::ApplyHealth(TUK::I32 nextHealth, TUK::I32 nextMaxHealth) noexcept
{
	if (isNotifying)
	{
		return;
	}

	nextMaxHealth = std::max(0, nextMaxHealth);
	nextHealth = std::clamp(nextHealth, 0, nextMaxHealth);
	if (nextHealth == health && nextMaxHealth == maxHealth)
	{
		return;
	}

	const bool hasDied = IsAlive() && nextHealth == 0;
	health = nextHealth;
	maxHealth = nextMaxHealth;

	isNotifying = true;
	onValueChanged.Broadcast(health, maxHealth);
	if (hasDied)
	{
		onDead.Broadcast();
	}

	isNotifying = false;
}
