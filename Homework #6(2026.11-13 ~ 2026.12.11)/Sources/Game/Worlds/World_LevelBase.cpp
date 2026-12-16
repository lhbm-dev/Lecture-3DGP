/**
 * @file
 * @brief 전투 스테이지의 환경 구성, HUD, 입력 및 결과 전환을 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelBase.hpp"

#include <algorithm>
#include <array>
#include <format>
#include <string>
#include <utility>

#include "../Actors/CombatActor.hpp"

#include "../Components/ExplosionEffect.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/ImpactScorchRenderer.hpp"
#include "../Components/PlayerCameraController.hpp"
#include "../Components/TerrainDecalRenderer.hpp"

#include "../Core/MyGame.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/UI.hpp"
#include "Framework/Utilities.hpp"

#include "World_LevelClear.hpp"
#include "World_LevelFail.hpp"
#include "World_Title.hpp"

using namespace TUK;

void World_LevelBase::AddImpactScorch(Actor* target, const Ray& ray)
{
	if (!impactScorchPipeline || !impactScorchTexture || target->IsDestroyed())
	{
		return;
	}

	ImpactScorchRenderer::PlaceMark(target, ray, impactScorchTexture, *impactScorchPipeline);
}

void World_LevelBase::OnEnter(SystemContext& context)
{
	MyGame& game = static_cast<MyGame&>(context.GetApp());

	InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	enemyCount = 0;
	totalEnemyCount = 0;
	activeEnemyExplosions = 0;
	hasPlayerDied = false;
	isGameOver = false;
	resultWorld = nullptr;
	hpTextView = nullptr;
	leftTextView = nullptr;

	impactScorchTexture = assets->LoadAsset<TextureAsset>("Content/Textures/ImpactScorch.dds");
	const RenderSubsystem* renderer = context.GetEngineSubsystem<RenderSubsystem>();
	if (renderer && impactScorchTexture)
	{
		auto pipeline = ImpactScorchRenderer::CreatePipeline(assets, renderer->GetGPUDevice());
		if (pipeline)
		{
			impactScorchPipeline.emplace(std::move(*pipeline));
		}
		else
		{
			LOG_ERROR("피격 자국 파이프라인을 생성하지 못했습니다: {}", pipeline.error());
		}
	}

	totalEnemyCount = CreateLevel(context, assets);
	enemyCount = totalEnemyCount;
	CreateHud(context, assets);
	ObserveCombatActors();

	if (InputAction* cancelAction = input->GetAction("Cancel"))
	{
		cancelListenerId = cancelAction->OnStarted().AddListener(
			[this, &game](const InputActionContext&)
			{
				WorldSubsystem* worlds = GetWorldSubsystem();
				static_cast<void>(game.RequestWorldChange(worlds->FindWorldByType<World_Title>()));
			});
	}
}

void World_LevelBase::OnLateUpdate(SystemContext& context)
{
	InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	input->UpdateCursorClip(context);
	OnLevelLateUpdate();

	if (isGameOver)
	{
		return;
	}

	if (!resultWorld)
	{
		if (!hasPlayerDied && enemyCount != 0)
		{
			return;
		}

		WorldSubsystem* worlds = GetWorldSubsystem();

		// 결과를 먼저 확정하며, 같은 프레임에 플레이어와 마지막 적이 사망하면 실패를 우선합니다.
		resultWorld = hasPlayerDied
			? static_cast<WorldBase*>(worlds->FindWorldByType<World_LevelFail>())
			: static_cast<WorldBase*>(worlds->FindWorldByType<World_LevelClear>());
	}

	if (activeEnemyExplosions != 0)
	{
		return;
	}

	MyGame& game = static_cast<MyGame&>(context.GetApp());
	isGameOver = game.RequestWorldChange(resultWorld);
	if (isGameOver && dynamic_cast<World_LevelFail*>(resultWorld))
	{
		LOG_INFO("게임 오버: 플레이어가 사망했습니다.");
	}
}

void World_LevelBase::OnExit(SystemContext& context)
{
	InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	input->EnableCursorBlock(context, false);

	if (cancelListenerId != -1)
	{
		if (InputAction* cancelAction = input->GetAction("Cancel"))
		{
			cancelAction->OnStarted().RemoveListener(cancelListenerId);
		}

		cancelListenerId = -1;
	}

	hpTextView = nullptr;
	leftTextView = nullptr;
	OnLevelExit();
	impactScorchPipeline.reset();
	impactScorchTexture = nullptr;
}

TerrainDecalRenderer* World_LevelBase::GetTerrainDecalRenderer() noexcept
{
	Actor* terrainActor = FindActorByTag("Terrain");
	if (!terrainActor || !terrainActor->IsEnabled())
	{
		return nullptr;
	}

	TerrainDecalRenderer* decals = terrainActor->GetComponent<TerrainDecalRenderer>();
	return decals && decals->IsEnabled() ? decals : nullptr;
}

void World_LevelBase::OnLevelLateUpdate()
{
}

void World_LevelBase::OnLevelExit() noexcept
{
}

Terrain* World_LevelBase::CreateTerrain(
	AssetSubsystem*              assets,
	const std::filesystem::path& terrainPath,
	const std::filesystem::path& materialPath)
{
	Actor* terrainActor = Instantiate(Vector3D<F32>::GetZero(), Quaternion<F32>{});
	terrainActor->SetName("Terrain");
	terrainActor->SetTag("Terrain");

	Terrain* terrain = terrainActor->AddComponent<Terrain>();
	terrain->SetTerrain(assets->LoadAsset<TerrainAsset>(terrainPath));

	MeshRenderer* terrainRenderer = terrainActor->AddComponent<MeshRenderer>();
	terrainRenderer->SetMaterial(assets->LoadAsset<MaterialAsset>(materialPath));
	terrainActor->AddComponent<TerrainCollider>();
	terrainActor->AddComponent<TerrainDecalRenderer>();
	return terrain;
}

Vector3D<F32> World_LevelBase::GetPlayerGroundSpawn(const Terrain* terrain) noexcept
{
	Vector3D<F32> spawn = Vector3D<F32>::GetZero();
	if (terrain && terrain->IsValid())
	{
		spawn.SetY(terrain->SampleHeightAtWorldPosition(spawn));
	}

	return spawn;
}

PlayerCameraController* World_LevelBase::CreatePlayerCamera(SystemContext& context, F32 height)
{
	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	const Display* display = displays->GetDisplay(0);
	ASSERT_FMT(display, "스테이지를 표시할 디스플레이가 없습니다.");

	const Vector2D<I32> clientSize = display->GetClientSize();
	InputSubsystem*     input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	input->SetCursorBoundary(context, D3D12_RECT{ 0, 0, clientSize.GetX(), clientSize.GetY() });
	input->EnableCursorBlock(context, true);

	Actor* cameraActor = Instantiate(Vector3D<F32>(0.0f, height, -10.0f), Quaternion<F32>{});
	cameraActor->SetName("Camera");
	cameraActor->SetTag("Main Camera");

	Camera* camera = cameraActor->AddComponent<Camera>();
	camera->SetFarPlane(1500.0f);
	camera->SetViewport(
		CD3DX12_VIEWPORT(0.0f, 0.0f, static_cast<F32>(clientSize.GetX()), static_cast<F32>(clientSize.GetY())));
	camera->SetScissorRect(CD3DX12_RECT(0, 0, clientSize.GetX(), clientSize.GetY()));
	camera->SetClearColor(ColorRGBA<F32>::GetBlue());
	return cameraActor->AddComponent<PlayerCameraController>();
}

void World_LevelBase::CreateSkybox(
	AssetSubsystem*              assets,
	std::string_view             name,
	const std::filesystem::path& cubemapPath)
{
	Actor* skybox = Instantiate();
	skybox->SetName(name);
	skybox->SetTag("Skybox");

	SkyboxRenderer* skyboxRenderer = skybox->AddComponent<SkyboxRenderer>();
	skyboxRenderer->SetCubemap(assets->LoadAsset<CubemapAsset>(cubemapPath));
	skyboxRenderer->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/Skybox.tukmat"));
}

void World_LevelBase::CreateDirectionalLight(
	F32                   height,
	const Vector3D<F32>&  angles,
	const ColorRGBA<F32>& color,
	F32                   intensity,
	const ColorRGBA<F32>& ambientColor)
{
	Actor* lightActor = Instantiate(Vector3D<F32>(0.0f, height, 0.0f), Quaternion<F32>::Euler(angles));
	lightActor->SetName("Directional Light");
	lightActor->SetTag("Light");

	DirectionalLight* light = lightActor->AddComponent<DirectionalLight>();
	light->SetColor(color);
	light->SetIntensity(intensity);
	light->SetAmbientColor(ambientColor);
}

Vector3D<F32> World_LevelBase::GetEnemySpawnPosition(const Terrain* terrain, I32 index, I32 spawnCount, F32 altitude)
{
	constexpr I32 MAX_COLUMNS = 10;
	const I32     columnCount = std::min(spawnCount, MAX_COLUMNS);
	const I32     rowCount = (spawnCount - 1) / columnCount + 1;

	const bool hasTerrain = terrain && terrain->IsValid();
	const F32  width = hasTerrain ? terrain->GetLocalWidth() * 0.8f : 200.0f;
	const F32  depth = hasTerrain ? terrain->GetLocalDepth() * 0.8f : 200.0f;

	const F32 x = -width * 0.5f + (static_cast<F32>(index % columnCount) + Random::RandFloat(0.25f, 0.75f)) *
									  (width / static_cast<F32>(columnCount));
	const F32 z = -depth * 0.5f + (static_cast<F32>(index / columnCount) + Random::RandFloat(0.25f, 0.75f)) *
									  (depth / static_cast<F32>(rowCount));

	Vector3D<F32> position(x, 0.0f, z);
	const F32     terrainHeight = hasTerrain ? terrain->SampleHeightAtWorldPosition(position) : 0.0f;
	position.SetY(terrainHeight + altitude);
	return position;
}

TextView* World_LevelBase::CreateHudTextView(
	const SystemContext& context,
	AssetSubsystem*      assets,
	USize                row,
	std::string_view     name,
	std::string          text)
{
	constexpr F32 HUD_WIDTH = 300.0f;
	constexpr F32 HUD_ROW_HEIGHT = 32.0f;
	constexpr F32 HUD_ROW_GAP = 10.0f;
	constexpr F32 HUD_MARGIN_X = 14.0f;
	constexpr F32 HUD_MARGIN_Y = 14.0f;

	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	const Display* display = displays->GetDisplay(0);
	if (!display)
	{
		return nullptr;
	}

	const Vector2D<I32> clientSize = display->GetClientSize();
	const F32           hudX = -static_cast<F32>(clientSize.GetX()) * 0.5f + HUD_WIDTH * 0.5f + HUD_MARGIN_X;
	const F32           firstRowY = -static_cast<F32>(clientSize.GetY()) * 0.5f + HUD_ROW_HEIGHT * 0.5f + HUD_MARGIN_Y;
	const F32           hudY = firstRowY + static_cast<F32>(row) * (HUD_ROW_HEIGHT + HUD_ROW_GAP);

	Actor* hudActor = Instantiate();
	hudActor->SetName(name);

	Transform* hudTransform = hudActor->GetTransform();
	hudTransform->SetLocalPosition(Vector3D<F32>(hudX, hudY, 0.0f));
	hudTransform->SetLocalRotation(Quaternion<F32>{});
	hudTransform->SetLocalScale(Vector3D<F32>(HUD_WIDTH, HUD_ROW_HEIGHT, 1.0f));

	TextView* textView = hudActor->AddComponent<TextView>();
	textView->SetHorizontalAlignment(TextHorizontalAlignment::LEFT);
	textView->SetTexture(assets->LoadAsset<TextureAsset>("Content/Fonts/BMDOHYEON_ttf_0.dds"));
	textView->SetFont(assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMDOHYEON_ttf.tukfont"));
	textView->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat"));
	textView->SetFontSize(28.0f);
	textView->SetColor(ColorRGBA<F32>::GetWhite());
	textView->SetText(std::move(text));
	return textView;
}

void World_LevelBase::CreateHud(const SystemContext& context, AssetSubsystem* assets)
{
	hpTextView = CreateHudTextView(context, assets, 0, "HP Text", {});
	leftTextView = CreateHudTextView(
		context,
		assets,
		1,
		"Left Text",
		std::format("LEFT: {}/{}", totalEnemyCount, totalEnemyCount));
}

void World_LevelBase::ObserveCombatActors()
{
	for (Actor* actor : GetActors())
	{
		if (CombatActor* combatActor = dynamic_cast<CombatActor*>(actor))
		{
			combatActor->OnComponentsReady().AddListener(
				[this](CombatActor* readyActor)
				{
					BindHealthEvents(readyActor);
				});
		}
	}
}

void World_LevelBase::BindHealthEvents(Actor* actor)
{
	HealthComponent* health = actor->GetComponent<HealthComponent>();
	ASSERT_FMT(health, "전투 액터의 체력 컴포넌트를 찾을 수 없습니다.");

	if (actor->CompareTag("Player"))
	{
		if (hpTextView)
		{
			hpTextView->SetText(std::format("HP: {}/{}", health->GetHealth(), health->GetMaxHealth()));
		}

		health->OnValueChanged().AddListener(
			[this](I32 current, I32 max)
			{
				if (hpTextView)
				{
					hpTextView->SetText(std::format("HP: {}/{}", current, max));
				}
			});
		health->OnDead().AddListener(
			[this, actor]()
			{
				LeaveDestructionScorch(actor->GetTransform()->GetWorldPosition());
				actor->Destroy();
				OnPlayerDead();
			});
	}
	else if (actor->CompareTag("Enemy"))
	{
		health->OnDead().AddListener(
			[this, actor]()
			{
				OnEnemyDead(actor);
			});
	}
}

void World_LevelBase::OnPlayerDead()
{
	hasPlayerDied = true;

	for (Actor* actor : GetActors())
	{
		if (PlayerCameraController* camera = actor->GetComponent<PlayerCameraController>())
		{
			camera->SetTarget(nullptr);
		}
	}
}

void World_LevelBase::LeaveDestructionScorch(const Vector3D<F32>& position)
{
	if (TerrainDecalRenderer* decals = GetTerrainDecalRenderer())
	{
		constexpr F32 DESTRUCTION_SCORCH_SIZE = 5.0f;
		decals->AddScorchMark(position, DESTRUCTION_SCORCH_SIZE);
	}
}

void World_LevelBase::SpawnEnemyDebris(const Vector3D<F32>& position)
{
	static constexpr std::array MESH_PATHS{
		"Content/Meshes/ExplosionDebris_01.tukmesh",
		"Content/Meshes/ExplosionDebris_02.tukmesh",
		"Content/Meshes/ExplosionDebris_03.tukmesh"
	};

	AssetSubsystem* assets = GetSystemContext().GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	const MeshAsset*    mesh = assets->LoadAsset<MeshAsset>(MESH_PATHS[enemyCount % MESH_PATHS.size()]);
	const TextureAsset* baseColor = assets->LoadAsset<TextureAsset>("Content/Textures/ExplosionDebris_BaseColor.dds");
	const TextureAsset* roughness = assets->LoadAsset<TextureAsset>("Content/Textures/ExplosionDebris_Roughness.dds");
	if (!mesh || !baseColor || !roughness)
	{
		return;
	}

	Actor* effect = Instantiate(position);
	effect->SetName("Enemy Debris");
	ParticleRenderer* particles = effect->AddComponent<ParticleRenderer>();
	particles->SetDebrisEffect(
		mesh,
		baseColor,
		roughness,
		[this]()
		{
			--activeEnemyExplosions;
		});
	++activeEnemyExplosions;
}

void World_LevelBase::OnEnemyDead(Actor* actor)
{
	const Transform* transform = actor->GetTransform();
	Vector3D<F32>    position = transform->GetWorldPosition();
	if (const BoxCollider* collider = actor->GetComponent<BoxCollider>())
	{
		position = transform->TransformPoint(collider->GetCenter());
	}

	LeaveDestructionScorch(position);
	SpawnEnemyDebris(position);

	constexpr F32 EXPLOSION_SIZE = 12.0f;
	static_cast<void>(SpawnExplosionBillboard(GetSystemContext(), this, position, EXPLOSION_SIZE));

	actor->Destroy();

	if (enemyCount > 0)
	{
		--enemyCount;
	}

	if (leftTextView)
	{
		leftTextView->SetText(std::format("LEFT: {}/{}", enemyCount, totalEnemyCount));
	}
}
