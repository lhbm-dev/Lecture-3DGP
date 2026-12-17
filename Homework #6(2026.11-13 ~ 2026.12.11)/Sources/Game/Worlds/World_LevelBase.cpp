/**
 * @file
 * @brief 전투 스테이지의 환경 구성, HUD, 입력 및 결과 전환을 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelBase.hpp"

#include <cmath>
#include <format>
#include <numbers>

#include "../Actors/CameraActor.hpp"
#include "../Actors/DirectionalLightActor.hpp"
#include "../Actors/ParticleEffectActor.hpp"
#include "../Actors/SkyboxActor.hpp"
#include "../Actors/TerrainActor.hpp"

#include "../Components/ExplosionEffect.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/JetControllerBase.hpp"
#include "../Components/PlayerAfterimage.hpp"
#include "../Components/PlayerCameraController.hpp"
#include "../Components/ProjectileController.hpp"
#include "../Components/TankControllerBase.hpp"
#include "../Components/TargetTracker.hpp"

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

namespace
{
	/**
	 * @brief 체력이 충분할 때의 게이지 채움 색상.
	 */
	const ColorRGBA<F32> HEALTH_GAUGE_NORMAL_COLOR(0.32f, 0.72f, 0.20f, 0.95f);

	/**
	 * @brief 체력이 낮을 때의 짙은 주홍색 게이지 채움 색상.
	 */
	const ColorRGBA<F32> HEALTH_GAUGE_LOW_COLOR(0.74f, 0.15f, 0.075f, 0.95f);

	/**
	 * @brief 게이지 배경의 기본 불투명도.
	 */
	constexpr F32 GAUGE_BACKGROUND_OPACITY = 0.78f;

	/**
	 * @brief 수리 중이 아닐 때 표시하는 내구도 라벨.
	 */
	constexpr std::string_view HEALTH_GAUGE_LABEL = "DURABILITY";

	/**
	 * @brief 미니맵 좌표를 표시하는 순서와 축 이름.
	 */
	constexpr std::array<std::string_view, 3> MINIMAP_AXIS_LABELS{ "X:", "Y:", "Z:" };
}

void World_LevelBase::AddImpactScorch(Actor* target, const Ray& ray, F32 markSize)
{
	DecalProjector* decals = GetDecalProjector();
	if (!decals || !target || !impactScorchTexture || target->IsDestroyed())
	{
		return;
	}

	decals->ProjectOnMesh(GetSystemContext(), target, ray, impactScorchTexture, markSize);
}

void World_LevelBase::SpawnMuzzleSmoke(const Vector3D<F32>& position, const Vector3D<F32>& direction)
{
	ParticleEffectActor* smoke = Instantiate<ParticleEffectActor>();
	smoke->GetTransform()->SetLocalPosition(position);
	smoke->SetSmokePreset(SmokeEffectPreset::MUZZLE);
	smoke->SetLaunchDirection(direction);
}

void World_LevelBase::OnEnter(SystemContext& context)
{
	MyGame& game = static_cast<MyGame&>(context.GetApp());

	InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	if (PhysicsSubsystem* physics = context.GetAppSubsystem<PhysicsSubsystem>())
	{
		physics->SetLayerCollision(TERRAIN_LAYER, TERRAIN_LAYER, false);
		physics->SetLayerCollision(BUILDING_LAYER, BUILDING_LAYER, false);
		physics->SetLayerCollision(TERRAIN_LAYER, BUILDING_LAYER, false);
	}

	enemyCount = 0;
	totalEnemyCount = 0;
	activeEnemyDestructionEffects = 0;
	hasPlayerDied = false;
	playerDeathDelayRemaining = 0.0f;
	pendingPlayerRepair = 0.0;
	isGameOver = false;
	resultWorld = nullptr;
	stageTimeRemaining = STAGE_TIME_LIMIT_SECONDS;
	stageTimerCharViews.fill(nullptr);
	stageTimerCharWidths.fill(0.0f);
	stageTimerLastChars.fill('\0');
	stageTimerLabelTextView = nullptr;
	fpsLabelTextView = nullptr;
	fpsValueTextView = nullptr;
	fpsAccumulatedTime = 0.0f;
	fpsAccumulatedFrames = 0;
	displayedFps = 0.0f;
	hudGauges.clear();
	hpGauge = nullptr;
	healthGaugeDisplayRemaining = 0.0f;
	enemyRemainingTextView = nullptr;
	enemyRemainingDisplayRemaining = 0.0f;
	minimapCamera = nullptr;
	minimapCoordinateLabels.fill(nullptr);
	minimapCoordinateValues.fill(nullptr);
	isMinimapExpanded = false;

	impactScorchTexture = assets->LoadAsset<TextureAsset>("Content/Textures/RetroImpactScorch.dds");
	playerDestructionScorchTexture = assets->LoadAsset<TextureAsset>(
		"Content/Textures/RetroPlayerDestructionScorch.dds");
	enemyDestructionScorchTexture = assets->LoadAsset<TextureAsset>(
		"Content/Textures/RetroEnemyDestructionScorch.dds");
	const RenderSubsystem* renderer = context.GetEngineSubsystem<RenderSubsystem>();
	if (renderer)
	{
		const ShaderAsset* vertex = assets->LoadAsset<ShaderAsset>("Content/Shaders/MinimapBorderShadow.vert.cso");
		const ShaderAsset* pixel = assets->LoadAsset<ShaderAsset>("Content/Shaders/MinimapBorderShadow.frag.cso");
		if (vertex && pixel)
		{
			D3D12_GRAPHICS_PIPELINE_STATE_DESC description =
				vertex->CreatePipelineDescription(DXGI_FORMAT_R8G8B8A8_UNORM);
			description.VS = vertex->GetGPUShader().GetD3DBytecode();
			description.PS = pixel->GetGPUShader().GetD3DBytecode();

			auto pipeline = renderer->GetGPUDevice().CreateGraphicsPipeline(description);
			if (pipeline)
			{
				minimapShadowPipeline.emplace(std::move(*pipeline));
			}
			else
			{
				LOG_ERROR("미니맵 가장자리 그림자 파이프라인을 생성하지 못했습니다: {}", pipeline.error());
			}
		}

#ifdef _DEBUG
		const ShaderAsset* outlineVertex = assets->LoadAsset<ShaderAsset>("Content/Shaders/DebugWireframe.vert.cso");
		const ShaderAsset* outlinePixel = assets->LoadAsset<ShaderAsset>("Content/Shaders/DebugWireframe.frag.cso");
		if (outlineVertex && outlinePixel)
		{
			D3D12_GRAPHICS_PIPELINE_STATE_DESC visibleDesc =
				outlineVertex->CreatePipelineDescription(DXGI_FORMAT_R8G8B8A8_UNORM);
			visibleDesc.VS = outlineVertex->GetGPUShader().GetD3DBytecode();
			visibleDesc.PS = outlinePixel->GetGPUShader().GetD3DBytecode();
			visibleDesc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
			visibleDesc.RasterizerState.CullMode = D3D12_CULL_MODE_FRONT;
			visibleDesc.DepthStencilState.DepthEnable = TRUE;
			visibleDesc.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ZERO;
			visibleDesc.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_LESS_EQUAL;
			if (auto pipeline = renderer->GetGPUDevice().CreateGraphicsPipeline(visibleDesc))
			{
				enemyOutlineVisiblePipeline.emplace(std::move(*pipeline));
			}

			D3D12_GRAPHICS_PIPELINE_STATE_DESC occludedDesc = visibleDesc;
			occludedDesc.RasterizerState.FillMode = D3D12_FILL_MODE_WIREFRAME;
			occludedDesc.RasterizerState.CullMode = D3D12_CULL_MODE_BACK;
			occludedDesc.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_GREATER;
			if (auto pipeline = renderer->GetGPUDevice().CreateGraphicsPipeline(occludedDesc))
			{
				enemyOutlineOccludedPipeline.emplace(std::move(*pipeline));
			}
		}
#endif
	}

	totalEnemyCount = CreateLevel(context, assets);
	enemyCount = totalEnemyCount;
	CreateHud(context, assets);
	CreateMinimapCamera(context, assets);
	ObserveCombatActors();

	InputAction* pauseAction = input->AddAction(PAUSE_ACTION_NAME);
	pauseAction->AddButtonBinding(KeyCode::SPACE);
	pauseAction->OnStarted().AddListener(
		[this, input](const InputActionContext&)
		{
			if (isGameOver || hasPlayerDied || !input->IsKeyPressed(KeyCode::SPACE))
			{
				return;
			}

			SystemContext& levelContext = GetSystemContext();
			if (timeScaleBeforePause)
			{
				ResumeGameplay(levelContext);
				return;
			}

			PauseGameplay(levelContext);
		});

	InputAction* minimapAction = input->AddAction(MINIMAP_TOGGLE_ACTION_NAME);
	minimapAction->AddButtonBinding(KeyCode::M);
	minimapAction->OnStarted().AddListener(
		[this, input](const InputActionContext&)
		{
			if (isGameOver || !input->IsKeyPressed(KeyCode::M))
			{
				return;
			}

			isMinimapExpanded = !isMinimapExpanded;
			UpdateMinimapCamera(GetSystemContext());
		});

	InputAction* lodDebugAction = input->AddAction(LOD_DEBUG_TOGGLE_ACTION_NAME);
	lodDebugAction->AddButtonBinding(KeyCode::L);
	lodDebugAction->OnStarted().AddListener(
		[this, input](const InputActionContext&)
		{
			if (isGameOver || !input->IsKeyPressed(KeyCode::L))
			{
				return;
			}

			const bool enabled = !MeshRenderer::IsLODDebugColorEnabled();
			MeshRenderer::SetLODDebugColorEnabled(enabled);
			LOG_INFO("메시 LOD 디버그 색상 표시: {}", enabled ? "켜짐" : "꺼짐");
#ifdef _DEBUG
			UpdateDebugOverlayHud(GetSystemContext());
#endif
		});

#ifdef _DEBUG
	TargetTracker::SetDebugRangeEnabled(false);
	TargetTracker::SetDebugAimLineEnabled(false);
	MeshRenderer::SetLODDebugColorEnabled(false);
	MeshRenderer::SetBoundsGizmoEnabled(false);
	MeshRenderer::SetTessellationDebugEnabled(false);
	MeshRenderer::ResetDebugRenderStats();
	Collider::SetDebugGizmosEnabled(false);
	ProjectileController::SetDebugGizmoEnabled(false);
	debugEnemyOutlineEnabled = false;
	debugRenderStatsEnabled = false;
	UpdateDebugOverlayHud(context);
	UpdateDebugStatsHud(context);

	const auto registerDebugToggle =
		[this, input](std::string_view actionName, KeyCode key, auto onToggle)
	{
		InputAction* action = input->AddAction(actionName);
		action->AddButtonBinding(key);
		action->OnStarted().AddListener(
			[this, input, key, onToggle](const InputActionContext&)
			{
				if (isGameOver || !input->IsKeyPressed(key))
				{
					return;
				}

				onToggle();
				UpdateDebugOverlayHud(GetSystemContext());
			});
	};

	registerDebugToggle(
		DEBUG_ENEMY_RANGE_ACTION_NAME,
		KeyCode::D1,
		[]()
		{
			const bool enabled = !TargetTracker::IsDebugRangeEnabled();
			TargetTracker::SetDebugRangeEnabled(enabled);
			LOG_INFO("디버그 적군 반경 기즈모: {}", enabled ? "켜짐" : "꺼짐");
		});
	registerDebugToggle(
		DEBUG_LOD_ACTION_NAME,
		KeyCode::D2,
		[]()
		{
			const bool enabled = !MeshRenderer::IsLODDebugColorEnabled();
			MeshRenderer::SetLODDebugColorEnabled(enabled);
			LOG_INFO("디버그 메시 LOD 색상 표시: {}", enabled ? "켜짐" : "꺼짐");
		});
	registerDebugToggle(
		DEBUG_MESH_BOUNDS_ACTION_NAME,
		KeyCode::D3,
		[]()
		{
			const bool enabled = !MeshRenderer::IsBoundsGizmoEnabled();
			MeshRenderer::SetBoundsGizmoEnabled(enabled);
			LOG_INFO("디버그 메시 경계 기즈모: {}", enabled ? "켜짐" : "꺼짐");
		});
	registerDebugToggle(
		DEBUG_COLLIDER_ACTION_NAME,
		KeyCode::D4,
		[]()
		{
			const bool enabled = !Collider::IsDebugGizmosEnabled();
			Collider::SetDebugGizmosEnabled(enabled);
			LOG_INFO("디버그 충돌체 기즈모: {}", enabled ? "켜짐" : "꺼짐");
		});
	registerDebugToggle(
		DEBUG_TESSELLATION_ACTION_NAME,
		KeyCode::D5,
		[]()
		{
			const bool enabled = !MeshRenderer::IsTessellationDebugEnabled();
			MeshRenderer::SetTessellationDebugEnabled(enabled);
			LOG_INFO("디버그 테셀레이션 와이어프레임: {}", enabled ? "켜짐" : "꺼짐");
		});
	registerDebugToggle(
		DEBUG_ENEMY_OUTLINE_ACTION_NAME,
		KeyCode::D6,
		[this]()
		{
			debugEnemyOutlineEnabled = !debugEnemyOutlineEnabled;
			LOG_INFO("디버그 적군 외곽선(투시): {}", debugEnemyOutlineEnabled ? "켜짐" : "꺼짐");
		});
	registerDebugToggle(
		DEBUG_AI_AIM_ACTION_NAME,
		KeyCode::D7,
		[]()
		{
			const bool enabled = !TargetTracker::IsDebugAimLineEnabled();
			TargetTracker::SetDebugAimLineEnabled(enabled);
			LOG_INFO("디버그 AI 추적·조준선: {}", enabled ? "켜짐" : "꺼짐");
		});
	registerDebugToggle(
		DEBUG_RENDER_STATS_ACTION_NAME,
		KeyCode::D8,
		[this]()
		{
			debugRenderStatsEnabled = !debugRenderStatsEnabled;
			LOG_INFO("디버그 렌더·LOD 통계: {}", debugRenderStatsEnabled ? "켜짐" : "꺼짐");
		});
	registerDebugToggle(
		DEBUG_PROJECTILE_RAY_ACTION_NAME,
		KeyCode::D9,
		[]()
		{
			const bool enabled = !ProjectileController::IsDebugGizmoEnabled();
			ProjectileController::SetDebugGizmoEnabled(enabled);
			LOG_INFO("디버그 발사체 궤적·포구 기즈모: {}", enabled ? "켜짐" : "꺼짐");
		});
#endif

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

	if (timeScaleBeforePause)
	{
		UpdateStageTimerHud(context);
		UpdateFpsHud(context);
#ifdef _DEBUG
		UpdateDebugOverlayHud(context);
		UpdateDebugStatsHud(context);
		MeshRenderer::ResetDebugRenderStats();
#endif
		return;
	}

	OnLevelLateUpdate();
#ifdef _DEBUG
	if (MeshRenderer::IsTessellationDebugEnabled())
	{
		const InputProvider* provider = input->GetProvider();
		const I32            wheelDelta = provider ? provider->GetMouseWheelDelta().GetY() : 0;
		if (wheelDelta != 0)
		{
			constexpr F32 TESSELLATION_WHEEL_STEP = 0.05f;
			const F32     direction = wheelDelta > 0 ? 1.0f : -1.0f;
			MeshRenderer::SetTessellationFrustumScale(
				MeshRenderer::GetTessellationFrustumScale() + direction * TESSELLATION_WHEEL_STEP);
		}
	}
#endif
	UpdateMinimapCamera(context);
	UpdateEnemyRemainingBanner(context);

	const bool isStageUnresolved = !isGameOver && !resultWorld && !hasPlayerDied;
	if (isStageUnresolved && totalEnemyCount != 0)
	{
		const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
		ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

		stageTimeRemaining = std::max(0.0, stageTimeRemaining - time->GetDeltaTime());
	}

	UpdateStageTimerHud(context);
	UpdateFpsHud(context);
#ifdef _DEBUG
	UpdateDebugOverlayHud(context);
	UpdateDebugStatsHud(context);
	MeshRenderer::ResetDebugRenderStats();
#endif

	const bool isStageInProgress = isStageUnresolved && enemyCount != 0;
	const bool hasStageTimedOut = stageTimeRemaining <= 0.0;
	bool       isRepairing = false;
	if (isStageInProgress && !hasStageTimedOut && input->IsKeyHeld(KeyCode::R))
	{
		isRepairing = UpdatePlayerRepair(context);
	}

	UpdateHealthGauge(context, isRepairing);

	const bool hasStageEnded = !isStageInProgress || hasStageTimedOut;
	for (HudGauge& gauge : hudGauges)
	{
		if (hasStageEnded && &gauge != hpGauge)
		{
			gauge.SetActive(false);
		}

		gauge.UpdateTransition(context);
	}

	if (isGameOver)
	{
		return;
	}

	if (!resultWorld)
	{
		if (isStageInProgress && !hasStageTimedOut)
		{
			return;
		}

		WorldSubsystem* worlds = GetWorldSubsystem();

		// 마지막 적과 같은 프레임에 플레이어가 사망하거나 시간이 끝나면 실패를 우선합니다.
		const bool hasStageFailed = hasPlayerDied || hasStageTimedOut;
		resultWorld = hasStageFailed
			? static_cast<WorldBase*>(worlds->FindWorldByType<World_LevelFail>())
			: static_cast<WorldBase*>(worlds->FindWorldByType<World_LevelClear>());
	}

	if (hasPlayerDied && playerDeathDelayRemaining > 0.0f)
	{
		const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
		ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

		playerDeathDelayRemaining = std::max(0.0f, playerDeathDelayRemaining - time->GetDeltaTime());
		if (playerDeathDelayRemaining > 0.0f)
		{
			return;
		}
	}

	if (!hasPlayerDied && !hasStageTimedOut && activeEnemyDestructionEffects != 0)
	{
		return;
	}

	MyGame& game = static_cast<MyGame&>(context.GetApp());
	isGameOver = game.RequestWorldChange(resultWorld);
	if (isGameOver && hasPlayerDied)
	{
		LOG_INFO("게임 오버: 플레이어가 사망했습니다.");
	}
	else if (isGameOver && hasStageTimedOut)
	{
		LOG_INFO("게임 오버: 스테이지 제한 시간이 끝났습니다.");
	}
}

