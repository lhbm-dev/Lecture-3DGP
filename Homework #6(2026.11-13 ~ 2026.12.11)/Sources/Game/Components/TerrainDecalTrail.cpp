/**
 * @file
 * @brief 전차의 이동 경로를 따라 지형 데칼 궤도 자국을 누적하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TerrainDecalTrail.hpp"

#include "Framework/Content.hpp"
#include "Framework/Graphics.hpp"

#include "TankControllerBase.hpp"

using namespace TUK;

void TerrainDecalTrail::OnStart(SystemContext& context)
{
	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	decalTexture = assets->LoadAsset<TextureAsset>("Content/Textures/RetroTankTreadMark.dds");
}

void TerrainDecalTrail::OnLateUpdate([[maybe_unused]] SystemContext& context)
{
	if (!decalTexture)
	{
		return;
	}

	WorldBase*      world = GetWorld();
	Actor*          terrainActor = world ? world->FindActorByTag("Terrain") : nullptr;
	DecalProjector* decals = terrainActor ? terrainActor->GetComponent<DecalProjector>() : nullptr;
	if (!decals || !terrainActor->IsEnabled() || !decals->IsEnabled() || decals->IsDestroyed())
	{
		tracks = {};
		return;
	}

	const TankControllerBase* controller = FindTrackController();
	if (!controller)
	{
		tracks = {};
		return;
	}

	const Transform*    transform = GetTransform();
	const Vector3D<F32> position = transform->GetWorldPosition();
	Vector3D<F32>       forward = transform->GetWorldRotation() * Vector3D<F32>::GetForward();
	forward.SetY(0.0f);
	const Vector3D<F32> right = Vector3D<F32>::Cross(Vector3D<F32>::GetUp(), forward).GetNormalized();

	for (USize side = 0; side < tracks.size(); ++side)
	{
		const TankControllerBase::TreadFootprint footprint = controller->GetTreadFootprint(side);
		if (footprint.width <= 0.01f)
		{
			continue;
		}

		const Vector3D<F32> contact = position + right * footprint.lateralOffset;
		UpdateTrack(tracks[side], contact, footprint.width, *decals);
	}
}

const TankControllerBase* TerrainDecalTrail::FindTrackController() const noexcept
{
	for (const ComponentBase* component : GetOwner()->GetComponents())
	{
		const auto* controller = dynamic_cast<const TankControllerBase*>(component);
		if (controller && controller->IsEnabled() && !controller->IsDestroyed())
		{
			return controller;
		}
	}

	return nullptr;
}

void TerrainDecalTrail::OnDisable([[maybe_unused]] SystemContext& context)
{
	tracks = {};
}

void TerrainDecalTrail::UpdateTrack(
	TrailTrack&          track,
	const Vector3D<F32>& contact,
	F32                  width,
	DecalProjector&      decals) const
{
	constexpr F32 LENGTH_TO_WIDTH = 2.0f;
	constexpr F32 SPACING_FACTOR = 0.9f;
	const F32     length = width * LENGTH_TO_WIDTH;
	const F32     spacing = length * SPACING_FACTOR;
	if (!track.previousContact)
	{
		track.previousContact = contact;
		track.distanceToNext = spacing * 0.5f;
		return;
	}

	const Vector3D<F32> start = *track.previousContact;
	Vector3D<F32>       delta = contact - start;
	delta.SetY(0.0f);
	const F32 distance = delta.GetLength();
	if (distance < 0.0001f)
	{
		return;
	}

	const Vector3D<F32> direction = delta / distance;
	for (; track.distanceToNext <= distance; track.distanceToNext += spacing)
	{
		decals.Project(decalTexture, start + direction * track.distanceToNext, direction, width, length);
	}

	track.distanceToNext -= distance;
	track.previousContact = contact;
}
