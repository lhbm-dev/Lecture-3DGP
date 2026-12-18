/**
 * @file
 * @brief 탐지 거리와 해제 거리를 기준으로 추적 대상 액터를 유지·갱신하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TargetTracker.hpp"

#ifdef _DEBUG
	#include <array>
	#include <cmath>
	#include <numbers>
#endif

#include "Framework/Actors.hpp"
#ifdef _DEBUG
	#include "Framework/Content.hpp"
#endif
#include "Framework/Core.hpp"
#ifdef _DEBUG
	#include "Framework/Graphics.hpp"
	#include "Framework/Math.hpp"

	#include "EnemyJetController.hpp"
	#include "EnemyTankController.hpp"
#endif

using namespace TUK;

void TargetTracker::OnUpdate([[maybe_unused]] SystemContext& context)
{
	const Actor*        owner = GetOwner();
	WorldBase*          world = GetWorld();
	const Vector3D<F32> position = GetTransform()->GetWorldPosition();

	target = GetTarget();
	if (target)
	{
		const F32 sqrDistance = (target->GetTransform()->GetWorldPosition() - position).GetSqrMagnitude();
		if (sqrDistance <= releaseRange * releaseRange)
		{
			return;
		}
	}

	target = nullptr;
	F32 closestDistance = detectionRange * detectionRange;
	for (Actor* candidate : world->GetActors())
	{
		const bool isValidCandidate = candidate != owner && !candidate->IsDestroyed() && candidate->IsEnabled() &&
									  candidate->CompareTag(targetTag);
		if (!isValidCandidate)
		{
			continue;
		}

		const F32 distance = (candidate->GetTransform()->GetWorldPosition() - position).GetSqrMagnitude();
		if (distance <= closestDistance)
		{
			closestDistance = distance;
			target = candidate;
		}
	}
}

Actor* TargetTracker::GetTarget() const noexcept
{
	if (!target || !IsEnabled() || target == GetOwner())
	{
		return nullptr;
	}

	for (const Actor* actor : GetWorld()->GetActors())
	{
		if (actor == target)
		{
			return !actor->IsDestroyed() && actor->IsEnabled() && actor->CompareTag(targetTag) ? target : nullptr;
		}
	}

	return nullptr;
}

#ifdef _DEBUG
void TargetTracker::OnDrawGizmos(SystemContext& context)
{
	if (!debugRangeEnabled && !debugAimLineEnabled)
	{
		return;
	}

	if (!debugRangeMaterial)
	{
		if (AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>())
		{
			debugRangeMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/DebugCollider.tukmat");
		}
	}

	if (!debugRangeMaterial)
	{
		return;
	}

	RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
	if (!renderSubsystem)
	{
		return;
	}

	GPUCommandBuffer&   commandBuffer = renderSubsystem->GetGPUCommandBuffer();
	const Vector3D<F32> center = GetTransform()->GetWorldPosition();
	const EnemyTankController* tank = GetComponent<EnemyTankController>();
	const EnemyJetController*  jet = GetComponent<EnemyJetController>();

	if (debugRangeEnabled)
	{
		const auto drawHorizontalRing = [&](F32 radius, const ColorRGBA<F32>& color)
		{
			if (radius <= 0.0f)
			{
				return;
			}

			constexpr U32                                SEGMENT_COUNT = 48;
			std::array<Vector3D<F32>, SEGMENT_COUNT * 2> vertices{};
			for (U32 segment = 0; segment < SEGMENT_COUNT; ++segment)
			{
				const F32 angle0 =
					2.0f * std::numbers::pi_v<F32> * static_cast<F32>(segment) / static_cast<F32>(SEGMENT_COUNT);
				const F32 angle1 =
					2.0f * std::numbers::pi_v<F32> * static_cast<F32>((segment + 1) % SEGMENT_COUNT) /
					static_cast<F32>(SEGMENT_COUNT);

				vertices[segment * 2] =
					center + Vector3D<F32>{ radius * std::cos(angle0), 0.0f, radius * std::sin(angle0) };
				vertices[segment * 2 + 1] =
					center + Vector3D<F32>{ radius * std::cos(angle1), 0.0f, radius * std::sin(angle1) };
			}

			MeshRenderer::DrawDebugLines(commandBuffer, debugRangeMaterial, color, vertices);
		};

		F32 attackRange = 0.0f;
		if (tank)
		{
			attackRange = tank->GetAttackRange();
		}
		else if (jet)
		{
			attackRange = jet->GetAttackRange();
		}

		const ColorRGBA<F32> ATTACK_COLOR{ 1.0f, 0.25f, 0.22f, 1.0f };
		const ColorRGBA<F32> DETECTION_COLOR{ 1.0f, 0.85f, 0.20f, 1.0f };
		const ColorRGBA<F32> RELEASE_COLOR{ 0.30f, 0.72f, 1.0f, 1.0f };

		drawHorizontalRing(attackRange, ATTACK_COLOR);
		drawHorizontalRing(detectionRange, DETECTION_COLOR);
		drawHorizontalRing(releaseRange, RELEASE_COLOR);
	}

	if (debugAimLineEnabled)
	{
		constexpr F32 AIM_RAY_LENGTH = 36.0f;
		Vector3D<F32> aimOrigin = center;
		Vector3D<F32> aimDirection = GetTransform()->GetForward().GetNormalized();
		if (tank)
		{
			tank->GetDebugAimRay(tank->GetMuzzleOffset(), aimOrigin, aimDirection);
		}

		const ColorRGBA<F32>              AIM_RAY_COLOR{ 1.0f, 0.55f, 0.12f, 1.0f };
		const std::array<Vector3D<F32>, 2> aimRay{ aimOrigin, aimOrigin + aimDirection * AIM_RAY_LENGTH };
		MeshRenderer::DrawDebugLines(commandBuffer, debugRangeMaterial, AIM_RAY_COLOR, aimRay);

		if (const Actor* lockedTarget = GetTarget())
		{
			const ColorRGBA<F32>              LOCK_LINE_COLOR{ 1.0f, 0.18f, 0.86f, 1.0f };
			const std::array<Vector3D<F32>, 2> lockLine{ aimOrigin, lockedTarget->GetTransform()->GetWorldPosition() };
			MeshRenderer::DrawDebugLines(commandBuffer, debugRangeMaterial, LOCK_LINE_COLOR, lockLine);
		}
	}
}
#endif