void World_LevelBase::OnExit(SystemContext& context)
{
	InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	input->EnableCursorBlock(context, false);
	input->RemoveAction(PAUSE_ACTION_NAME);
	input->RemoveAction(MINIMAP_TOGGLE_ACTION_NAME);
	input->RemoveAction(LOD_DEBUG_TOGGLE_ACTION_NAME);
	MeshRenderer::SetLODDebugColorEnabled(false);
#ifdef _DEBUG
	input->RemoveAction(DEBUG_ENEMY_RANGE_ACTION_NAME);
	input->RemoveAction(DEBUG_LOD_ACTION_NAME);
	input->RemoveAction(DEBUG_MESH_BOUNDS_ACTION_NAME);
	input->RemoveAction(DEBUG_COLLIDER_ACTION_NAME);
	input->RemoveAction(DEBUG_TESSELLATION_ACTION_NAME);
	input->RemoveAction(DEBUG_ENEMY_OUTLINE_ACTION_NAME);
	input->RemoveAction(DEBUG_AI_AIM_ACTION_NAME);
	input->RemoveAction(DEBUG_RENDER_STATS_ACTION_NAME);
	input->RemoveAction(DEBUG_PROJECTILE_RAY_ACTION_NAME);
	TargetTracker::SetDebugRangeEnabled(false);
	TargetTracker::SetDebugAimLineEnabled(false);
	MeshRenderer::SetBoundsGizmoEnabled(false);
	MeshRenderer::SetTessellationDebugEnabled(false);
	MeshRenderer::ResetDebugRenderStats();
	Collider::SetDebugGizmosEnabled(false);
	ProjectileController::SetDebugGizmoEnabled(false);
	debugEnemyOutlineEnabled = false;
	debugRenderStatsEnabled = false;
	enemyOutlineVisiblePipeline.reset();
	enemyOutlineOccludedPipeline.reset();
	debugHudTextViews.fill(nullptr);
	debugStatsTextViews.fill(nullptr);
#endif
	ResumeGameplay(context);

	if (cancelListenerId != -1)
	{
		if (InputAction* cancelAction = input->GetAction("Cancel"))
		{
			cancelAction->OnStarted().RemoveListener(cancelListenerId);
		}

		cancelListenerId = -1;
	}

	hpGauge = nullptr;
	stageTimerCharViews.fill(nullptr);
	stageTimerCharWidths.fill(0.0f);
	stageTimerLastChars.fill('\0');
	stageTimerLabelTextView = nullptr;
	fpsLabelTextView = nullptr;
	fpsValueTextView = nullptr;
	fpsAccumulatedTime = 0.0f;
	fpsAccumulatedFrames = 0;
	displayedFps = 0.0f;
	enemyRemainingTextView = nullptr;
	enemyRemainingDisplayRemaining = 0.0f;
	minimapCamera = nullptr;
	minimapCoordinateLabels.fill(nullptr);
	minimapCoordinateValues.fill(nullptr);
	isMinimapExpanded = false;
	OnLevelExit();
	minimapShadowPipeline.reset();
	impactScorchTexture = nullptr;
	playerDestructionScorchTexture = nullptr;
	enemyDestructionScorchTexture = nullptr;
}

void World_LevelBase::PauseGameplay(SystemContext& context)
{
	TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

	timeScaleBeforePause = time->GetTimeScale();
	time->SetTimeScale(0.0f);

	// 입력과 일부 전투 갱신은 시간 배율이 0이어도 실행되므로 해당 컴포넌트를 직접 멈춥니다.
	for (Actor* actor : GetActors())
	{
		for (ComponentBase* component : actor->GetComponents())
		{
			if (!component->IsEnabled() || component->IsDestroyed())
			{
				continue;
			}

			const bool isGameplayController = dynamic_cast<JetControllerBase*>(component) ||
				dynamic_cast<TankControllerBase*>(component) || dynamic_cast<PlayerCameraController*>(component) ||
				dynamic_cast<ProjectileController*>(component) || dynamic_cast<TargetTracker*>(component);
			if (isGameplayController)
			{
				pausedComponents.insert(component);
				component->SetEnabled(false);
			}
		}
	}
}

void World_LevelBase::ResumeGameplay(SystemContext& context)
{
	if (!timeScaleBeforePause)
	{
		return;
	}

	TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

	time->SetTimeScale(*timeScaleBeforePause);
	timeScaleBeforePause.reset();

	for (Actor* actor : GetActors())
	{
		for (ComponentBase* component : actor->GetComponents())
		{
			if (pausedComponents.contains(component))
			{
				component->SetEnabled(true);
			}
		}
	}

	pausedComponents.clear();
}

DecalProjector* World_LevelBase::GetDecalProjector() noexcept
{
	Actor* terrainActor = FindActorByTag("Terrain");
	if (!terrainActor || !terrainActor->IsEnabled())
	{
		return nullptr;
	}

	DecalProjector* decals = terrainActor->GetComponent<DecalProjector>();
	return decals && decals->IsEnabled() ? decals : nullptr;
}

void World_LevelBase::OnRenderTransparent(SystemContext& context)
{
	const Actor* player = FindActorByTag("Player");
	if (!player || !player->IsEnabled())
	{
		return;
	}

	const PlayerAfterimage* afterimage = player->GetComponent<PlayerAfterimage>();
	if (afterimage && afterimage->IsEnabled())
	{
		afterimage->Draw(context);
	}
}

