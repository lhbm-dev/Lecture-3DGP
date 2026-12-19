/**
 * @file
 * @brief 손상된 전투 액터에서 주기적으로 연기를 방출하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "DamageSmokeEmitter.hpp"

#include <algorithm>
#include <vector>

#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Utilities.hpp"

#include "HealthComponent.hpp"

using namespace TUK;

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
	constexpr I32 LIGHT_SMOKE_PERCENT = 15;
	constexpr I32 HEAVY_SMOKE_PERCENT = 5;
	constexpr F32 LIGHT_MAX_INTERVAL = 0.44f;
	constexpr F32 LIGHT_MIN_INTERVAL = 0.26f;
	constexpr F32 HEAVY_EMISSION_INTERVAL = 0.22f;

	const HealthComponent* health = GetComponent<HealthComponent>();
	if (!health || !health->IsAlive())
	{
		emissionProgress = 1.0f;
		return;
	}

	const I64 SCALED_HEALTH = static_cast<I64>(health->GetHealth()) * 100;
	const I64 MAX_HEALTH    = health->GetMaxHealth();
	if (SCALED_HEALTH > MAX_HEALTH * LIGHT_SMOKE_PERCENT)
	{
		emissionProgress = 1.0f;
		return;
	}

	const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
	if (!time || time->GetDeltaTime() <= 0.0f)
	{
		return;
	}

	const bool IS_HEAVY          = SCALED_HEALTH <= MAX_HEALTH * HEAVY_SMOKE_PERCENT;
	F32        emissionInterval = HEAVY_EMISSION_INTERVAL;

	if (!IS_HEAVY)
	{
		const F32 HEALTH_PERCENT = static_cast<F32>(SCALED_HEALTH) / static_cast<F32>(MAX_HEALTH);
		const F32 RATIO          = (HEALTH_PERCENT - HEAVY_SMOKE_PERCENT) / (LIGHT_SMOKE_PERCENT - HEAVY_SMOKE_PERCENT);
		emissionInterval = LIGHT_MIN_INTERVAL + (LIGHT_MAX_INTERVAL - LIGHT_MIN_INTERVAL) * RATIO;
	}

	emissionProgress += time->GetDeltaTime() / emissionInterval;
	if (emissionProgress < 1.0f)
	{
		return;
	}

	const Transform*           transform = GetTransform();
	const F32                  scaleFactor = std::clamp(transform->GetWorldScale().GetY(), 1.0f, 1.5f);
	const SmokeEffectPreset    preset = IS_HEAVY ? SmokeEffectPreset::DAMAGE_HEAVY : SmokeEffectPreset::DAMAGE_LIGHT;
	std::vector<Vector3D<F32>> emitPositions;
	const auto hierarchy = GetOwner()->GetComponentsInChildren<Transform>(true);
	emitPositions.reserve(hierarchy.size());

	for (const Transform* part : hierarchy)
	{
		if (part != transform && part->GetOwner()->GetName() == "Exhaust")
		{
			emitPositions.push_back(part->GetWorldPosition());
		}
	}

	if (!emitPositions.empty())
	{
		Vector3D<F32> emitPosition = emitPositions[exhaustIndex % emitPositions.size()];
		++exhaustIndex;

		if (IS_HEAVY)
		{
			const F32 SPREAD = 0.35f * scaleFactor;
			emitPosition += Vector3D<F32>{
				static_cast<F32>(Random::Random() * 2.0 - 1.0) * SPREAD,
				0.0f,
				static_cast<F32>(Random::Random() * 2.0 - 1.0) * SPREAD };
		}

		EmitSmokeAt(emitPosition, preset, scaleFactor);

		emissionProgress = 0.0f;
		return;
	}

	Vector3D<F32> localPosition{ 0.0f, 1.0f, -0.5f };
	Vector3D<F32> localSpread{ 0.4f, 0.0f, 0.3f };

	if (const MeshRenderer* meshRenderer = GetComponent<MeshRenderer>(); meshRenderer && meshRenderer->GetMesh())
	{
		const MeshAsset*    mesh = meshRenderer->GetMesh();
		const Vector3D<F32> center = mesh->GetBoundsCenter();
		const Vector3D<F32> extents = mesh->GetBoundsExtents();
		const F32           topY = center.GetY() + extents.GetY();
		const F32           rearZ = center.GetZ() - extents.GetZ();
		localPosition = Vector3D<F32>{ center.GetX(), topY + 0.05f, rearZ * 0.72f };
		localSpread = Vector3D<F32>{ extents.GetX() * 0.45f, 0.0f, extents.GetZ() * 0.20f };
	}
	else if (const BoxCollider* collider = GetComponent<BoxCollider>())
	{
		const Vector3D<F32> size = collider->GetSize();
		localPosition = collider->GetCenter() + Vector3D<F32>{ 0.0f, size.GetY() * 0.35f, -size.GetZ() * 0.35f };
		localSpread = Vector3D<F32>{ size.GetX() * 0.225f, 0.0f, size.GetZ() * 0.10f };
	}

	localPosition += Vector3D<F32>{
		static_cast<F32>(Random::Random() * 2.0 - 1.0) * localSpread.GetX(),
		0.0f,
		static_cast<F32>(Random::Random() * 2.0 - 1.0) * localSpread.GetZ() };
	const Vector3D<F32> POSITION = transform->TransformPoint(localPosition);
	EmitSmokeAt(POSITION, preset, scaleFactor);
	emissionProgress = 0.0f;
}
