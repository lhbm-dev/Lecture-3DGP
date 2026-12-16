/**
 * @file
 * @brief 전투 컴포넌트 구성 알림과 공용 투사체 에셋 조회를 정의합니다.
 */

#include "Precompiled.hpp"
#include "CombatActor.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"

using namespace TUK;

Delegate<CombatActor*>& CombatActor::OnComponentsReady() noexcept
{
	return onComponentsReady;
}

CombatActor::ProjectileAssets CombatActor::LoadProjectileAssets(SystemContext& context)
{
	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	return {
		assets->LoadAsset<MeshAsset>("Content/Meshes/SM_Bullet_01/SM_Bullet_01.tukmesh"),
		assets->LoadAsset<MaterialAsset>("Content/Materials/Bullets_M.tukmat")
	};
}

void CombatActor::NotifyComponentsReady()
{
	onComponentsReady.Broadcast(this);
}