void World_LevelBase::OnRenderOverlay(SystemContext& context)
{
#ifdef _DEBUG
	RenderEnemyOutlineGizmos(context);
#endif

	if (!minimapShadowPipeline || !minimapCamera || minimapCamera->IsDestroyed())
	{
		return;
	}

	RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
	ASSERT_FMT(renderSubsystem, "RenderSubsystem을 찾을 수 없습니다.");

	GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();
	if (commandBuffer.GetActiveTargetFormat() != DXGI_FORMAT_R8G8B8A8_UNORM)
	{
		return;
	}

	const D3D12_VIEWPORT&   activeViewport = commandBuffer.GetActiveViewport();
	const CD3DX12_VIEWPORT& minimapViewport = minimapCamera->GetViewport();
	const bool              isMinimapPass =
		std::abs(activeViewport.TopLeftX - minimapViewport.TopLeftX) <= 0.5f &&
		std::abs(activeViewport.TopLeftY - minimapViewport.TopLeftY) <= 0.5f &&
		std::abs(activeViewport.Width - minimapViewport.Width) <= 0.5f &&
		std::abs(activeViewport.Height - minimapViewport.Height) <= 0.5f;
	if (!isMinimapPass)
	{
		return;
	}

	const D3D12_RECT&   bounds = commandBuffer.GetActiveTargetBounds();
	const CD3DX12_RECT& minimapScissor = minimapCamera->GetScissorRect();
	const D3D12_RECT    shadowRect{
		std::max(bounds.left, minimapScissor.left - MINIMAP_SHADOW_PADDING),
		std::max(bounds.top, minimapScissor.top - MINIMAP_SHADOW_PADDING),
		std::min(bounds.right, minimapScissor.right + MINIMAP_SHADOW_PADDING),
		std::min(bounds.bottom, minimapScissor.bottom + MINIMAP_SHADOW_PADDING)
	};
	if (shadowRect.right <= shadowRect.left || shadowRect.bottom <= shadowRect.top)
	{
		return;
	}

	const CD3DX12_VIEWPORT shadowViewport(
		static_cast<F32>(shadowRect.left),
		static_cast<F32>(shadowRect.top),
		static_cast<F32>(shadowRect.right - shadowRect.left),
		static_cast<F32>(shadowRect.bottom - shadowRect.top));
	const F32 minimapRectConstants[]{
		minimapViewport.TopLeftX,
		minimapViewport.TopLeftY,
		minimapViewport.TopLeftX + minimapViewport.Width,
		minimapViewport.TopLeftY + minimapViewport.Height
	};

	commandBuffer.SetViewport(shadowViewport);
	commandBuffer.SetScissorRect(shadowRect);
	commandBuffer.SetGPUGraphicsPipeline(*minimapShadowPipeline);
	commandBuffer.SetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	commandBuffer.SetGraphicsRootConstants(
		GPUCommandBuffer::ROOT_CONSTANT_SLOT,
		std::as_bytes(std::span(minimapRectConstants)));
	commandBuffer.Draw(3);

	commandBuffer.SetViewport(minimapViewport);
	commandBuffer.SetScissorRect(minimapScissor);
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
	TerrainActor* terrainActor = Instantiate<TerrainActor>();
	terrainActor->SetName("Terrain");
	terrainActor->SetTerrainAsset(assets->LoadAsset<TerrainAsset>(terrainPath));
	terrainActor->SetMaterialPath(materialPath);
	terrainActor->SetColliderEnabled(true);
	return terrainActor->GetTerrain();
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

PlayerCameraController* World_LevelBase::CreatePlayerCamera([[maybe_unused]] SystemContext& context, F32 height)
{
	CameraActor* cameraActor = Instantiate<CameraActor>();
	cameraActor->SetName("Camera");
	cameraActor->GetTransform()->SetLocalPosition(Vector3D<F32>(0.0f, height, -10.0f));
	cameraActor->GetTransform()->SetLocalRotation(Quaternion<F32>{});
	cameraActor->SetClearColor(ColorRGBA<F32>::GetBlue());
	cameraActor->SetFarPlane(1500.0f);
	cameraActor->SetPlayerCameraEnabled(true);
	cameraActor->SetMissingDisplayMessage("스테이지를 표시할 디스플레이가 없습니다.");
	return cameraActor->GetPlayerCameraController();
}

void World_LevelBase::CreateSkybox(
	[[maybe_unused]] AssetSubsystem* assets,
	std::string_view                 name,
	const std::filesystem::path&     cubemapPath)
{
	const bool   isCloudLayer = name == "Skybox Cloud" || cubemapPath.filename() == "RetroCloudLayer.dds";
	SkyboxActor* skybox = Instantiate<SkyboxActor>();
	skybox->SetName(name);
	skybox->SetCubemapPath(cubemapPath);
	skybox->SetInitialYaw(isCloudLayer ? INITIAL_CLOUD_YAW : 0.0f);
	skybox->SetYawSpeed(isCloudLayer ? CLOUD_YAW_SPEED : 0.0f);
	skybox->SetUseUnscaledTime(false);
}

void World_LevelBase::CreateDirectionalLight(
	F32                   height,
	const Vector3D<F32>&  angles,
	const ColorRGBA<F32>& color,
	F32                   intensity,
	const ColorRGBA<F32>& ambientColor)
{
	DirectionalLightActor* lightActor = Instantiate<DirectionalLightActor>();
	lightActor->SetName("Directional Light");
	lightActor->GetTransform()->SetLocalPosition(Vector3D<F32>(0.0f, height, 0.0f));
	lightActor->GetTransform()->SetLocalRotation(Quaternion<F32>::Euler(angles));
	lightActor->SetColor(color);
	lightActor->SetIntensity(intensity);
	lightActor->SetAmbientColor(ambientColor);
}

Vector3D<F32> World_LevelBase::GetEnemySpawnPosition(const Terrain* terrain, I32 index, I32 spawnCount, F32 altitude)
{
	constexpr I32 MAX_COLUMNS = 10;
	const I32     columnCount = std::min(spawnCount, MAX_COLUMNS);
	const I32     rowCount = (spawnCount - 1) / columnCount + 1;

	const bool hasTerrain = terrain && terrain->IsValid();
	const F32  width = hasTerrain ? terrain->GetLocalWidth() * 0.70f : 200.0f;
	const F32  depth = hasTerrain ? terrain->GetLocalDepth() * 0.70f : 200.0f;

	const F32 x = -width * 0.5f + (static_cast<F32>(index % columnCount) + Random::RandFloat(0.25f, 0.75f)) *
									  (width / static_cast<F32>(columnCount));
	const F32 z = -depth * 0.5f + (static_cast<F32>(index / columnCount) + Random::RandFloat(0.25f, 0.75f)) *
									  (depth / static_cast<F32>(rowCount));

	Vector3D<F32> position(x, 0.0f, z);
	const F32     terrainHeight = hasTerrain ? terrain->SampleHeightAtWorldPosition(position) : 0.0f;
	position.SetY(terrainHeight + altitude);
	return position;
}

void World_LevelBase::PopulateBuildings(
	AssetSubsystem*                assets,
	const Terrain*                 terrain,
	std::span<const Vector3D<F32>> reservedPositions,
	USize                          buildingCount)
{
	if (!assets || !terrain || !terrain->IsValid() || buildingCount == 0)
	{
		return;
	}

	static constexpr std::array<BuildingAssetPaths, 6> BUILDING_ASSET_PATHS{
		BuildingAssetPaths{
			.modelPath = "Content/Models/Apartment.tukmodel",
			.lod1MeshPath = "Content/Meshes/Apartment_LOD1.tukmesh",
			.lod2MeshPath = "Content/Meshes/Apartment_LOD2.tukmesh" },
		BuildingAssetPaths{
			.modelPath = "Content/Models/BrickOffice.tukmodel",
			.lod1MeshPath = "Content/Meshes/BrickOffice_LOD1.tukmesh",
			.lod2MeshPath = "Content/Meshes/BrickOffice_LOD2.tukmesh" },
		BuildingAssetPaths{
			.modelPath = "Content/Models/BroadcastTower.tukmodel",
			.lod1MeshPath = "Content/Meshes/BroadcastTower_LOD1.tukmesh",
			.lod2MeshPath = "Content/Meshes/BroadcastTower_LOD2.tukmesh" },
		BuildingAssetPaths{
			.modelPath = "Content/Models/Depot.tukmodel",
			.lod1MeshPath = "Content/Meshes/Depot_LOD1.tukmesh",
			.lod2MeshPath = "Content/Meshes/Depot_LOD2.tukmesh" },
		BuildingAssetPaths{
			.modelPath = "Content/Models/SlabOffice.tukmodel",
			.lod1MeshPath = "Content/Meshes/SlabOffice_LOD1.tukmesh",
			.lod2MeshPath = "Content/Meshes/SlabOffice_LOD2.tukmesh" },
		BuildingAssetPaths{
			.modelPath = "Content/Models/Workshop.tukmodel",
			.lod1MeshPath = "Content/Meshes/Workshop_LOD1.tukmesh",
			.lod2MeshPath = "Content/Meshes/Workshop_LOD2.tukmesh" }
	};

	constexpr F32 BUILDING_SPACING_PADDING = 4.0f;
	constexpr F32 PLAYER_CLEARANCE_RADIUS = 24.0f;
	constexpr F32 ENEMY_CLEARANCE_RADIUS = 16.0f;
	constexpr F32 TERRAIN_USAGE_RATIO = 0.72f;
	constexpr F32 MIN_BUILDING_NORMAL_Y = 0.82f;
	constexpr U32 MAX_PLACEMENT_ATTEMPTS = 96;
	constexpr F32 BUILDING_LOD1_MAX_SCREEN_HEIGHT = 0.22f;
	constexpr F32 BUILDING_LOD2_MAX_SCREEN_HEIGHT = 0.10f;
	constexpr F32 BUILDING_CULL_SCREEN_HEIGHT = 0.022f;

	std::vector<BuildingPrototype> prototypes;
	prototypes.reserve(BUILDING_ASSET_PATHS.size());
	for (const BuildingAssetPaths& assetPaths : BUILDING_ASSET_PATHS)
	{
		const ModelAsset* model = assets->LoadAsset<ModelAsset>(assetPaths.modelPath);
		if (!model)
		{
			continue;
		}

		const MeshAsset* lod1Mesh = assets->LoadAsset<MeshAsset>(assetPaths.lod1MeshPath);
		const MeshAsset* lod2Mesh = assets->LoadAsset<MeshAsset>(assetPaths.lod2MeshPath);

		F32           maxFootprintRadius = 8.0f;
		F32           maxHeight = 6.0f;
		bool          hasBounds = false;
		Vector3D<F32> boundsMin{};
		Vector3D<F32> boundsMax{};
		for (const Submodel& submodel : model->GetSubmodels())
		{
			if (!submodel.mesh)
			{
				continue;
			}

			const Vector3D<F32> center = submodel.mesh->GetBoundsCenter();
			const Vector3D<F32> extents = submodel.mesh->GetBoundsExtents();
			const Vector3D<F32> scale(
				std::abs(submodel.localScale.GetX()),
				std::abs(submodel.localScale.GetY()),
				std::abs(submodel.localScale.GetZ()));
			const Vector3D<F32> subMin(
				submodel.localPosition.GetX() + (center.GetX() - extents.GetX()) * scale.GetX(),
				submodel.localPosition.GetY() + (center.GetY() - extents.GetY()) * scale.GetY(),
				submodel.localPosition.GetZ() + (center.GetZ() - extents.GetZ()) * scale.GetZ());
			const Vector3D<F32> subMax(
				submodel.localPosition.GetX() + (center.GetX() + extents.GetX()) * scale.GetX(),
				submodel.localPosition.GetY() + (center.GetY() + extents.GetY()) * scale.GetY(),
				submodel.localPosition.GetZ() + (center.GetZ() + extents.GetZ()) * scale.GetZ());

			if (!hasBounds)
			{
				boundsMin = subMin;
				boundsMax = subMax;
				hasBounds = true;
			}
			else
			{
				boundsMin = Vector3D<F32>::Min(boundsMin, subMin);
				boundsMax = Vector3D<F32>::Max(boundsMax, subMax);
			}

			const F32 extentX = std::max(std::abs(subMin.GetX()), std::abs(subMax.GetX()));
			const F32 extentZ = std::max(std::abs(subMin.GetZ()), std::abs(subMax.GetZ()));
			maxFootprintRadius = std::max(maxFootprintRadius, std::hypot(extentX, extentZ));
			maxHeight = std::max(maxHeight, subMax.GetY());
		}

		const Vector3D<F32> colliderCenter = hasBounds ? (boundsMin + boundsMax) * 0.5f : Vector3D<F32>(0.0f, 5.0f, 0.0f);
		const Vector3D<F32> colliderSize = hasBounds ? (boundsMax - boundsMin) : Vector3D<F32>(10.0f, 10.0f, 10.0f);

		prototypes.push_back(
			BuildingPrototype{
				.model = model,
				.lod1Mesh = lod1Mesh,
				.lod2Mesh = lod2Mesh,
				.footprintRadius = maxFootprintRadius,
				.clearanceRadius = maxFootprintRadius + BUILDING_SPACING_PADDING,
				.height = maxHeight,
				.colliderCenter = colliderCenter,
				.colliderSize = colliderSize });
	}

	if (prototypes.empty())
	{
		return;
	}

	std::vector<OccupiedCircle> occupiedZones;
	occupiedZones.reserve(1 + reservedPositions.size() + buildingCount);
	occupiedZones.push_back(OccupiedCircle{ .x = 0.0f, .z = 0.0f, .radius = PLAYER_CLEARANCE_RADIUS });
	for (const Vector3D<F32>& reserved : reservedPositions)
	{
		occupiedZones.push_back(
			OccupiedCircle{ .x = reserved.GetX(), .z = reserved.GetZ(), .radius = ENEMY_CLEARANCE_RADIUS });
	}

	const F32 halfWidth = terrain->GetLocalWidth() * TERRAIN_USAGE_RATIO * 0.5f;
	const F32 halfDepth = terrain->GetLocalDepth() * TERRAIN_USAGE_RATIO * 0.5f;

	for (USize index = 0; index < buildingCount; ++index)
	{
		const BuildingPrototype& prototype = prototypes[index % prototypes.size()];
		const F32                maxX = halfWidth - prototype.clearanceRadius;
		const F32                maxZ = halfDepth - prototype.clearanceRadius;
		if (maxX <= 0.0f || maxZ <= 0.0f)
		{
			continue;
		}

		for (U32 attempt = 0; attempt < MAX_PLACEMENT_ATTEMPTS; ++attempt)
		{
			const F32 candidateX = Random::RandFloat(-maxX, maxX);
			const F32 candidateZ = Random::RandFloat(-maxZ, maxZ);

			bool overlaps = false;
			for (const OccupiedCircle& zone : occupiedZones)
			{
				const F32 deltaX = candidateX - zone.x;
				const F32 deltaZ = candidateZ - zone.z;
				const F32 minDistance = prototype.clearanceRadius + zone.radius;
				if (deltaX * deltaX + deltaZ * deltaZ < minDistance * minDistance)
				{
					overlaps = true;
					break;
				}
			}

			if (overlaps)
			{
				continue;
			}

			const Vector3D<F32> candidateGround(candidateX, 0.0f, candidateZ);
			if (terrain->SampleNormalAtWorldPosition(candidateGround).GetY() < MIN_BUILDING_NORMAL_Y)
			{
				continue;
			}

			const F32 centerY = terrain->SampleHeightAtWorldPosition(candidateGround);
			const F32 sampleRadius = prototype.footprintRadius * 0.65f;
			F32       minCornerY = centerY;
			minCornerY = std::min(
				minCornerY,
				terrain->SampleHeightAtWorldPosition(Vector3D<F32>(candidateX + sampleRadius, 0.0f, candidateZ)));
			minCornerY = std::min(
				minCornerY,
				terrain->SampleHeightAtWorldPosition(Vector3D<F32>(candidateX - sampleRadius, 0.0f, candidateZ)));
			minCornerY = std::min(
				minCornerY,
				terrain->SampleHeightAtWorldPosition(Vector3D<F32>(candidateX, 0.0f, candidateZ + sampleRadius)));
			minCornerY = std::min(
				minCornerY,
				terrain->SampleHeightAtWorldPosition(Vector3D<F32>(candidateX, 0.0f, candidateZ - sampleRadius)));

			const F32             embedDepth = std::min(std::max(0.0f, centerY - minCornerY), prototype.height * 0.30f);
			const F32             groundY = centerY - embedDepth - 0.15f;
			const Quaternion<F32> rotation = Quaternion<F32>::Euler(0.0f, Random::RandFloat(0.0f, 360.0f), 0.0f);

			if (Actor* building = Instantiate(prototype.model, Vector3D<F32>(candidateX, groundY, candidateZ), rotation))
			{
				building->SetName(std::format("Building {}", index + 1));
				building->SetTag("Building");
				building->SetLayer(BUILDING_LAYER);

				const auto attachBuildingLods = [&](auto& self, Transform* node) -> void
				{
					if (MeshRenderer* renderer = node->GetOwner()->GetComponent<MeshRenderer>())
					{
						renderer->AddLODLevel(prototype.lod1Mesh, BUILDING_LOD1_MAX_SCREEN_HEIGHT);
						renderer->AddLODLevel(prototype.lod2Mesh, BUILDING_LOD2_MAX_SCREEN_HEIGHT);
						renderer->SetCullScreenHeightRatio(BUILDING_CULL_SCREEN_HEIGHT);
					}

					for (Transform* child : node->GetChildren())
					{
						self(self, child);
					}
				};
				attachBuildingLods(attachBuildingLods, building->GetTransform());

				BoxCollider* collider = building->AddComponent<BoxCollider>();
				collider->SetCenter(prototype.colliderCenter);
				collider->SetSize(prototype.colliderSize);

				constexpr I32    BUILDING_MAX_HEALTH = 999;
				HealthComponent* health = building->AddComponent<HealthComponent>();
				health->InitializeHealth(BUILDING_MAX_HEALTH);
				health->OnDead().AddListener(
					[this, building]()
					{
						OnBuildingDead(building);
					});

				occupiedZones.push_back(
					OccupiedCircle{ .x = candidateX, .z = candidateZ, .radius = prototype.clearanceRadius });
			}

			break;
		}
	}
}

void World_LevelBase::HudGauge::Update(F32 remainingSeconds, F32 totalDuration)
{
	if (totalDuration <= 0.0f)
	{
		SetActive(false);
		return;
	}

	if (remainingSeconds <= 0.0f)
	{
		if (transition.GetState() != TransitionState::IDLE)
		{
			UpdateRatio(1.0f);
			SetActive(false);
		}

		return;
	}

	UpdateRatio(1.0f - remainingSeconds / totalDuration);
	SetActive(true);
}

void World_LevelBase::HudGauge::UpdateRatio(F32 ratio) const noexcept
{
	if (!backgroundActor || !fillActor || !frameActor || backgroundActor->IsDestroyed() ||
		fillActor->IsDestroyed() || frameActor->IsDestroyed())
	{
		return;
	}

	const F32 clampedRatio = std::clamp(ratio, 0.0f, 1.0f);
	backgroundActor->SetEnabled(true);
	frameActor->SetEnabled(true);
	if (labelActor && !labelActor->IsDestroyed())
	{
		labelActor->SetEnabled(true);
	}

	if (clampedRatio <= 0.0f)
	{
		fillActor->SetEnabled(false);
		return;
	}

	const F32 fillWidth = width * clampedRatio;
	const F32 fillCenterX = left + INNER_LEFT_RATIO * width * (1.0f - clampedRatio) + fillWidth * 0.5f;

	Transform* fillTransform = fillActor->GetTransform();
	fillTransform->SetLocalPosition(Vector3D<F32>(fillCenterX, centerY, 0.0f));
	fillTransform->SetLocalScale(Vector3D<F32>(fillWidth, height, 1.0f));
	fillActor->SetEnabled(true);
}

void World_LevelBase::HudGauge::SetActive(bool active) noexcept
{
	const TransitionState STATE = transition.GetState();
	const bool           isOpeningOrOpen = STATE == TransitionState::OPEN || STATE == TransitionState::OPEN_COMPLETE;
	if (active == isOpeningOrOpen)
	{
		return;
	}

	if (active)
	{
		transition.Open();
		return;
	}

	transition.Close();
}

void World_LevelBase::HudGauge::UpdateTransition(SystemContext& context)
{
	if (!transition.IsPlaying())
	{
		return;
	}

	transition.Update(context);
	if (transition.GetState() == TransitionState::CLOSE_COMPLETE)
	{
		SetVisible(false);
		transition.Reset();
		return;
	}

	const F32 OPACITY = transition.GetEvaluatedProgress();

	const auto setImageOpacity = [OPACITY](Actor* actor, F32 baseOpacity)
	{
		if (!actor || actor->IsDestroyed())
		{
			return;
		}

		if (ImageView* image = actor->GetComponent<ImageView>())
		{
			ColorRGBA<F32> color = image->GetColor();
			color.SetA(baseOpacity * OPACITY);
			image->SetColor(color);
		}
	};

	setImageOpacity(backgroundActor, GAUGE_BACKGROUND_OPACITY);
	setImageOpacity(fillActor, fillOpacity);
	setImageOpacity(frameActor, 1.0f);

	if (!labelActor || labelActor->IsDestroyed())
	{
		return;
	}

	if (TextView* label = labelActor->GetComponent<TextView>())
	{
		label->SetColor(ColorRGBA<F32>(1.0f, 1.0f, 1.0f, OPACITY));
	}
}

void World_LevelBase::HudGauge::SetVisible(bool visible) const noexcept
{
	if (backgroundActor && !backgroundActor->IsDestroyed())
	{
		backgroundActor->SetEnabled(visible);
	}

	if (fillActor && !fillActor->IsDestroyed())
	{
		fillActor->SetEnabled(visible);
	}

	if (frameActor && !frameActor->IsDestroyed())
	{
		frameActor->SetEnabled(visible);
	}

	if (labelActor && !labelActor->IsDestroyed())
	{
		labelActor->SetEnabled(visible);
	}
}

World_LevelBase::HudGauge* World_LevelBase::CreateHudGauge(
	const SystemContext&  context,
	AssetSubsystem*       assets,
	USize                 row,
	std::string_view      namePrefix,
	const ColorRGBA<F32>& fillColor,
	std::string_view      labelText,
	F32                   extraOffsetY)
{
	constexpr F32 GAUGE_WIDTH = 256.0f;
	constexpr F32 GAUGE_HEIGHT = 32.0f;
	constexpr F32 GAUGE_ROW_GAP = 8.0f;
	constexpr F32 GAUGE_BASE_Y = 180.0f;
	constexpr F32 LABEL_HEIGHT = 22.0f;
	constexpr F32 LABEL_GAP = 4.0f;
	constexpr F32 LABEL_FONT_SIZE = 18.0f;

	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	const Display* display = displays->GetDisplay(0);
	if (!display)
	{
		return nullptr;
	}

	const TextureAsset*  backgroundTexture = assets->LoadAsset<TextureAsset>("Content/Textures/HUDGaugeBackground.dds");
	const TextureAsset*  frameTexture = assets->LoadAsset<TextureAsset>("Content/Textures/HUDGaugeFrame.dds");
	const MaterialAsset* uiMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/ImageUI.tukmat");
	if (!backgroundTexture || !frameTexture || !uiMaterial)
	{
		return nullptr;
	}

	const F32 gaugeCenterX = 0.0f;
	const F32 gaugeLeft = gaugeCenterX - GAUGE_WIDTH * 0.5f;
	const F32 gaugeCenterY = GAUGE_BASE_Y + static_cast<F32>(row) * (GAUGE_HEIGHT + GAUGE_ROW_GAP) + extraOffsetY;

	const auto createLayer = [&](std::string_view suffix, const TextureAsset* texture, const ColorRGBA<F32>& color)
	{
		Actor* layerActor = Instantiate();
		layerActor->SetName(std::format("{} {}", namePrefix, suffix));

		Transform* layerTransform = layerActor->GetTransform();
		layerTransform->SetLocalPosition(Vector3D<F32>(gaugeCenterX, gaugeCenterY, 0.0f));
		layerTransform->SetLocalRotation(Quaternion<F32>{});
		layerTransform->SetLocalScale(Vector3D<F32>(GAUGE_WIDTH, GAUGE_HEIGHT, 1.0f));

		ImageView* imageView = layerActor->AddComponent<ImageView>();
		imageView->SetImage(texture);
		imageView->SetMaterial(uiMaterial);
		imageView->SetColor(color);
		return layerActor;
	};

	Actor* labelActor = nullptr;
	if (!labelText.empty())
	{
		const F32 labelCenterY = gaugeCenterY - GAUGE_HEIGHT * 0.5f - LABEL_GAP - LABEL_HEIGHT * 0.5f;

		labelActor = Instantiate();
		labelActor->SetName(std::format("{} Label", namePrefix));

		Transform* labelTransform = labelActor->GetTransform();
		labelTransform->SetLocalPosition(Vector3D<F32>(gaugeCenterX, labelCenterY, 0.0f));
		labelTransform->SetLocalRotation(Quaternion<F32>{});
		labelTransform->SetLocalScale(Vector3D<F32>(GAUGE_WIDTH, LABEL_HEIGHT, 1.0f));

		TextView* labelView = labelActor->AddComponent<TextView>();
		labelView->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);
		labelView->SetTexture(assets->LoadAsset<TextureAsset>("Content/Fonts/BMHANNAPro_0.dds"));
		labelView->SetFont(assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMHANNAPro.tukfont"));
		labelView->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat"));
		labelView->SetFontSize(LABEL_FONT_SIZE);
		labelView->SetColor(ColorRGBA<F32>::GetWhite());
		labelView->SetText(std::string(labelText));
	}

	HudGauge& gauge = hudGauges.emplace_back();
	gauge.backgroundActor = createLayer(
		"Background", backgroundTexture, ColorRGBA<F32>(0.08f, 0.09f, 0.11f, GAUGE_BACKGROUND_OPACITY));
	gauge.fillActor = createLayer("Fill", backgroundTexture, fillColor);
	gauge.frameActor = createLayer("Frame", frameTexture, ColorRGBA<F32>::GetWhite());
	gauge.labelActor = labelActor;
	gauge.left = gaugeLeft;
	gauge.centerY = gaugeCenterY;
	gauge.width = GAUGE_WIDTH;
	gauge.height = GAUGE_HEIGHT;
	gauge.fillOpacity = fillColor.GetA();
	gauge.transition.SetOpenDuration(0.20f);
	gauge.transition.SetCloseDuration(0.35f);
	gauge.transition.SetCurve(AnimationCurve::SmoothStep(0.0f, 0.0f, 1.0f, 1.0f));
	gauge.SetVisible(false);

	return &gauge;
}

void World_LevelBase::CreateHud(const SystemContext& context, AssetSubsystem* assets)
{
	constexpr USize HEALTH_HUD_ROW = 2;
	constexpr F32   HEALTH_GAUGE_EXTRA_Y = 24.0f;

	constexpr std::string_view TIMER_LABEL = "TIME:";
	constexpr std::string_view FPS_LABEL = "FPS:";
	constexpr F32              TIMER_DEFAULT_LABEL_WIDTH = 96.0f;
	constexpr F32              FPS_DEFAULT_LABEL_WIDTH = 64.0f;
	constexpr F32              FPS_VALUE_WIDTH = 128.0f;
	constexpr F32              TIMER_HEIGHT = 32.0f;
	constexpr F32              TIMER_FONT_SIZE = 26.0f;

	constexpr F32 BANNER_WIDTH = 720.0f;
	constexpr F32 BANNER_HEIGHT = 40.0f;
	constexpr F32 BANNER_OFFSET_Y = -120.0f;
	constexpr F32 BANNER_FONT_SIZE = 28.0f;

	hpGauge = CreateHudGauge(
		context,
		assets,
		HEALTH_HUD_ROW,
		"HP Gauge",
		HEALTH_GAUGE_NORMAL_COLOR,
		HEALTH_GAUGE_LABEL,
		HEALTH_GAUGE_EXTRA_Y);
	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	if (!displays->GetDisplay(0))
	{
		return;
	}

	const TextureAsset*    fontTexture = assets->LoadAsset<TextureAsset>("Content/Fonts/BMHANNAPro_0.dds");
	const BitmapFontAsset* font = assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMHANNAPro.tukfont");
	const MaterialAsset*   textMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat");

	const auto createTextView = [&](std::string_view name, F32 offsetY, F32 width, F32 height, F32 fontSize)
	{
		Actor* actor = Instantiate();
		actor->SetName(name);

		Transform* transform = actor->GetTransform();
		transform->SetLocalPosition(Vector3D<F32>(0.0f, offsetY, 0.0f));
		transform->SetLocalRotation(Quaternion<F32>{});
		transform->SetLocalScale(Vector3D<F32>(width, height, 1.0f));

		TextView* textView = actor->AddComponent<TextView>();
		textView->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);
		textView->SetTexture(fontTexture);
		textView->SetFont(font);
		textView->SetMaterial(textMaterial);
		textView->SetFontSize(fontSize);
		textView->SetColor(ColorRGBA<F32>::GetWhite());
		return textView;
	};

	F32 timerLabelWidth = TIMER_DEFAULT_LABEL_WIDTH;
	F32 fpsLabelWidth = FPS_DEFAULT_LABEL_WIDTH;
	F32 digitWidth = 18.0f;
	F32 colonWidth = 10.0f;
	F32 commaWidth = 10.0f;

	if (font)
	{
		F32 digitAdvance = 0.0f;
		F32 colonAdvance = 0.0f;
		F32 commaAdvance = 0.0f;
		F32 labelAdvance = 0.0f;
		F32 fpsLabelAdvance = 0.0f;

		for (const FontCharacterData& character : font->GetCharacters())
		{
			if (character.unicode < 128)
			{
				const char ascii = static_cast<char>(character.unicode);
				if (TIMER_LABEL.find(ascii) != std::string_view::npos)
				{
					labelAdvance += character.advance;
				}

				if (FPS_LABEL.find(ascii) != std::string_view::npos)
				{
					fpsLabelAdvance += character.advance;
				}
			}

			if (character.unicode >= U'0' && character.unicode <= U'9')
			{
				digitAdvance = std::max(digitAdvance, character.advance);
			}
			else if (character.unicode == U':')
			{
				colonAdvance = character.advance;
			}
			else if (character.unicode == U',')
			{
				commaAdvance = character.advance;
			}
		}

		const F32 POINT_SIZE = font->GetPointSize();
		const F32 FONT_SCALE = POINT_SIZE > 0.0f ? TIMER_FONT_SIZE / POINT_SIZE : 1.0f;

		timerLabelWidth = labelAdvance * FONT_SCALE;
		if (fpsLabelAdvance > 0.0f)
		{
			fpsLabelWidth = fpsLabelAdvance * FONT_SCALE;
		}
		if (digitAdvance > 0.0f)
		{
			digitWidth = digitAdvance * FONT_SCALE;
		}

		if (colonAdvance > 0.0f)
		{
			colonWidth = colonAdvance * FONT_SCALE;
		}

		if (commaAdvance > 0.0f)
		{
			commaWidth = commaAdvance * FONT_SCALE;
		}
	}

	stageTimerLabelTextView = createTextView("Stage Timer Label", 0.0f, timerLabelWidth, TIMER_HEIGHT, TIMER_FONT_SIZE);
	stageTimerLabelTextView->SetHorizontalAlignment(TextHorizontalAlignment::RIGHT);
	stageTimerLabelTextView->SetText(std::string(TIMER_LABEL));

	stageTimerCharWidths = {
		digitWidth, digitWidth, colonWidth,
		digitWidth, digitWidth, commaWidth,
		digitWidth, digitWidth, digitWidth
	};
	for (USize index = 0; index < STAGE_TIMER_CHAR_COUNT; ++index)
	{
		stageTimerCharViews[index] = createTextView(
			std::format("Stage Timer Char {}", index),
			0.0f,
			stageTimerCharWidths[index],
			TIMER_HEIGHT,
			TIMER_FONT_SIZE);
		stageTimerCharViews[index]->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);
	}

	UpdateStageTimerHud(context);

	fpsLabelTextView = createTextView("FPS Label", 0.0f, fpsLabelWidth, TIMER_HEIGHT, TIMER_FONT_SIZE);
	fpsLabelTextView->SetHorizontalAlignment(TextHorizontalAlignment::LEFT);
	fpsLabelTextView->SetText(std::string(FPS_LABEL));

	fpsValueTextView = createTextView("FPS Value", 0.0f, FPS_VALUE_WIDTH, TIMER_HEIGHT, TIMER_FONT_SIZE);
	fpsValueTextView->SetHorizontalAlignment(TextHorizontalAlignment::LEFT);
	fpsValueTextView->SetText("0.0");
	UpdateFpsHud(context);

