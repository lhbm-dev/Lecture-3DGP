/**
 * @file
 * @brief 지형 메시, 머티리얼, 충돌체와 데칼 투영기를 OnStart에서 초기화하는 파생 액터 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TerrainActor.hpp"

#include <utility>

#include "Framework/Physics.hpp"

#include "../Components/BuildingCollisionResolver.hpp"

using namespace TUK;

void TerrainActor::OnStart(SystemContext& context)
{
	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	SetTag("Terrain");
	SetLayer(BuildingCollisionResolver::TERRAIN_LAYER);

	Terrain* terrain = GetTerrain();
	if (!terrain->IsValid())
	{
		if (!terrainAsset && !terrainPath.empty())
		{
			terrainAsset = assets->LoadAsset<TerrainAsset>(terrainPath);
		}

		terrain->SetTerrain(terrainAsset);
	}

	ASSERT_FMT(terrain->IsValid(), "지형 에셋을 불러오지 못했습니다.");

	if (!materialPath.empty())
	{
		const MaterialAsset* material = assets->LoadAsset<MaterialAsset>(materialPath);
		ASSERT_FMT(material, "지형 머티리얼을 불러오지 못했습니다.");

		GetMeshRenderer()->SetMaterial(material);
	}

	if (colliderEnabled)
	{
		if (!GetComponent<TerrainCollider>())
		{
			AddComponent<TerrainCollider>();
		}

		if (!GetComponent<DecalProjector>() && !decalMaterialPath.empty())
		{
			if (const MaterialAsset* decalMaterial = assets->LoadAsset<MaterialAsset>(decalMaterialPath))
			{
				DecalProjector* decals = AddComponent<DecalProjector>();
				decals->SetMaterial(decalMaterial);
			}
		}
	}
}

Terrain* TerrainActor::GetTerrain()
{
	if (Terrain* existing = GetComponent<Terrain>())
	{
		return existing;
	}

	return AddComponent<Terrain>();
}

MeshRenderer* TerrainActor::GetMeshRenderer()
{
	if (MeshRenderer* existing = GetComponent<MeshRenderer>())
	{
		return existing;
	}

	return AddComponent<MeshRenderer>();
}

void TerrainActor::SetTerrainAsset(const TerrainAsset* value) noexcept
{
	terrainAsset = value;
	GetTerrain()->SetTerrain(value);
}

void TerrainActor::SetTerrainPath(std::filesystem::path path)
{
	terrainPath = std::move(path);
}

void TerrainActor::SetMaterialPath(std::filesystem::path path)
{
	materialPath = std::move(path);
}

void TerrainActor::SetDecalMaterialPath(std::filesystem::path path)
{
	decalMaterialPath = std::move(path);
}

void TerrainActor::SetColliderEnabled(bool value) noexcept
{
	colliderEnabled = value;
}
