/**
 * @file
 * @brief 플레이어 전차의 전투 컴포넌트 초기화를 정의합니다.
 */

#include "Precompiled.hpp"
#include "PlayerTank.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Physics.hpp"

#include "../Components/AutoRepairComponent.hpp"
#include "../Components/BuildingCollisionResolver.hpp"
#include "../Components/DamageSmokeEmitter.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/PlayerBoostTrail.hpp"
#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerTankController.hpp"
#include "../Components/TerrainDecalTrail.hpp"

using namespace TUK;

void PlayerTank::SetCameraController(PlayerCameraController* value) noexcept
{
	cameraController = value;
}

void PlayerTank::OnStart(SystemContext& context)
{
	constexpr I32 MAX_HEALTH = 20;

	SetName("Tank");
	SetTag("Player");

	Transform* transform = GetTransform();
	transform->SetLocalRotation(Quaternion<F32>{});
	transform->SetLocalScale(Vector3D<F32>::GetOne());

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	if (cameraController)
	{
		cameraController->SetTarget(transform);
		cameraController->SetCrosshairTexture(
			assets->LoadAsset<TextureAsset>("Content/Textures/TankCrosshair.dds"));
	}

	InitializeTankAnimator(assets, "RetroPlayerTank");

	AddComponent<HealthComponent>()->InitializeHealth(MAX_HEALTH);
	AddComponent<AutoRepairComponent>();
	AddComponent<BuildingCollisionResolver>();

	PlayerTankController* controller = AddComponent<PlayerTankController>();
	controller->SetCameraController(cameraController);
	controller->SetProjectileAssets(
		assets->LoadAsset<MeshAsset>("Content/Meshes/RetroTankShell.tukmesh"),
		assets->LoadAsset<MaterialAsset>("Content/Materials/RetroTankShell.tukmat"));
	controller->AttachPartLODs(assets, "Content/Meshes/RetroPlayerTank");

	BoxCollider* collider = AddComponent<BoxCollider>();
	collider->SetCenter(Vector3D<F32>(0.0f, 1.0f, 0.0f));
	collider->SetSize(Vector3D<F32>(2.4f, 2.0f, 3.6f));

	AddComponent<DamageSmokeEmitter>();
	AddComponent<PlayerBoostTrail>();
	AddComponent<TerrainDecalTrail>();
	NotifyComponentsReady();
}