#ifdef _DEBUG
	constexpr F32 DEBUG_HUD_WIDTH = 320.0f;
	constexpr F32 DEBUG_HUD_ROW_HEIGHT = 22.0f;
	constexpr F32 DEBUG_HUD_FONT_SIZE = 16.0f;
	for (USize index = 0; index < DEBUG_HUD_LINE_COUNT; ++index)
	{
		debugHudTextViews[index] = createTextView(
			std::format("Debug Overlay {}", index + 1),
			0.0f,
			DEBUG_HUD_WIDTH,
			DEBUG_HUD_ROW_HEIGHT,
			DEBUG_HUD_FONT_SIZE);
		debugHudTextViews[index]->SetHorizontalAlignment(TextHorizontalAlignment::LEFT);
	}

	for (USize index = 0; index < DEBUG_STATS_LINE_COUNT; ++index)
	{
		debugStatsTextViews[index] = createTextView(
			std::format("Debug Stats {}", index + 1),
			0.0f,
			DEBUG_HUD_WIDTH + 60.0f,
			DEBUG_HUD_ROW_HEIGHT,
			DEBUG_HUD_FONT_SIZE);
		debugStatsTextViews[index]->SetHorizontalAlignment(TextHorizontalAlignment::LEFT);
		debugStatsTextViews[index]->GetOwner()->SetEnabled(false);
	}

	UpdateDebugOverlayHud(context);
	UpdateDebugStatsHud(context);
