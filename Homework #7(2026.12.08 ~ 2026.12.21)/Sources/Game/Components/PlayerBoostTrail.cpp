/**
 * @file
 * @brief 플레이어의 부스트 이동 경로를 표시하는 리본 효과를 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerBoostTrail.hpp"

#include <utility>

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"

using namespace TUK;

void PlayerBoostTrail::OnStart(SystemContext&)
{
	const Vector3D<F32> OFFSET{ 0.0f, 0.9f, 0.0f };
	Actor* emitter = GetWorld()->Instantiate(OFFSET, Quaternion<F32>{}, GetTransform());
	emitter->SetName("Boost Trail");

	trail = emitter->AddComponent<TrailRenderer>();
	trail->SetEmitting(false);
	trail->SetTime(0.32f);
	trail->SetMinVertexDistance(0.45f);
	trail->SetStartWidth(1.35f);
	trail->SetStartColor(ColorRGBA<F32>{ 0.45f, 0.75f, 1.0f, 0.72f });
	trail->SetEndColor(ColorRGBA<F32>{ 0.18f, 0.43f, 1.0f, 0.0f });
}

void PlayerBoostTrail::OnLateUpdate(SystemContext&)
{
	trail->SetEmitting(std::exchange(movedWithBoost, false));
}

void PlayerBoostTrail::OnDisable(SystemContext&)
{
	movedWithBoost = false;
	if (trail && !GetOwner()->IsDestroyed())
	{
		trail->SetEmitting(false);
	}
}

void PlayerBoostTrail::NotifyBoostMovement() noexcept
{
	movedWithBoost = true;
}
