/**
 * @file
 * @brief 손상된 전투 액터에서 주기적으로 연기를 방출하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "DamageSmokeEmitter.hpp"

#include <algorithm>

#include "Framework/Content.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"

#include "HealthComponent.hpp"

using namespace TUK;

void DamageSmokeEmitter::CollectDescendantPositionsByName(
	const Transform*            root,
	std::string_view            targetName,
	std::vector<Vector3D<F32>>& outPositions) const
{
	if (!root)
	{
		return;
	}

	for (const Transform* child : root->GetChildren())
	{
		if (!child)
		{
			continue;
		}

		if (child->GetOwner()->GetName() == targetName)
		{
			outPositions.push_back(child->GetWorldPosition());
		}

		CollectDescendantPositionsByName(child, targetName, outPositions);
	}
}

void DamageSmokeEmitter::EmitSmokeAt(const Vector3D<F32>& position, SmokeEffectPreset preset, F32 scaleFactor)
{
	WorldBase* world = GetWorld();
	if (!world)
	{
		return;
	}

	ParticleEffectActor* smoke = world->Instantiate<ParticleEffectActor>();
	smoke->GetTransform()->SetLocalPosition(position);
	smoke->SetSmokePreset(preset);
	smoke->SetLaunchDirection(Vector3D<F32>::GetUp());
	smoke->SetScaleFactor(scaleFactor);
}

void DamageSmokeEmitter::OnLateUpdate(SystemContext& context)
{
	constexpr I32 LIGHT_SMOKE_HEALTH = 15;
	constexpr I32 HEAVY_SMOKE_HEALTH = 5;
	constexpr F32 LIGHT_MAX_INTERVAL = 0.44f;
	constexpr F32 LIGHT_MIN_INTERVAL = 0.26f;
	constexpr F32 HEAVY_EMISSION_INTERVAL = 0.11f;

	const HealthComponent* health = GetComponent<HealthComponent>();
	const bool             shouldEmit =
		health && health->IsAlive() && health->GetHealth() < health->GetMaxHealth() &&
		health->GetHealth() <= LIGHT_SMOKE_HEALTH;
	if (!shouldEmit)
	{
		emissionProgress = 1.0f;
		return;
	}

	const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
	if (!time || time->GetDeltaTime() <= 0.0f)
	{
		return;
	}

	const I32  currentHealth = health->GetHealth();
	const bool isHeavy = currentHealth <= HEAVY_SMOKE_HEALTH;
	F32        emissionInterval = HEAVY_EMISSION_INTERVAL;
	if (!isHeavy)
	{
		const F32 lightRange = static_cast<F32>(LIGHT_SMOKE_HEALTH - HEAVY_SMOKE_HEALTH);
		const F32 ratio = std::clamp(static_cast<F32>(currentHealth - HEAVY_SMOKE_HEALTH) / lightRange, 0.0f, 1.0f);
		emissionInterval = LIGHT_MIN_INTERVAL + (LIGHT_MAX_INTERVAL - LIGHT_MIN_INTERVAL) * ratio;
	}

	emissionProgress += time->GetDeltaTime() / emissionInterval;
	if (emissionProgress < 1.0f)
	{
		return;
	}

	const Transform*           transform = GetTransform();
	const F32                  scaleFactor = std::clamp(transform->GetWorldScale().GetY(), 1.0f, 1.5f);
	const SmokeEffectPreset    preset = isHeavy ? SmokeEffectPreset::DAMAGE_HEAVY : SmokeEffectPreset::DAMAGE_LIGHT;
	std::vector<Vector3D<F32>> emitPositions;
	CollectDescendantPositionsByName(transform, "Exhaust", emitPositions);

	if (!emitPositions.empty())
	{
		if (isHeavy)
		{
			for (const Vector3D<F32>& emitPosition : emitPositions)
			{
				EmitSmokeAt(emitPosition, preset, scaleFactor);
			}
		}
		else
		{
			const Vector3D<F32>& emitPosition = emitPositions[exhaustIndex % emitPositions.size()];
			++exhaustIndex;
			EmitSmokeAt(emitPosition, preset, scaleFactor);
		}

		emissionProgress = 0.0f;
		return;
	}

	Vector3D<F32> localPosition{ 0.0f, 1.0f, -0.5f };
	if (const MeshRenderer* meshRenderer = GetComponent<MeshRenderer>(); meshRenderer && meshRenderer->GetMesh())
	{
		const MeshAsset*    mesh = meshRenderer->GetMesh();
		const Vector3D<F32> center = mesh->GetBoundsCenter();
		const Vector3D<F32> extents = mesh->GetBoundsExtents();
		const F32           topY = center.GetY() + extents.GetY();
		const F32           rearZ = center.GetZ() - extents.GetZ();
		localPosition = Vector3D<F32>{ center.GetX(), topY + 0.05f, rearZ * 0.72f };
	}
	else if (const BoxCollider* collider = GetComponent<BoxCollider>())
	{
		const Vector3D<F32> size = collider->GetSize();
		localPosition = collider->GetCenter() + Vector3D<F32>{ 0.0f, size.GetY() * 0.35f, -size.GetZ() * 0.35f };
	}

	const Vector3D<F32> position = transform->TransformPoint(localPosition);
	EmitSmokeAt(position, preset, scaleFactor);
	emissionProgress = 0.0f;
}