#endif

	enemyRemainingTextView = createTextView(
		"Remaining Enemy Text", BANNER_OFFSET_Y, BANNER_WIDTH, BANNER_HEIGHT, BANNER_FONT_SIZE);
	enemyRemainingTextView->GetOwner()->SetEnabled(false);
}

void World_LevelBase::UpdateStageTimerHud(const SystemContext& context)
{
	if (!stageTimerCharViews[0] || stageTimerCharViews[0]->IsDestroyed())
	{
		return;
	}

	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	const Display* display = displays->GetDisplay(0);
	if (!display)
	{
		return;
	}

	constexpr F32 TIMER_MARGIN = 24.0f;
	constexpr F32 TIMER_LABEL_GAP = 8.0f;
	constexpr F32 TIMER_BASE_FONT_SIZE = 26.0f;
	constexpr F32 TIMER_HEIGHT = 32.0f;

	const Vector2D<I32> clientSize = display->GetClientSize();
	const F32           CENTER_Y = TIMER_MARGIN + (TIMER_HEIGHT - static_cast<F32>(clientSize.GetY())) * 0.5f;

	F32 totalValueWidth = 0.0f;
	for (F32 charWidth : stageTimerCharWidths)
	{
		totalValueWidth += charWidth;
	}

	F32 labelWidth = 0.0f;
	if (stageTimerLabelTextView && !stageTimerLabelTextView->IsDestroyed())
	{
		labelWidth = stageTimerLabelTextView->GetTransform()->GetLocalScale().GetX();
	}

	const F32 TOTAL_BLOCK_WIDTH = labelWidth + (labelWidth > 0.0f ? TIMER_LABEL_GAP : 0.0f) + totalValueWidth;
	const F32 BLOCK_LEFT = -TOTAL_BLOCK_WIDTH * 0.5f;

	if (stageTimerLabelTextView && !stageTimerLabelTextView->IsDestroyed())
	{
		const F32 LABEL_CENTER_X = BLOCK_LEFT + labelWidth * 0.5f;
		stageTimerLabelTextView->GetTransform()->SetLocalPosition(Vector3D<F32>(LABEL_CENTER_X, CENTER_Y, 0.0f));
	}

	F32 cursorX = BLOCK_LEFT + labelWidth + (labelWidth > 0.0f ? TIMER_LABEL_GAP : 0.0f);
	for (USize index = 0; index < STAGE_TIMER_CHAR_COUNT; ++index)
	{
		TextView* charView = stageTimerCharViews[index];
		const F32 charWidth = stageTimerCharWidths[index];
		if (charView && !charView->IsDestroyed())
		{
			charView->GetTransform()->SetLocalPosition(Vector3D<F32>(cursorX + charWidth * 0.5f, CENTER_Y, 0.0f));
		}

		cursorX += charWidth;
	}

	constexpr I32 MILLISECONDS_PER_SECOND = 1000;
	constexpr I32 MILLISECONDS_PER_MINUTE = 60 * MILLISECONDS_PER_SECOND;
	constexpr I32 MINUTE_PULSE_DURATION = 1200;
	constexpr I32 CAUTION_WARNING_START = 30 * MILLISECONDS_PER_SECOND;
	constexpr I32 CRITICAL_WARNING_START = 10 * MILLISECONDS_PER_SECOND;
	constexpr I32 TIME_LIMIT = STAGE_TIME_LIMIT_SECONDS * MILLISECONDS_PER_SECOND;

	const I32 REMAINING = std::max(0, static_cast<I32>(std::ceil(stageTimeRemaining * MILLISECONDS_PER_SECOND)));
	const I32 ELAPSED = std::max(0, TIME_LIMIT - REMAINING);
	const I32 MINUTES = REMAINING / MILLISECONDS_PER_MINUTE;
	const I32 SECONDS = REMAINING % MILLISECONDS_PER_MINUTE / MILLISECONDS_PER_SECOND;
	const I32 MILLISECONDS = REMAINING % MILLISECONDS_PER_SECOND;

	const std::string formatted = std::format("{:02}:{:02},{:03}", MINUTES, SECONDS, MILLISECONDS);
	for (USize index = 0; index < STAGE_TIMER_CHAR_COUNT && index < formatted.size(); ++index)
	{
		TextView* charView = stageTimerCharViews[index];
		if (!charView || charView->IsDestroyed())
		{
			continue;
		}

		if (stageTimerLastChars[index] != formatted[index])
		{
			stageTimerLastChars[index] = formatted[index];
			charView->SetText(std::string(1, formatted[index]));
		}
	}

	const auto lerpColor = [](const ColorRGBA<F32>& from, const ColorRGBA<F32>& to, F32 t) noexcept
	{
		const F32 factor = std::clamp(t, 0.0f, 1.0f);
		return ColorRGBA<F32>(
			Mathf::Lerp(from.GetR(), to.GetR(), factor),
			Mathf::Lerp(from.GetG(), to.GetG(), factor),
			Mathf::Lerp(from.GetB(), to.GetB(), factor),
			Mathf::Lerp(from.GetA(), to.GetA(), factor));
	};

	const ColorRGBA<F32> WHITE = ColorRGBA<F32>::GetWhite();
	const ColorRGBA<F32> AMBER(1.0f, 0.78f, 0.30f, 1.0f);
	const ColorRGBA<F32> CORAL(1.0f, 0.44f, 0.32f, 1.0f);
	const ColorRGBA<F32> CRITICAL_RED(1.0f, 0.22f, 0.18f, 1.0f);

	ColorRGBA<F32> timerColor = WHITE;
	F32            fontSize = TIMER_BASE_FONT_SIZE;

	if (REMAINING <= CRITICAL_WARNING_START)
	{
		const F32 remainingSec = static_cast<F32>(REMAINING) / static_cast<F32>(MILLISECONDS_PER_SECOND);
		const F32 pulse = 0.5f - 0.5f * std::cos(remainingSec * 4.0f * std::numbers::pi_v<F32>);
		timerColor = lerpColor(CRITICAL_RED, CORAL, pulse * 0.55f);

		const F32 subSecond = static_cast<F32>(MILLISECONDS) / static_cast<F32>(MILLISECONDS_PER_SECOND);
		const F32 tickBoost = std::pow(subSecond, 4.0f);
		fontSize = TIMER_BASE_FONT_SIZE * (1.0f + 0.10f * tickBoost);
	}
	else if (REMAINING <= CAUTION_WARNING_START)
	{
		const F32 remainingSec = static_cast<F32>(REMAINING) / static_cast<F32>(MILLISECONDS_PER_SECOND);
		const F32 pulse = 0.5f - 0.5f * std::cos(remainingSec * 2.0f * std::numbers::pi_v<F32>);
		timerColor = lerpColor(AMBER, CORAL, pulse);
	}
	else if (ELAPSED >= MILLISECONDS_PER_MINUTE && ELAPSED % MILLISECONDS_PER_MINUTE < MINUTE_PULSE_DURATION)
	{
		const F32 progress =
			static_cast<F32>(ELAPSED % MILLISECONDS_PER_MINUTE) / static_cast<F32>(MINUTE_PULSE_DURATION);
		const F32 glow = std::sin(progress * std::numbers::pi_v<F32>);
		timerColor = lerpColor(WHITE, AMBER, glow);
	}

	for (TextView* charView : stageTimerCharViews)
	{
		if (charView && !charView->IsDestroyed())
		{
			charView->SetColor(timerColor);
			charView->SetFontSize(fontSize);
		}
	}

	if (stageTimerLabelTextView && !stageTimerLabelTextView->IsDestroyed())
	{
		stageTimerLabelTextView->SetColor(lerpColor(WHITE, timerColor, 0.5f));
	}
}

void World_LevelBase::UpdateFpsHud(const SystemContext& context)
{
	if (!fpsLabelTextView || fpsLabelTextView->IsDestroyed() || !fpsValueTextView || fpsValueTextView->IsDestroyed())
	{
		return;
	}

	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	const Display* display = displays->GetDisplay(0);
	if (!display)
	{
		return;
	}

	constexpr F32 FPS_MARGIN = 24.0f;
	constexpr F32 FPS_LABEL_GAP = 8.0f;
	constexpr F32 FPS_HEIGHT = 32.0f;
	constexpr F32 FPS_REFRESH_INTERVAL = 0.25f;

	const Vector2D<I32> clientSize = display->GetClientSize();
	const F32           LEFT_EDGE = -static_cast<F32>(clientSize.GetX()) * 0.5f + FPS_MARGIN;
	const F32           CENTER_Y = FPS_MARGIN + (FPS_HEIGHT - static_cast<F32>(clientSize.GetY())) * 0.5f;
	const F32           LABEL_WIDTH = fpsLabelTextView->GetTransform()->GetLocalScale().GetX();
	const F32           VALUE_WIDTH = fpsValueTextView->GetTransform()->GetLocalScale().GetX();

	fpsLabelTextView->GetTransform()->SetLocalPosition(Vector3D<F32>(LEFT_EDGE + LABEL_WIDTH * 0.5f, CENTER_Y, 0.0f));
	fpsValueTextView->GetTransform()->SetLocalPosition(
		Vector3D<F32>(LEFT_EDGE + LABEL_WIDTH + FPS_LABEL_GAP + VALUE_WIDTH * 0.5f, CENTER_Y, 0.0f));

	const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 deltaTime = time->GetUnscaledDeltaTime();
	if (deltaTime <= 0.0f)
	{
		return;
	}

	fpsAccumulatedTime += deltaTime;
	++fpsAccumulatedFrames;
	if (fpsAccumulatedTime >= FPS_REFRESH_INTERVAL || displayedFps <= 0.0f)
	{
		displayedFps = static_cast<F32>(fpsAccumulatedFrames) / fpsAccumulatedTime;
		fpsAccumulatedTime = 0.0f;
		fpsAccumulatedFrames = 0;
		fpsValueTextView->SetText(std::format("{:.1f}", displayedFps));
	}
}

#ifdef _DEBUG
void World_LevelBase::UpdateDebugOverlayHud(const SystemContext& context)
{
	if (!debugHudTextViews[0] || debugHudTextViews[0]->IsDestroyed())
	{
		return;
	}

	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	const Display* display = displays->GetDisplay(0);
	if (!display)
	{
		return;
	}

	constexpr F32        DEBUG_MARGIN = 24.0f;
	constexpr F32        DEBUG_TOP_OFFSET = 68.0f;
	constexpr F32        DEBUG_ROW_HEIGHT = 22.0f;
	constexpr F32        DEBUG_ROW_STEP = 22.0f;
	const ColorRGBA<F32> ACTIVE_COLOR(0.55f, 1.0f, 0.45f, 0.95f);
	const ColorRGBA<F32> INACTIVE_COLOR(0.78f, 0.80f, 0.84f, 0.78f);

	const Vector2D<I32> clientSize = display->GetClientSize();
	const F32           LEFT_EDGE = -static_cast<F32>(clientSize.GetX()) * 0.5f + DEBUG_MARGIN;
	const F32           HALF_HEIGHT = static_cast<F32>(clientSize.GetY()) * 0.5f;

	const std::array<std::pair<std::string_view, bool>, DEBUG_HUD_LINE_COUNT> entries{
		std::pair<std::string_view, bool>{ "[1] Enemy Ranges", TargetTracker::IsDebugRangeEnabled() },
		std::pair<std::string_view, bool>{ "[2] Mesh LOD", MeshRenderer::IsLODDebugColorEnabled() },
		std::pair<std::string_view, bool>{ "[3] Mesh Bounds", MeshRenderer::IsBoundsGizmoEnabled() },
		std::pair<std::string_view, bool>{ "[4] Colliders", Collider::IsDebugGizmosEnabled() },
		std::pair<std::string_view, bool>{ "[5] Tessellation", MeshRenderer::IsTessellationDebugEnabled() },
		std::pair<std::string_view, bool>{ "[6] Enemy Outline", debugEnemyOutlineEnabled },
		std::pair<std::string_view, bool>{ "[7] AI Aim Lines", TargetTracker::IsDebugAimLineEnabled() },
		std::pair<std::string_view, bool>{ "[8] Render/LOD Stats", debugRenderStatsEnabled },
		std::pair<std::string_view, bool>{ "[9] Projectile Rays", ProjectileController::IsDebugGizmoEnabled() }
	};

	for (USize index = 0; index < DEBUG_HUD_LINE_COUNT; ++index)
	{
		TextView* textView = debugHudTextViews[index];
		if (!textView || textView->IsDestroyed())
		{
			continue;
		}

		const auto& [label, enabled] = entries[index];
		const F32 width = textView->GetTransform()->GetLocalScale().GetX();
		const F32 centerY =
			DEBUG_TOP_OFFSET + static_cast<F32>(index) * DEBUG_ROW_STEP + DEBUG_ROW_HEIGHT * 0.5f - HALF_HEIGHT;

		textView->GetTransform()->SetLocalPosition(Vector3D<F32>(LEFT_EDGE + width * 0.5f, centerY, 0.0f));
		if (index == 4 && enabled)
		{
			const I32 rangePercent = static_cast<I32>(std::lround(MeshRenderer::GetTessellationFrustumScale() * 100.0f));
			textView->SetText(std::format("{}: ON ({}%, Wheel)", label, rangePercent));
		}
		else
		{
			textView->SetText(std::format("{}: {}", label, enabled ? "ON" : "OFF"));
		}

		textView->SetColor(enabled ? ACTIVE_COLOR : INACTIVE_COLOR);
	}
}

void World_LevelBase::UpdateDebugStatsHud(const SystemContext& context)
{
	if (!debugStatsTextViews[0] || debugStatsTextViews[0]->IsDestroyed())
	{
		return;
	}

	for (TextView* textView : debugStatsTextViews)
	{
		if (textView && !textView->IsDestroyed())
		{
			textView->GetOwner()->SetEnabled(debugRenderStatsEnabled);
		}
	}

	if (!debugRenderStatsEnabled)
	{
		return;
	}

	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	const Display* display = displays->GetDisplay(0);
	if (!display)
	{
		return;
	}

	constexpr F32        DEBUG_MARGIN = 24.0f;
	constexpr F32        DEBUG_TOP_OFFSET = 68.0f + static_cast<F32>(DEBUG_HUD_LINE_COUNT) * 22.0f + 10.0f;
	constexpr F32        DEBUG_ROW_HEIGHT = 22.0f;
	constexpr F32        DEBUG_ROW_STEP = 22.0f;
	const ColorRGBA<F32> STATS_COLOR(0.72f, 0.92f, 1.0f, 0.95f);

	const Vector2D<I32>         clientSize = display->GetClientSize();
	const F32                   LEFT_EDGE = -static_cast<F32>(clientSize.GetX()) * 0.5f + DEBUG_MARGIN;
	const F32                   HALF_HEIGHT = static_cast<F32>(clientSize.GetY()) * 0.5f;
	const MeshDebugRenderStats& stats = MeshRenderer::GetDebugRenderStats();

	const std::array<std::string, DEBUG_STATS_LINE_COUNT> lines{
		std::format("Draw: {} | Cull F:{} S:{}", stats.drawnMeshes, stats.frustumCulled, stats.screenCulled),
		std::format("LOD0: {} | LOD1: {} | LOD2+: {}", stats.lod0Count, stats.lod1Count, stats.lod2PlusCount)
	};

	for (USize index = 0; index < DEBUG_STATS_LINE_COUNT; ++index)
	{
		TextView* textView = debugStatsTextViews[index];
		if (!textView || textView->IsDestroyed())
		{
			continue;
		}

		const F32 width = textView->GetTransform()->GetLocalScale().GetX();
		const F32 centerY =
			DEBUG_TOP_OFFSET + static_cast<F32>(index) * DEBUG_ROW_STEP + DEBUG_ROW_HEIGHT * 0.5f - HALF_HEIGHT;

		textView->GetTransform()->SetLocalPosition(Vector3D<F32>(LEFT_EDGE + width * 0.5f, centerY, 0.0f));
		textView->SetText(lines[index]);
		textView->SetColor(STATS_COLOR);
	}
}

void World_LevelBase::RenderEnemyOutlineGizmos(SystemContext& context)
{
	if (!debugEnemyOutlineEnabled || !enemyOutlineVisiblePipeline || !enemyOutlineOccludedPipeline)
	{
		return;
	}

	const Camera* camera = GetRenderCamera();
	if (!camera || camera->GetProjectionType() == CameraProjectionType::ORTHOGRAPHIC)
	{
		return;
	}

	RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>();
	if (!renderSubsystem)
	{
		return;
	}

	GPUCommandBuffer& commandBuffer = renderSubsystem->GetGPUCommandBuffer();
	if (commandBuffer.GetActiveTargetFormat() != DXGI_FORMAT_R8G8B8A8_UNORM)
	{
		return;
	}

	const BoundingFrustum* frustum = GetRenderFrustum();
	const ColorRGBA<F32>   VISIBLE_OUTLINE_COLOR(1.0f, 0.14f, 0.14f, 1.0f);
	const ColorRGBA<F32>   OCCLUDED_OUTLINE_COLOR(1.0f, 0.42f, 0.10f, 1.0f);
	constexpr F32          OUTLINE_SCALE = 1.07f;

	const auto isEnemyHierarchy = [](const Actor* actor) noexcept -> bool
	{
		for (const Transform* cursor = actor ? actor->GetTransform() : nullptr; cursor; cursor = cursor->GetParent())
		{
			const Actor* owner = cursor->GetOwner();
			if (owner && owner->CompareTag("Enemy"))
			{
				return true;
			}
		}

		return false;
	};

	const auto drawOutlinePass = [&](const GPUGraphicsPipeline& pipeline,
									 const GPUMesh&             gpuMesh,
									 const Matrix4x4<F32>&      worldMatrix,
									 const ColorRGBA<F32>&      outlineColor)
	{
		const ObjectConstants objectConstants{ .world = worldMatrix };
		if (!commandBuffer.SetGraphicsConstants(objectConstants))
		{
			return;
		}

		if (!commandBuffer.SetGraphicsConstants(2, outlineColor))
		{
			return;
		}

		commandBuffer.SetGPUGraphicsPipeline(pipeline);
		commandBuffer.SetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		commandBuffer.SetVertexBuffer(0, gpuMesh.GetD3DVertexBufferView());
		commandBuffer.SetIndexBuffer(gpuMesh.GetD3DIndexBufferView());
		commandBuffer.DrawIndexedInstanced(gpuMesh.GetIndexCount(), 1);
	};

	for (const Actor* actor : GetActors())
	{
		if (!actor || !actor->IsEnabled() || actor->IsDestroyed() || !isEnemyHierarchy(actor))
		{
			continue;
		}

		const MeshRenderer* meshRenderer = actor->GetComponent<MeshRenderer>();
		if (!meshRenderer || !meshRenderer->IsEnabled() || meshRenderer->IsDestroyed())
		{
			continue;
		}

		const MeshAsset* mesh = meshRenderer->GetMesh();
		if (!mesh)
		{
			continue;
		}

		const Matrix4x4<F32>& worldMatrix = actor->GetTransform()->GetWorldMatrix();
		if (frustum)
		{
			const BoundingBox localBounds(mesh->GetBoundsCenter(), mesh->GetBoundsExtents());
			if (frustum->IsOutside(localBounds.GetTransformed(worldMatrix)))
			{
				continue;
			}
		}

		const Vector3D<F32>  boundsCenter = mesh->GetBoundsCenter();
		const Matrix4x4<F32> localExpand =
			Matrix4x4<F32>::Translate(-boundsCenter) *
			Matrix4x4<F32>::Scale(Vector3D<F32>(OUTLINE_SCALE, OUTLINE_SCALE, OUTLINE_SCALE)) *
			Matrix4x4<F32>::Translate(boundsCenter);
		const Matrix4x4<F32> outlineWorld = localExpand * worldMatrix;
		const GPUMesh&       gpuMesh = mesh->GetGPUMesh();

		drawOutlinePass(*enemyOutlineVisiblePipeline, gpuMesh, outlineWorld, VISIBLE_OUTLINE_COLOR);
		drawOutlinePass(*enemyOutlineOccludedPipeline, gpuMesh, worldMatrix, OCCLUDED_OUTLINE_COLOR);
	}
}
#endif

void World_LevelBase::ShowHealthGauge()
{
	constexpr F32 HOLD_DURATION = 1.5f;

	healthGaugeDisplayRemaining = HOLD_DURATION;
	hpGauge->SetActive(true);
}

void World_LevelBase::UpdateHealthGauge(const SystemContext& context, bool isRepairing)
{
	if (!hpGauge || hpGauge->transition.GetState() == TransitionState::IDLE)
	{
		return;
	}

	if (healthGaugeDisplayRemaining > 0.0f && !isRepairing)
	{
		const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
		ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

		healthGaugeDisplayRemaining = std::max(0.0f, healthGaugeDisplayRemaining - time->GetDeltaTime());
		if (healthGaugeDisplayRemaining == 0.0f)
		{
			hpGauge->SetActive(false);
		}
	}

	Actor* labelActor = hpGauge->labelActor;
	if (!labelActor || labelActor->IsDestroyed())
	{
		return;
	}

	if (TextView* label = labelActor->GetComponent<TextView>())
	{
		const std::string_view text = isRepairing ? "REPAIRING..." : HEALTH_GAUGE_LABEL;
		if (label->GetText() != text)
		{
			label->SetText(std::string(text));
		}
	}
}

void World_LevelBase::UpdateEnemyRemainingBanner(const SystemContext& context)
{
	if (enemyRemainingDisplayRemaining <= 0.0f || !enemyRemainingTextView || enemyRemainingTextView->IsDestroyed())
	{
		return;
	}

	const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

	enemyRemainingDisplayRemaining = std::max(0.0f, enemyRemainingDisplayRemaining - time->GetDeltaTime());
	if (enemyRemainingDisplayRemaining <= 0.0f)
	{
		if (Actor* bannerActor = enemyRemainingTextView->GetOwner(); bannerActor && !bannerActor->IsDestroyed())
		{
			bannerActor->SetEnabled(false);
		}

		return;
	}

	if (enemyRemainingDisplayRemaining < ENEMY_REMAINING_FADE_DURATION)
	{
		const F32 alpha = std::clamp(enemyRemainingDisplayRemaining / ENEMY_REMAINING_FADE_DURATION, 0.0f, 1.0f);
		enemyRemainingTextView->SetColor(ColorRGBA<F32>(1.0f, 1.0f, 1.0f, alpha));
	}
}

void World_LevelBase::CreateMinimapCamera(const SystemContext& context, AssetSubsystem* assets)
{
	Vector3D<F32> initialPosition(0.0f, MINIMAP_CAMERA_HEIGHT, 0.0f);
	if (const Actor* player = FindActorByTag("Player"); player && !player->IsDestroyed())
	{
		const Vector3D<F32> playerPosition = player->GetTransform()->GetWorldPosition();
		initialPosition.SetX(playerPosition.GetX());
		initialPosition.SetZ(playerPosition.GetZ());
	}

	const Quaternion<F32> topDownRotation =
		Quaternion<F32>::LookRotation(Vector3D<F32>::GetDown(), Vector3D<F32>::GetForward());
	Actor* cameraActor = Instantiate(initialPosition, topDownRotation);
	cameraActor->SetName("Minimap Camera");
	cameraActor->SetTag("Minimap Camera");

	minimapCamera = cameraActor->AddComponent<Camera>();
	minimapCamera->SetProjectionType(CameraProjectionType::ORTHOGRAPHIC);
	minimapCamera->SetOrthoSize(MINIMAP_ORTHO_SIZE);
	minimapCamera->SetNearPlane(MINIMAP_NEAR_PLANE);
	minimapCamera->SetFarPlane(MINIMAP_FAR_PLANE);
	minimapCamera->SetClearColor(ColorRGBA<F32>(0.08f, 0.10f, 0.09f, 1.0f));

	const TextureAsset*    fontTexture = assets->LoadAsset<TextureAsset>("Content/Fonts/BMHANNAPro_0.dds");
	const BitmapFontAsset* font = assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMHANNAPro.tukfont");
	const MaterialAsset*   textMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat");

	minimapCoordinateGlyphAdvances.fill(0.0f);
	if (font && font->GetPointSize() > 0.0f)
	{
		const F32 POINT_SIZE = font->GetPointSize();

		for (const FontCharacterData& character : font->GetCharacters())
		{
			if (character.unicode < minimapCoordinateGlyphAdvances.size())
			{
				minimapCoordinateGlyphAdvances[character.unicode] = character.advance / POINT_SIZE;
			}
		}
	}

	const auto createCoordinateText = [&](std::string_view name, TextHorizontalAlignment alignment)
	{
		Actor* actor = Instantiate();
		actor->SetName(name);

		TextView* view = actor->AddComponent<TextView>();
		view->SetHorizontalAlignment(alignment);
		view->SetTexture(fontTexture);
		view->SetFont(font);
		view->SetMaterial(textMaterial);
		view->SetFontSize(12.0f);
		view->SetColor(ColorRGBA<F32>::GetWhite());
		view->SetEnabled(false);
		return view;
	};

	for (USize axis = 0; axis < MINIMAP_AXIS_LABELS.size(); ++axis)
	{
		minimapCoordinateLabels[axis] = createCoordinateText(
			std::format("Minimap {} Label", MINIMAP_AXIS_LABELS[axis]), TextHorizontalAlignment::RIGHT);
		minimapCoordinateLabels[axis]->SetText(std::string(MINIMAP_AXIS_LABELS[axis]));
		minimapCoordinateValues[axis] = createCoordinateText(
			std::format("Minimap {} Value", MINIMAP_AXIS_LABELS[axis]), TextHorizontalAlignment::LEFT);
	}

	UpdateMinimapCamera(context);
}

void World_LevelBase::UpdateMinimapCamera(const SystemContext& context)
{
	if (!minimapCamera || minimapCamera->IsDestroyed())
	{
		return;
	}

	const Actor* cameraActor = minimapCamera->GetOwner();
	if (!cameraActor || cameraActor->IsDestroyed())
	{
		return;
	}

	const Actor* player = FindActorByTag("Player");
	const bool   hasPlayer = player && !player->IsDestroyed();

	Vector3D<F32> playerPosition{};
	if (hasPlayer)
	{
		playerPosition = player->GetTransform()->GetWorldPosition();
		minimapCamera->GetTransform()->SetWorldPosition(
			Vector3D<F32>(playerPosition.GetX(), MINIMAP_CAMERA_HEIGHT, playerPosition.GetZ()));
	}

	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	const Display* display = displays->GetDisplay(0);
	if (!display)
	{
		return;
	}

	const Vector2D<I32> clientSize = display->GetClientSize();
	const I32           minDimension = std::min(clientSize.GetX(), clientSize.GetY());
	const I32           minimapSize = isMinimapExpanded
		? std::clamp(minDimension * 3 / 8, MINIMAP_EXPANDED_MIN_SIZE, MINIMAP_EXPANDED_MAX_SIZE)
		: std::clamp(minDimension / 4, MINIMAP_MIN_SIZE, MINIMAP_MAX_SIZE);
	const I32           left = std::max(0, clientSize.GetX() - minimapSize - MINIMAP_MARGIN);
	const I32           top = std::max(0, clientSize.GetY() - minimapSize - MINIMAP_MARGIN);
	const I32           right = std::min(clientSize.GetX(), left + minimapSize);
	const I32           bottom = std::min(clientSize.GetY(), top + minimapSize);

	minimapCamera->SetOrthoSize(isMinimapExpanded ? MINIMAP_EXPANDED_ORTHO_SIZE : MINIMAP_ORTHO_SIZE);
	minimapCamera->SetViewport(
		CD3DX12_VIEWPORT(
			static_cast<F32>(left),
			static_cast<F32>(top),
			static_cast<F32>(right - left),
			static_cast<F32>(bottom - top)));
	minimapCamera->SetScissorRect(CD3DX12_RECT(left, top, right, bottom));

	constexpr F32 TEXT_HEIGHT = 18.0f;
	constexpr F32 TOP_GAP = 4.0f;
	constexpr F32 MAX_FONT_SIZE = 12.0f;

	const std::array COORDINATES{ playerPosition.GetX(), playerPosition.GetY(), playerPosition.GetZ() };
	const bool       showCoordinates = hasPlayer && right > left && bottom > top;
	const F32        CELL_WIDTH = static_cast<F32>(right - left) / static_cast<F32>(COORDINATES.size());
	const F32        CELL_PADDING = std::min(3.0f, CELL_WIDTH * 0.1f);
	const F32        VALUE_GAP = std::min(3.0f, CELL_WIDTH * 0.1f);
	const F32        ROW_LEFT = static_cast<F32>(left) - static_cast<F32>(clientSize.GetX()) * 0.5f;
	const F32        TEXT_TOP = std::max(0.0f, static_cast<F32>(top) - TOP_GAP - TEXT_HEIGHT);
	const F32        CENTER_Y = TEXT_TOP + (TEXT_HEIGHT - static_cast<F32>(clientSize.GetY())) * 0.5f;

	const auto measureText = [this](std::string_view text)
	{
		F32 width = 0.0f;

		for (unsigned char character : text)
		{
			if (character < minimapCoordinateGlyphAdvances.size())
			{
				width += minimapCoordinateGlyphAdvances[character];
			}
		}

		return width;
	};

	std::array<std::string, MINIMAP_AXIS_LABELS.size()> coordinateTexts;
	std::array<F32, MINIMAP_AXIS_LABELS.size()>         labelWidths{};
	std::array<F32, MINIMAP_AXIS_LABELS.size()>         valueWidths{};
	F32                                              fontSize = MAX_FONT_SIZE;

	if (showCoordinates)
	{
		const F32 AVAILABLE_WIDTH = CELL_WIDTH - 2.0f * CELL_PADDING - VALUE_GAP;

		for (USize axis = 0; axis < COORDINATES.size(); ++axis)
		{
			coordinateTexts[axis] = std::format("{:.3f}", COORDINATES[axis]);
			labelWidths[axis] = measureText(MINIMAP_AXIS_LABELS[axis]);
			valueWidths[axis] = measureText(coordinateTexts[axis]);
			fontSize = std::min(fontSize, AVAILABLE_WIDTH / std::max(1.0f, labelWidths[axis] + valueWidths[axis]));
		}
	}

	for (USize axis = 0; axis < COORDINATES.size(); ++axis)
	{
		TextView* label = minimapCoordinateLabels[axis];
		TextView* value = minimapCoordinateValues[axis];

		const bool hasLabel = label && !label->IsDestroyed();
		const bool hasValue = value && !value->IsDestroyed();
		if (!hasLabel || !hasValue)
		{
			continue;
		}

		label->SetEnabled(showCoordinates);
		value->SetEnabled(showCoordinates);
		if (!showCoordinates)
		{
			continue;
		}

		const F32 LABEL_WIDTH = std::max(1.0f, labelWidths[axis] * fontSize);
		const F32 VALUE_WIDTH = std::max(1.0f, valueWidths[axis] * fontSize);
		const F32 PAIR_WIDTH = LABEL_WIDTH + VALUE_GAP + VALUE_WIDTH;
		const F32 CELL_LEFT = ROW_LEFT + static_cast<F32>(axis) * CELL_WIDTH;
		const F32 PAIR_LEFT = CELL_LEFT + (CELL_WIDTH - PAIR_WIDTH) * 0.5f;
		const F32 LABEL_X = PAIR_LEFT + LABEL_WIDTH * 0.5f;
		const F32 VALUE_X = PAIR_LEFT + LABEL_WIDTH + VALUE_GAP + VALUE_WIDTH * 0.5f;

		Transform* labelTransform = label->GetTransform();
		Transform* valueTransform = value->GetTransform();

		labelTransform->SetLocalScale(Vector3D<F32>(LABEL_WIDTH, TEXT_HEIGHT, 1.0f));
		labelTransform->SetLocalPosition(Vector3D<F32>(LABEL_X, CENTER_Y, 0.0f));
		valueTransform->SetLocalScale(Vector3D<F32>(VALUE_WIDTH, TEXT_HEIGHT, 1.0f));
		valueTransform->SetLocalPosition(Vector3D<F32>(VALUE_X, CENTER_Y, 0.0f));
		label->SetFontSize(fontSize);
		value->SetFontSize(fontSize);
		value->SetText(std::move(coordinateTexts[axis]));
	}
}

bool World_LevelBase::UpdatePlayerRepair(const SystemContext& context)
{
	Actor* player = FindActorByTag("Player");
	if (!player || player->IsDestroyed())
	{
		return false;
	}

	HealthComponent* health = player->GetComponent<HealthComponent>();
	if (!health || !health->IsAlive())
	{
		return false;
	}

	const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

	const I32 CURRENT_HEALTH = health->GetHealth();
	const I32 MISSING_HEALTH = health->GetMaxHealth() - CURRENT_HEALTH;
	if (MISSING_HEALTH == 0)
	{
		pendingPlayerRepair = 0.0;
		return false;
	}

	if (hpGauge)
	{
		if (hpGauge->transition.GetState() == TransitionState::IDLE)
		{
			hpGauge->UpdateRatio(static_cast<F32>(CURRENT_HEALTH) / static_cast<F32>(health->GetMaxHealth()));
		}

		ShowHealthGauge();
	}

	pendingPlayerRepair = std::min(
		pendingPlayerRepair + time->GetDeltaTime() * PLAYER_REPAIR_HEALTH_PER_SECOND,
		static_cast<F64>(MISSING_HEALTH));
	const I32 RECOVERED_HEALTH = static_cast<I32>(pendingPlayerRepair);
	if (RECOVERED_HEALTH == 0)
	{
		return true;
	}

	pendingPlayerRepair -= RECOVERED_HEALTH;
	health->SetHealth(CURRENT_HEALTH + RECOVERED_HEALTH);
	return RECOVERED_HEALTH < MISSING_HEALTH;
}

void World_LevelBase::ObserveCombatActors()
{
	for (Actor* actor : GetActors())
	{
		if (Character* character = dynamic_cast<Character*>(actor))
		{
			character->OnComponentsReady().AddListener(
				[this](Character* readyActor)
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
		const auto updateHealthGauge = [this](I32 current, I32 max)
		{
			if (!hpGauge)
			{
				return;
			}

			constexpr F32 LOW_HEALTH_RATIO = 0.30f;
			const F32     ratio = max > 0 ? static_cast<F32>(current) / static_cast<F32>(max) : 0.0f;

			hpGauge->UpdateRatio(ratio);
			ShowHealthGauge();

			Actor* fillActor = hpGauge->fillActor;
			if (!fillActor || fillActor->IsDestroyed())
			{
				return;
			}

			if (ImageView* fillView = fillActor->GetComponent<ImageView>())
			{
				fillView->SetColor(ratio <= LOW_HEALTH_RATIO ? HEALTH_GAUGE_LOW_COLOR : HEALTH_GAUGE_NORMAL_COLOR);
			}
		};

		health->OnValueChanged().AddListener(updateHealthGauge);
		health->OnDead().AddListener(
			[this, actor]()
			{
				const Transform* transform = actor->GetTransform();
				Vector3D<F32>    effectPosition = transform->GetWorldPosition();
				if (const BoxCollider* collider = actor->GetComponent<BoxCollider>())
				{
					effectPosition = transform->TransformPoint(collider->GetCenter());
				}

				LeaveDestructionScorch(effectPosition, playerDestructionScorchTexture);
				SpawnDestructionDebris(effectPosition, false, true);
				SpawnDestructionExplosion(effectPosition, false);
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
	playerDeathDelayRemaining = PLAYER_DEATH_GAME_OVER_DELAY;

	for (Actor* actor : GetActors())
	{
		if (PlayerCameraController* camera = actor->GetComponent<PlayerCameraController>())
		{
			camera->SetTarget(nullptr);
		}
	}
}

void World_LevelBase::LeaveDestructionScorch(
	const Vector3D<F32>& position,
	const TextureAsset* scorchTexture)
{
	constexpr F32 DESTRUCTION_SCORCH_SIZE = 24.0f;

	DecalProjector* decals = GetDecalProjector();
	if (!decals || !scorchTexture)
	{
		return;
	}

	const Actor*            cameraActor = FindActorByTag("Main Camera");
	const PhysicsSubsystem* physics = GetSystemContext().GetAppSubsystem<PhysicsSubsystem>();
	if (cameraActor && physics)
	{
		const Transform*    cameraTransform = cameraActor->GetTransform();
		const Vector3D<F32> cameraRight = cameraTransform->GetRight();
		const Vector3D<F32> cameraUp = cameraTransform->GetUp();
		const Vector3D<F32> cameraForward = cameraTransform->GetForward();

		const std::vector<Collider*> nearbyBuildings = physics->OverlapSphere(
			position,
			DESTRUCTION_SCORCH_SIZE * 0.75f,
			LayerMask::FromLayer(BUILDING_LAYER));
		for (Collider* collider : nearbyBuildings)
		{
			if (!collider || collider->IsDestroyed())
			{
				continue;
			}

			decals->ProjectOnMeshOrthographic(
				GetSystemContext(),
				collider->GetOwner(),
				position,
				cameraRight,
				cameraUp,
				cameraForward,
				scorchTexture,
				DESTRUCTION_SCORCH_SIZE);
		}
	}

	constexpr F32 MAX_GROUND_SCORCH_HEIGHT = 4.0f;
	if (const Terrain* terrain = decals->GetComponent<Terrain>(); terrain && terrain->IsValid())
	{
		const F32 heightAboveTerrain = position.GetY() - terrain->SampleHeightAtWorldPosition(position);
		if (heightAboveTerrain > MAX_GROUND_SCORCH_HEIGHT)
		{
			return;
		}
	}

	decals->Project(scorchTexture, position, DESTRUCTION_SCORCH_SIZE);
}

void World_LevelBase::SpawnDestructionDebris(
	const Vector3D<F32>& position,
	bool trackStageClear,
	bool isPlayerDebris)
{
	static constexpr std::array ENEMY_MESH_PATHS{
		"Content/Meshes/EnemyArmorShard_01.tukmesh",
		"Content/Meshes/EnemyArmorShard_02.tukmesh",
		"Content/Meshes/EnemyArmorShard_03.tukmesh"
	};
	static constexpr std::array PLAYER_MESH_PATHS{
		"Content/Meshes/PlayerArmorShard_01.tukmesh",
		"Content/Meshes/PlayerArmorShard_02.tukmesh",
		"Content/Meshes/PlayerArmorShard_03.tukmesh"
	};

	AssetSubsystem* assets = GetSystemContext().GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	const auto&          meshPaths = isPlayerDebris ? PLAYER_MESH_PATHS : ENEMY_MESH_PATHS;
	const MeshAsset*     mesh = assets->LoadAsset<MeshAsset>(meshPaths[enemyCount % meshPaths.size()]);
	const MaterialAsset* material = assets->LoadAsset<MaterialAsset>(
		isPlayerDebris
			? "Content/Materials/PlayerArmorDebrisParticle.tukmat"
			: "Content/Materials/EnemyArmorDebrisParticle.tukmat");
	const ShaderAsset*   compute = assets->LoadAsset<ShaderAsset>("Content/Shaders/ParticlesSimulation.comp.cso");
	if (!mesh || !material || !compute)
	{
		return;
	}

	Actor* effect = Instantiate(position);
	effect->SetName("Destruction Debris");

	ParticleSimulator* simulator = effect->AddComponent<ParticleSimulator>();
	simulator->SetComputeShader(compute);
	simulator->SetMode(ParticleMode::DEBRIS);
	simulator->SetEmissionSettings({
		.particleCount = 112,
		.minLifetime = 0.80f,
		.maxLifetime = 1.65f,
		.burstDuration = 1.65f
	});
	simulator->SetMotionSettings({
		.minSpreadSpeed = 7.0f,
		.maxSpreadSpeed = 28.0f,
		.minRiseSpeed = 5.0f,
		.maxRiseSpeed = 18.0f,
		.gravity = -18.0f
	});
	if (trackStageClear)
	{
		simulator->SetOnComplete(
			[this]()
			{
				--activeEnemyDestructionEffects;
			});
	}

	ParticleRenderer* renderer = effect->AddComponent<ParticleRenderer>();
	renderer->SetMaterial(material);
	renderer->SetMesh(mesh);
	renderer->SetSizeSettings({
		.minSize = 0.20f,
		.maxSize = 0.95f
	});
	renderer->SetAppearanceSettings({
		.startColor = { 1.0f, 1.0f, 1.0f, 1.0f },
		.endColor = { 1.0f, 1.0f, 1.0f, 1.0f },
		.fadeStart = 1.0f,
		.fadeEnd = 1.0f,
		.shrinkDuration = 0.22f
	});
	renderer->SetDebrisSettings({
		.baseSpinSpeed = 5.0f,
		.spinSpeedStep = 1.0f,
		.spinVariants = 7,
		.spinPhaseStep = 2.39996f,
		.secondarySpinScale = 0.71f,
		.ambientLight = 0.95f,
		.diffuseLight = 0.45f,
		.smoothShininess = 32.0f,
		.roughShininess = 4.0f,
		.smoothSpecular = 0.18f,
		.roughSpecular = 0.025f,
		.lightDirection = { 0.36f, 0.8f, -0.48f }
	});

	if (trackStageClear)
	{
		++activeEnemyDestructionEffects;
	}
}

void World_LevelBase::SpawnDestructionExplosion(const Vector3D<F32>& position, bool trackStageClear)
{
	constexpr F32 EXPLOSION_LIGHT_RANGE = 28.0f;

	AssetSubsystem* assets = GetSystemContext().GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	const MaterialAsset* material = assets->LoadAsset<MaterialAsset>("Content/Materials/ExplosionParticle.tukmat");
	const ShaderAsset*   compute = assets->LoadAsset<ShaderAsset>("Content/Shaders/ParticlesSimulation.comp.cso");
	if (!material || !compute)
	{
		return;
	}

	Actor* effect = Instantiate(position);
	effect->SetName("Destruction Explosion");

	ParticleSimulator* simulator = effect->AddComponent<ParticleSimulator>();
	simulator->SetComputeShader(compute);
	simulator->SetMode(ParticleMode::EXPLOSION);
	simulator->SetEmissionSettings({
		.particleCount = 14,
		.minLifetime = 0.60f,
		.maxLifetime = 0.95f,
		.burstDuration = 1.45f,
		.primaryLifetime = 1.15f
	});
	simulator->SetMotionSettings({
		.minSpreadSpeed = 4.0f,
		.maxSpreadSpeed = 8.5f,
		.minRiseSpeed = 2.0f,
		.maxRiseSpeed = 5.5f,
		.gravity = 0.0f,
		.primaryRiseSpeed = 1.8f
	});
	simulator->SetExplosionSettings({
		.sequenceDuration = 0.42f,
		.maxSpawnJitter = 0.05f,
		.minInitialRadius = 2.0f,
		.maxInitialRadius = 5.5f
	});
	if (trackStageClear)
	{
		simulator->SetOnComplete(
			[this]()
			{
				--activeEnemyDestructionEffects;
			});
	}

	ParticleRenderer* renderer = effect->AddComponent<ParticleRenderer>();
	renderer->SetMaterial(material);
	renderer->SetSizeSettings({
		.minSize = 2.8f,
		.maxSize = 6.5f,
		.minInstanceScale = 0.9f,
		.maxInstanceScale = 1.5f,
		.primaryScale = 2.4f
	});
	renderer->SetAppearanceSettings({
		.startColor = { 1.0f, 1.0f, 1.0f, 1.0f },
		.endColor = { 1.0f, 1.0f, 1.0f, 1.0f },
		.fadeStart = 0.76f,
		.fadeEnd = 1.0f
	});
	renderer->SetAnimationSettings({ .smokeFrameEase = 0.0f, .explosionGrowthEnd = 0.75f });

	AttachExplosionLight(effect, EXPLOSION_LIGHT_RANGE);
	if (trackStageClear)
	{
		++activeEnemyDestructionEffects;
	}
}

void World_LevelBase::OnEnemyDead(Actor* actor)
{
	const Transform* transform = actor->GetTransform();
	Vector3D<F32>    position = transform->GetWorldPosition();
	if (const BoxCollider* collider = actor->GetComponent<BoxCollider>())
	{
		position = transform->TransformPoint(collider->GetCenter());
	}

	LeaveDestructionScorch(position, enemyDestructionScorchTexture);
	SpawnDestructionDebris(position, true);
	SpawnDestructionExplosion(position, true);

	actor->Destroy();

	if (enemyCount > 0)
	{
		--enemyCount;
	}

	if (enemyRemainingTextView && !enemyRemainingTextView->IsDestroyed())
	{
		enemyRemainingTextView->SetText(
			std::format("Remaining enemy {}: {}/{}", GetEnemyUnitPluralName(), enemyCount, totalEnemyCount));
		enemyRemainingTextView->SetColor(ColorRGBA<F32>::GetWhite());
		if (Actor* bannerActor = enemyRemainingTextView->GetOwner(); bannerActor && !bannerActor->IsDestroyed())
		{
			bannerActor->SetEnabled(true);
		}

		enemyRemainingDisplayRemaining = ENEMY_REMAINING_DISPLAY_DURATION;
	}
}

void World_LevelBase::OnBuildingDead(Actor* actor)
{
	const Transform*    transform = actor->GetTransform();
	const Vector3D<F32> groundPosition = transform->GetWorldPosition();
	Vector3D<F32>       effectPosition = groundPosition;
	if (const BoxCollider* collider = actor->GetComponent<BoxCollider>())
	{
		effectPosition = transform->TransformPoint(collider->GetCenter());
	}

	LeaveDestructionScorch(groundPosition, impactScorchTexture);
	SpawnDestructionDebris(effectPosition, false);
	SpawnDestructionExplosion(effectPosition, false);
	LOG_INFO("배치 건물 파괴: 이름={}", actor->GetName());

	actor->Destroy();
}
