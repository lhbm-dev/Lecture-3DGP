/**
 * @file
 * @brief 전투 스테이지의 환경 구성, HUD, 입력 및 결과 전환을 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelBase.hpp"

#include <algorithm>
#include <cmath>
#include <format>
#include <numbers>

#include "../Actors/CameraActor.hpp"
#include "../Actors/DirectionalLightActor.hpp"
#include "../Actors/EnemyJet.hpp"
#include "../Actors/ParticleEffectActor.hpp"
#include "../Actors/PlayerJet.hpp"
#include "../Actors/SkyboxActor.hpp"
#include "../Actors/TerrainActor.hpp"

#include "../Components/AutoRepairComponent.hpp"
#include "../Components/EnemyJetController.hpp"
#include "../Components/HealthComponent.hpp"
#include "../Components/MinimapCameraController.hpp"
#include "../Components/JetControllerBase.hpp"
#include "../Components/PlayerBoostTrail.hpp"
#include "../Components/PlayerCameraController.hpp"
#include "../Components/PlayerJetController.hpp"
#include "../Components/PlayerTankController.hpp"
#include "../Components/ProjectileController.hpp"
#include "../Components/TankControllerBase.hpp"
#include "../Components/TargetTracker.hpp"

#include "../Core/MyGame.hpp"

#include "../UI/HudGaugeActor.hpp"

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
	 * @brief 표적 마스크에서 픽셀의 포함 여부를 저장하는 단일 채널 형식.
	 */
	constexpr DXGI_FORMAT FOCUS_MASK_FORMAT = DXGI_FORMAT_R8_UNORM;

	/**
	 * @brief 표적 마스크 패스에 사용할 셰이더를 불러오고 파이프라인을 생성합니다.
	 * @param[in,out] assets 셰이더를 불러올 에셋 서브시스템
	 * @param[in] device 파이프라인을 생성할 그래픽 장치
	 * @param[in] vertexPath 컴파일된 정점 셰이더 경로
	 * @param[in] pixelPath 컴파일된 픽셀 셰이더 경로
	 * @param[in] format 파이프라인의 컬러 타깃 형식
	 * @return 생성한 파이프라인, 셰이더 로드나 생성에 실패하면 빈 값
	 */
	[[nodiscard]] std::optional<GPUGraphicsPipeline> CreateFocusPipeline(
		AssetSubsystem* assets,
		const GPUDevice& device,
		const char* vertexPath,
		const char* pixelPath,
		DXGI_FORMAT format)
	{
		const ShaderAsset* vertex = assets->LoadAsset<ShaderAsset>(vertexPath);
		const ShaderAsset* pixel = assets->LoadAsset<ShaderAsset>(pixelPath);
		if (!vertex || !pixel)
		{
			return std::nullopt;
		}

		auto description = vertex->CreatePipelineDescription(format);
		description.VS = vertex->GetGPUShader().GetD3DBytecode();
		description.PS = pixel->GetGPUShader().GetD3DBytecode();
		auto pipeline = device.CreateGraphicsPipeline(description);
		if (!pipeline)
		{
			LOG_ERROR("표적 테두리 파이프라인을 생성하지 못했습니다 ({}): {}", pixelPath, pipeline.error());
			return std::nullopt;
		}

		return std::move(*pipeline);
	}

	/**
	 * @brief 파괴 그을음의 월드 단위 크기.
	 */
	constexpr F32 DESTRUCTION_SCORCH_SIZE = 24.0f;

	/**
	 * @brief 기체 폭발의 빛이 지면에 닿도록 필요한 추가 범위를 구합니다.
	 * @param[in] actor 파괴된 액터
	 * @param[in] position 폭발 중심의 월드 위치
	 * @return 폭발 중심과 지면의 높이 차, 기체 또는 유효한 지면이 없으면 0
	 */
	[[nodiscard]] F32 GetAircraftExplosionRangeBonus(const Actor* actor, const Vector3D<F32>& position) noexcept
	{
		const bool isAircraft = dynamic_cast<const PlayerJet*>(actor) || dynamic_cast<const EnemyJet*>(actor);
		if (!isAircraft)
		{
			return 0.0f;
		}

		const Actor*   ground = actor->GetWorld()->FindActorByTag("Terrain");
		const Terrain* terrain = ground && ground->IsEnabled() ? ground->GetComponent<Terrain>() : nullptr;
		if (!terrain || !terrain->ContainsWorldPosition(position))
		{
			return 0.0f;
		}

		return std::max(0.0f, position.GetY() - terrain->SampleHeightAtWorldPosition(position));
	}
}

void World_LevelBase::AddImpactScorch(Actor* target, const Ray& ray, F32 markSize)
{
	if (!meshDecalProjector || !target || !impactScorchTexture || target->IsDestroyed())
	{
		return;
	}

	meshDecalProjector->ProjectOnMesh(GetSystemContext(), target, ray, impactScorchTexture, markSize);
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
	minimapController = nullptr;

	impactScorchTexture = assets->LoadAsset<TextureAsset>("Content/Textures/RetroImpactScorch.dds");

	Actor* meshDecalActor = Instantiate();
	meshDecalActor->SetName("Mesh Decal Projector");
	meshDecalProjector = meshDecalActor->AddComponent<DecalProjector>();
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

		focusMaskPipeline = CreateFocusPipeline(
			assets,
			renderer->GetGPUDevice(),
			"Content/Shaders/FocusTargetMask.vert.cso",
			"Content/Shaders/FocusTargetMask.frag.cso",
			FOCUS_MASK_FORMAT);
		focusOutlinePipeline = CreateFocusPipeline(
			assets,
			renderer->GetGPUDevice(),
			"Content/Shaders/FocusTargetOutline.vert.cso",
			"Content/Shaders/FocusTargetOutline.frag.cso",
			DXGI_FORMAT_R8G8B8A8_UNORM);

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

	totalEnemyCount = CreateLevel(context);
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

			minimapController->ToggleExpanded(GetSystemContext());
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

	RegisterDebugToggle(
		input,
		DEBUG_ENEMY_RANGE_ACTION_NAME,
		KeyCode::D1,
		[]()
		{
			const bool enabled = !TargetTracker::IsDebugRangeEnabled();
			TargetTracker::SetDebugRangeEnabled(enabled);
			LOG_INFO("디버그 적군 반경 기즈모: {}", enabled ? "켜짐" : "꺼짐");
		});
	RegisterDebugToggle(
		input,
		DEBUG_LOD_ACTION_NAME,
		KeyCode::D2,
		[]()
		{
			const bool enabled = !MeshRenderer::IsLODDebugColorEnabled();
			MeshRenderer::SetLODDebugColorEnabled(enabled);
			LOG_INFO("디버그 메시 LOD 색상 표시: {}", enabled ? "켜짐" : "꺼짐");
		});
	RegisterDebugToggle(
		input,
		DEBUG_MESH_BOUNDS_ACTION_NAME,
		KeyCode::D3,
		[]()
		{
			const bool enabled = !MeshRenderer::IsBoundsGizmoEnabled();
			MeshRenderer::SetBoundsGizmoEnabled(enabled);
			LOG_INFO("디버그 메시 경계 기즈모: {}", enabled ? "켜짐" : "꺼짐");
		});
	RegisterDebugToggle(
		input,
		DEBUG_COLLIDER_ACTION_NAME,
		KeyCode::D4,
		[]()
		{
			const bool enabled = !Collider::IsDebugGizmosEnabled();
			Collider::SetDebugGizmosEnabled(enabled);
			LOG_INFO("디버그 충돌체 기즈모: {}", enabled ? "켜짐" : "꺼짐");
		});
	RegisterDebugToggle(
		input,
		DEBUG_TESSELLATION_ACTION_NAME,
		KeyCode::D5,
		[]()
		{
			const bool enabled = !MeshRenderer::IsTessellationDebugEnabled();
			MeshRenderer::SetTessellationDebugEnabled(enabled);
			LOG_INFO("디버그 테셀레이션 와이어프레임: {}", enabled ? "켜짐" : "꺼짐");
		});
	RegisterDebugToggle(
		input,
		DEBUG_ENEMY_OUTLINE_ACTION_NAME,
		KeyCode::D6,
		[this]()
		{
			debugEnemyOutlineEnabled = !debugEnemyOutlineEnabled;
			LOG_INFO("디버그 적군 외곽선(투시): {}", debugEnemyOutlineEnabled ? "켜짐" : "꺼짐");
		});
	RegisterDebugToggle(
		input,
		DEBUG_AI_AIM_ACTION_NAME,
		KeyCode::D7,
		[]()
		{
			const bool enabled = !TargetTracker::IsDebugAimLineEnabled();
			TargetTracker::SetDebugAimLineEnabled(enabled);
			LOG_INFO("디버그 AI 추적·조준선: {}", enabled ? "켜짐" : "꺼짐");
		});
	RegisterDebugToggle(
		input,
		DEBUG_RENDER_STATS_ACTION_NAME,
		KeyCode::D8,
		[this]()
		{
			debugRenderStatsEnabled = !debugRenderStatsEnabled;
			LOG_INFO("디버그 렌더·LOD 통계: {}", debugRenderStatsEnabled ? "켜짐" : "꺼짐");
		});
	RegisterDebugToggle(
		input,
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
	minimapController->Refresh(context);
	UpdateEnemyRemainingBanner(context);

	const bool isStageUnresolved = !isGameOver && !resultWorld && !hasPlayerDied;
	if (isStageUnresolved && totalEnemyCount != 0)
	{
		const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
		ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

		stageTimeRemaining = std::max(0.0, stageTimeRemaining - time->GetDeltaTime());
		UpdateCelestialEnvironment();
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
	const Actor* player = FindActorByTag("Player");
	const KeyCode REPAIR_KEY = dynamic_cast<const PlayerJet*>(player) ? KeyCode::T : KeyCode::R;
	if (isStageInProgress && !hasStageTimedOut && input->IsKeyHeld(REPAIR_KEY))
	{
		isRepairing = UpdatePlayerRepair(context);
	}

	UpdateHealthGauge(context, isRepairing);

	const bool hasStageEnded = !isStageInProgress || hasStageTimedOut;
	for (HudGaugeActor* gauge : hudGauges)
	{
		if (hasStageEnded && gauge != hpGauge)
		{
			gauge->SetActive(false);
		}

		gauge->UpdateTransition(context);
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
	focusMask.reset();
	focusMaskPipeline.reset();
	focusOutlinePipeline.reset();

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
	minimapController = nullptr;
	minimapShadowPipeline.reset();
	celestialEnvironment.reset();
	meshDecalProjector = nullptr;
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

	const PlayerBoostTrail* afterimage = player->GetComponent<PlayerBoostTrail>();
	if (afterimage && afterimage->IsEnabled())
	{
		afterimage->Draw(context);
	}
}

void World_LevelBase::OnRenderOverlay(SystemContext& context)
{
	const Camera* camera = GetRenderCamera();
	Actor* mainCamera = FindActorByTag("Main Camera");
	const bool IS_MAIN_CAMERA = camera && mainCamera && camera == mainCamera->GetComponent<Camera>();
	PlayerCameraController* cameraController = IS_MAIN_CAMERA ? mainCamera->GetComponent<PlayerCameraController>() : nullptr;
	const Actor* player = FindActorByTag("Player");
	const Actor* focus = nullptr;
	if (const PlayerJetController* jetController = player ? player->GetComponent<PlayerJetController>() : nullptr)
	{
		focus = jetController->GetFocusTarget();
	}
	else if (const PlayerTankController* tankController = player ? player->GetComponent<PlayerTankController>() : nullptr)
	{
		focus = tankController->GetFocusTarget();
	}

	if (cameraController && cameraController->IsEnabled())
	{
		if (focus)
		{
			const BoxCollider* collider = focus->GetComponent<BoxCollider>();
			const Vector3D<F32> POSITION = collider ? collider->GetWorldBox().GetCenter() :
				focus->GetTransform()->GetWorldPosition();
			cameraController->DrawFocusMarker(context, camera, &POSITION);
		}
		else
		{
			cameraController->DrawFocusMarker(context, camera, nullptr);
		}
	}
#ifdef _DEBUG
	RenderEnemyOutlineGizmos(context);
#endif

	if (focus)
	{
		RenderFocusTargetOutline(context, focus);
	}

	const Camera* minimapCamera = minimapController ? minimapController->GetCamera() : nullptr;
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

Terrain* World_LevelBase::CreateTerrain(
	AssetSubsystem*              assets,
	const std::filesystem::path& terrainPath,
	const std::filesystem::path& materialPath)
{
	ASSERT_FMT(assets, "지형 에셋을 불러올 AssetSubsystem을 찾을 수 없습니다.");

	const TerrainAsset* terrainAsset = assets->LoadAsset<TerrainAsset>(terrainPath);
	ASSERT_FMT(terrainAsset, "스테이지 지형을 불러오지 못했습니다: {}", terrainPath.generic_string());

	TerrainActor* terrainActor = Instantiate<TerrainActor>();
	terrainActor->SetName("Terrain");
	terrainActor->SetTerrainAsset(terrainAsset);
	terrainActor->SetMaterialPath(materialPath);
	terrainActor->SetColliderEnabled(true);

	Terrain* terrain = terrainActor->GetTerrain();
	ASSERT_FMT(terrain->IsValid(), "스테이지 지형이 유효하지 않습니다: {}", terrainPath.generic_string());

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

PlayerCameraController* World_LevelBase::CreatePlayerCamera(F32 height)
{
	CameraActor* cameraActor = Instantiate<CameraActor>();
	cameraActor->SetName("Camera");
	cameraActor->GetTransform()->SetLocalPosition(Vector3D<F32>(0.0f, height, -10.0f));
	cameraActor->GetTransform()->SetLocalRotation(Quaternion<F32>{});
	cameraActor->SetClearColor(ColorRGBA<F32>::GetBlue());
	cameraActor->SetFarPlane(1500.0f);
	cameraActor->SetPlayerCameraEnabled(true);
	cameraActor->SetMissingDisplayMessage("스테이지를 표시할 디스플레이가 없습니다.");

	// 카메라는 부착 시 등록되므로 미니맵 카메라보다 먼저 부착합니다.
	static_cast<void>(cameraActor->GetCamera());
	return cameraActor->GetPlayerCameraController();
}

SkyboxActor* World_LevelBase::CreateSkybox(
	std::string_view name,
	const std::filesystem::path& cubemapPath)
{
	const bool   isCloudLayer = name == "Skybox Cloud" || cubemapPath.filename() == "RetroCloudLayer.dds";
	SkyboxActor* skybox = Instantiate<SkyboxActor>();
	skybox->SetName(name);
	skybox->SetCubemapPath(cubemapPath);
	skybox->SetInitialYaw(isCloudLayer ? INITIAL_CLOUD_YAW : 0.0f);
	skybox->SetYawSpeed(isCloudLayer ? CLOUD_YAW_SPEED : 0.0f);
	skybox->SetUseUnscaledTime(false);
	return skybox;
}

void World_LevelBase::CreateCelestialEnvironment(
	SkyboxActor* skybox,
	SkyboxRenderer* transitionSky,
	const Vector3D<F32>& localDirection,
	const Vector3D<F32>& orbitCenter,
	F32 orbitRadius,
	const ColorRGBA<F32>& color,
	F32 intensity,
	const ColorRGBA<F32>& ambientColor)
{
	constexpr F32 RADIANS_TO_DEGREES = 180.0f / std::numbers::pi_v<F32>;
	const F32     risingPitch = std::atan2(localDirection.GetY(), localDirection.GetZ()) * RADIANS_TO_DEGREES;
	skybox->SetInitialPitch(risingPitch);

	DirectionalLightActor* light = Instantiate<DirectionalLightActor>();
	light->SetName("Directional Light");
	light->GetLight()->SetDirection(Vector3D<F32>::GetForward());
	light->SetColor(color);
	light->SetAmbientColor(ambientColor);

	celestialEnvironment = CelestialEnvironment{
		.skybox = skybox,
		.transitionSky = transitionSky,
		.light = light,
		.localDirection = localDirection.GetNormalized(),
		.orbitCenter = orbitCenter,
		.orbitRadius = orbitRadius,
		.risingPitch = risingPitch,
		.intensity = intensity
	};
	UpdateCelestialEnvironment();
}

void World_LevelBase::UpdateCelestialEnvironment()
{
	if (!celestialEnvironment)
	{
		return;
	}

	constexpr F32 ORBIT_DEGREES = 180.0f;
	constexpr F32 SKY_TRANSITION_SECONDS = 30.0f;
	constexpr F32 FULL_LIGHT_ELEVATION_SINE = 0.15f;
	const F32     elapsed = static_cast<F32>(STAGE_TIME_LIMIT_SECONDS - stageTimeRemaining);
	const F32     remaining = static_cast<F32>(stageTimeRemaining);
	const F32     orbitProgress = elapsed / STAGE_TIME_LIMIT_SECONDS;
	const auto&   environment = *celestialEnvironment;
	const auto    rotation = Quaternion<F32>::Euler(
		environment.risingPitch - ORBIT_DEGREES * orbitProgress,
		0.0f,
		0.0f);
	const auto    toCelestial = rotation * environment.localDirection;

	environment.skybox->GetTransform()->SetLocalRotation(rotation);
	Transform* lightTransform = environment.light->GetTransform();
	lightTransform->SetWorldPosition(environment.orbitCenter + toCelestial * environment.orbitRadius);
	lightTransform->LookAt(environment.orbitCenter);

	const F32 elevation = std::clamp(toCelestial.GetY() / FULL_LIGHT_ELEVATION_SINE, 0.0f, 1.0f);
	environment.light->SetIntensity(environment.intensity * elevation * elevation * (3.0f - 2.0f * elevation));

	const F32 blend = std::clamp(std::min(elapsed, remaining) / SKY_TRANSITION_SECONDS, 0.0f, 1.0f);
	const F32 alpha = blend * blend * (3.0f - 2.0f * blend);
	environment.transitionSky->SetColor({ 1.0f, 1.0f, 1.0f, alpha });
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

void World_LevelBase::AttachHierarchyLODs(
	Actor* actor,
	const MeshAsset* lod1,
	const MeshAsset* lod2,
	F32 lod1Ratio,
	F32 lod2Ratio,
	F32 cullRatio) const
{
	for (MeshRenderer* renderer : actor->GetComponentsInChildren<MeshRenderer>(true))
	{
		renderer->AddLODLevel(lod1, lod1Ratio);
		renderer->AddLODLevel(lod2, lod2Ratio);
		if (cullRatio > 0.0f)
		{
			renderer->SetCullScreenHeightRatio(cullRatio);
		}
	}
}

void World_LevelBase::PopulateBuildings(
	AssetSubsystem*                assets,
	const Terrain*                 terrain,
	std::span<const Vector3D<F32>> reservedPositions,
	USize                          buildingCount)
{
	if (buildingCount == 0)
	{
		return;
	}

	ASSERT_FMT(assets, "건물 에셋을 불러올 AssetSubsystem을 찾을 수 없습니다.");
	ASSERT_FMT(terrain && terrain->IsValid(), "건물을 배치할 스테이지 지형이 유효하지 않습니다.");

	const auto prototypes = LoadBuildingPrototypes(assets);
	if (prototypes.empty())
	{
		Logger::LogWarning("사용할 수 있는 건물 모델이 없어 스테이지 건물 배치를 생략합니다.");
		return;
	}

	constexpr F32 PLAYER_CLEARANCE_RADIUS = 24.0f;
	constexpr F32 ENEMY_CLEARANCE_RADIUS = 16.0f;
	constexpr F32 TERRAIN_USAGE_RATIO = 0.72f;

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
		const auto position = FindBuildingPosition(terrain, prototype, occupiedZones, halfWidth, halfDepth);
		if (!position)
		{
			continue;
		}

		if (SpawnBuilding(prototype, *position, index))
		{
			occupiedZones.push_back(OccupiedCircle{
				.x = position->GetX(),
				.z = position->GetZ(),
				.radius = prototype.clearanceRadius });
		}
	}
}

std::vector<World_LevelBase::BuildingPrototype> World_LevelBase::LoadBuildingPrototypes(AssetSubsystem* assets) const
{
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

	std::vector<BuildingPrototype> prototypes;
	prototypes.reserve(BUILDING_ASSET_PATHS.size());
	for (const BuildingAssetPaths& assetPaths : BUILDING_ASSET_PATHS)
	{
		const ModelAsset* model = assets->LoadAsset<ModelAsset>(assetPaths.modelPath);
		if (!model)
		{
			Logger::LogWarning("건물 모델을 불러오지 못해 해당 유형을 배치에서 제외합니다: {}", assetPaths.modelPath);
			continue;
		}

		const MeshAsset* lod1Mesh = assets->LoadAsset<MeshAsset>(assetPaths.lod1MeshPath);
		const MeshAsset* lod2Mesh = assets->LoadAsset<MeshAsset>(assetPaths.lod2MeshPath);
		if (!lod1Mesh || !lod2Mesh)
		{
			Logger::LogWarning("건물에 사용 가능한 LOD만 적용합니다: {}", assetPaths.modelPath);
		}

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

	return prototypes;
}

std::optional<Vector3D<F32>> World_LevelBase::FindBuildingPosition(
	const Terrain* terrain,
	const BuildingPrototype& prototype,
	std::span<const OccupiedCircle> occupiedZones,
	F32 halfWidth,
	F32 halfDepth) const
{
	constexpr F32 MIN_BUILDING_NORMAL_Y = 0.82f;
	constexpr U32 MAX_PLACEMENT_ATTEMPTS = 96;

	const F32 maxX = halfWidth - prototype.clearanceRadius;
	const F32 maxZ = halfDepth - prototype.clearanceRadius;
	if (maxX <= 0.0f || maxZ <= 0.0f)
	{
		return std::nullopt;
	}

	for (U32 attempt = 0; attempt < MAX_PLACEMENT_ATTEMPTS; ++attempt)
	{
		const F32 candidateX = Random::RandFloat(-maxX, maxX);
		const F32 candidateZ = Random::RandFloat(-maxZ, maxZ);

		const bool overlaps = std::ranges::any_of(
			occupiedZones,
			[&prototype, candidateX, candidateZ](const OccupiedCircle& zone)
			{
				const F32 deltaX = candidateX - zone.x;
				const F32 deltaZ = candidateZ - zone.z;
				const F32 minDistance = prototype.clearanceRadius + zone.radius;
				return deltaX * deltaX + deltaZ * deltaZ < minDistance * minDistance;
			});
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

		const F32 embedDepth = std::min(std::max(0.0f, centerY - minCornerY), prototype.height * 0.30f);
		const F32 groundY = centerY - embedDepth - 0.15f;
		return Vector3D<F32>(candidateX, groundY, candidateZ);
	}

	return std::nullopt;
}

bool World_LevelBase::SpawnBuilding(
	const BuildingPrototype& prototype,
	const Vector3D<F32>& position,
	USize index)
{
	const Quaternion<F32> rotation = Quaternion<F32>::Euler(0.0f, Random::RandFloat(0.0f, 360.0f), 0.0f);
	Actor*                building = Instantiate(prototype.model, position, rotation);
	if (!building)
	{
		Logger::LogWarning("스테이지 건물 {}을 생성하지 못해 배치를 생략합니다.", index + 1);
		return false;
	}

	constexpr F32 BUILDING_LOD1_MAX_SCREEN_HEIGHT = 0.22f;
	constexpr F32 BUILDING_LOD2_MAX_SCREEN_HEIGHT = 0.10f;
	constexpr F32 BUILDING_CULL_SCREEN_HEIGHT = 0.022f;
	constexpr I32 BUILDING_MAX_HEALTH = 999;

	building->SetName(std::format("Building {}", index + 1));
	building->SetTag("Building");
	building->SetLayer(BUILDING_LAYER);
	AttachHierarchyLODs(
		building,
		prototype.lod1Mesh,
		prototype.lod2Mesh,
		BUILDING_LOD1_MAX_SCREEN_HEIGHT,
		BUILDING_LOD2_MAX_SCREEN_HEIGHT,
		BUILDING_CULL_SCREEN_HEIGHT);

	BoxCollider* collider = building->AddComponent<BoxCollider>();
	collider->SetCenter(prototype.colliderCenter);
	collider->SetSize(prototype.colliderSize);

	HealthComponent* health = building->AddComponent<HealthComponent>();
	health->InitializeHealth(BUILDING_MAX_HEALTH);
	health->OnDead().AddListener(
		[this, building]()
		{
			OnBuildingDead(building);
		});

	return true;
}

HudGaugeActor* World_LevelBase::CreateHudGauge(
	const SystemContext& context,
	AssetSubsystem* assets,
	USize row,
	std::string_view namePrefix,
	const ColorRGBA<F32>& fillColor,
	std::string_view labelText,
	F32 extraOffsetY)
{
	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	if (!displays->GetDisplay(0))
	{
		Logger::LogWarning("디스플레이가 없어 HUD 게이지를 생략합니다: {}", namePrefix);
		return nullptr;
	}

	HudGaugeActor* gauge = Instantiate<HudGaugeActor>();
	gauge->SetName(namePrefix);
	const bool initialized = gauge->Initialize(assets, row, fillColor, labelText, extraOffsetY);
	if (!initialized)
	{
		Logger::LogWarning("게이지 이미지나 머티리얼을 불러오지 못해 HUD 게이지를 생략합니다: {}", namePrefix);
		gauge->Destroy();
		return nullptr;
	}

	hudGauges.push_back(gauge);
	return gauge;
}

void World_LevelBase::BindWeaponGauge(HudGaugeActor* gauge, Delegate<F32>& timerChanged, F32 duration)
{
	if (!gauge)
	{
		return;
	}

	timerChanged.AddListener(
		[gauge, duration](F32 remainingSeconds)
		{
			gauge->Update(remainingSeconds, duration);
		});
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
		Logger::LogWarning("디스플레이가 없어 스테이지 HUD 텍스트를 생략합니다.");
		return;
	}

	const TextureAsset*    stencilFontTexture = assets->LoadAsset<TextureAsset>("Content/Fonts/PSX-Stencil_0.dds");
	const BitmapFontAsset* stencilFont = assets->LoadAsset<BitmapFontAsset>("Content/Fonts/PSX-Stencil.tukfont");
	const TextureAsset*    timerFontTexture = assets->LoadAsset<TextureAsset>("Content/Fonts/PSX-Segment_0.dds");
	const BitmapFontAsset* timerFont = assets->LoadAsset<BitmapFontAsset>("Content/Fonts/PSX-Segment.tukfont");
  const TextureAsset*    chamferFontTexture = assets->LoadAsset<TextureAsset>("Content/Fonts/PSX-Chamfer_0.dds");
	const BitmapFontAsset* chamferFont = assets->LoadAsset<BitmapFontAsset>("Content/Fonts/PSX-Chamfer.tukfont");
	const MaterialAsset*   textMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat");

	const auto createTextView = [&](const TextureAsset*    texture,
									const BitmapFontAsset* font,
									std::string_view       name,
									F32                    offsetY,
									F32                    width,
									F32                    height,
									F32                    fontSize)
	{
		Actor* actor = Instantiate();
		actor->SetName(name);

		Transform* transform = actor->GetTransform();
		transform->SetLocalPosition(Vector3D<F32>(0.0f, offsetY, 0.0f));
		transform->SetLocalRotation(Quaternion<F32>{});
		transform->SetLocalScale(Vector3D<F32>(width, height, 1.0f));

		TextView* textView = actor->AddComponent<TextView>();
		textView->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);
		textView->SetTexture(texture);
		textView->SetFont(font);
		textView->SetMaterial(textMaterial);
		textView->SetFontSize(fontSize);
		textView->SetColor(ColorRGBA<F32>::GetWhite());
		return textView;
	};
	const auto createTimerTextView = [&](std::string_view name, F32 offsetY, F32 width, F32 height, F32 fontSize)
	{
		return createTextView(timerFontTexture, timerFont, name, offsetY, width, height, fontSize);
	};
	const auto createStencilTextView = [&](std::string_view name, F32 offsetY, F32 width, F32 height, F32 fontSize)
	{
		return createTextView(stencilFontTexture, stencilFont, name, offsetY, width, height, fontSize);
	};
	const auto createChamferTextView = [&](std::string_view name, F32 offsetY, F32 width, F32 height, F32 fontSize)
	{
		return createTextView(chamferFontTexture, chamferFont, name, offsetY, width, height, fontSize);
	};

	F32 timerLabelWidth = TIMER_DEFAULT_LABEL_WIDTH;
	F32 fpsLabelWidth = FPS_DEFAULT_LABEL_WIDTH;
	F32 digitWidth = 18.0f;
	F32 colonWidth = 10.0f;
	F32 commaWidth = 10.0f;

   if (stencilFont && timerFont && chamferFont)
	{
		F32 digitAdvance = 0.0f;
		F32 colonAdvance = 0.0f;
		F32 commaAdvance = 0.0f;
		F32 labelAdvance = 0.0f;
		F32 fpsLabelAdvance = 0.0f;

		for (const FontCharacterData& character : timerFont->GetCharacters())
		{
			if (character.unicode < 128)
			{
				const char ascii = static_cast<char>(character.unicode);
				if (TIMER_LABEL.find(ascii) != std::string_view::npos)
				{
					labelAdvance += character.advance;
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
     for (const FontCharacterData& character : chamferFont->GetCharacters())
		{
			if (character.unicode < 128 &&
				FPS_LABEL.find(static_cast<char>(character.unicode)) != std::string_view::npos)
			{
				fpsLabelAdvance += character.advance;
			}
		}

		const F32 TIMER_POINT_SIZE = timerFont->GetPointSize();
		const F32 TIMER_FONT_SCALE = TIMER_POINT_SIZE > 0.0f ? TIMER_FONT_SIZE / TIMER_POINT_SIZE : 1.0f;
     const F32 CHAMFER_POINT_SIZE = chamferFont->GetPointSize();
		const F32 CHAMFER_FONT_SCALE = CHAMFER_POINT_SIZE > 0.0f ? TIMER_FONT_SIZE / CHAMFER_POINT_SIZE : 1.0f;

		timerLabelWidth = labelAdvance * TIMER_FONT_SCALE;
		if (fpsLabelAdvance > 0.0f)
		{
           fpsLabelWidth = fpsLabelAdvance * CHAMFER_FONT_SCALE;
		}
		if (digitAdvance > 0.0f)
		{
			digitWidth = digitAdvance * TIMER_FONT_SCALE;
		}

		if (colonAdvance > 0.0f)
		{
			colonWidth = colonAdvance * TIMER_FONT_SCALE;
		}

		if (commaAdvance > 0.0f)
		{
			commaWidth = commaAdvance * TIMER_FONT_SCALE;
		}
	}

	stageTimerLabelTextView =
		createTimerTextView("Stage Timer Label", 0.0f, timerLabelWidth, TIMER_HEIGHT, TIMER_FONT_SIZE);
	stageTimerLabelTextView->SetHorizontalAlignment(TextHorizontalAlignment::RIGHT);
	stageTimerLabelTextView->SetText(std::string(TIMER_LABEL));

	stageTimerCharWidths = { digitWidth, digitWidth, colonWidth, digitWidth, digitWidth,
							 commaWidth, digitWidth, digitWidth, digitWidth };
	for (USize index = 0; index < STAGE_TIMER_CHAR_COUNT; ++index)
	{
		stageTimerCharViews[index] = createTimerTextView(
			std::format("Stage Timer Char {}", index),
			0.0f,
			stageTimerCharWidths[index],
			TIMER_HEIGHT,
			TIMER_FONT_SIZE);
		stageTimerCharViews[index]->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);
	}

	UpdateStageTimerHud(context);

  fpsLabelTextView = createChamferTextView("FPS Label", 0.0f, fpsLabelWidth, TIMER_HEIGHT, TIMER_FONT_SIZE);
	fpsLabelTextView->SetHorizontalAlignment(TextHorizontalAlignment::LEFT);
	fpsLabelTextView->SetText(FPS_LABEL);

	fpsValueTextView = createStencilTextView("FPS Value", 0.0f, FPS_VALUE_WIDTH, TIMER_HEIGHT, TIMER_FONT_SIZE);
	fpsValueTextView->SetHorizontalAlignment(TextHorizontalAlignment::LEFT);
	fpsValueTextView->SetText(std::string("0.0"));
	UpdateFpsHud(context);

#ifdef _DEBUG
	constexpr F32 DEBUG_HUD_WIDTH = 320.0f;
	constexpr F32 DEBUG_HUD_ROW_HEIGHT = 22.0f;
	constexpr F32 DEBUG_HUD_FONT_SIZE = 16.0f;
	for (USize index = 0; index < DEBUG_HUD_LINE_COUNT; ++index)
	{
		debugHudTextViews[index] = createStencilTextView(
			std::format("Debug Overlay {}", index + 1),
			0.0f,
			DEBUG_HUD_WIDTH,
			DEBUG_HUD_ROW_HEIGHT,
			DEBUG_HUD_FONT_SIZE);
		debugHudTextViews[index]->SetHorizontalAlignment(TextHorizontalAlignment::LEFT);
	}

	for (USize index = 0; index < DEBUG_STATS_LINE_COUNT; ++index)
	{
		debugStatsTextViews[index] = createStencilTextView(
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

	enemyRemainingTextView =
		createStencilTextView("Remaining Enemy Text", BANNER_OFFSET_Y, BANNER_WIDTH, BANNER_HEIGHT, BANNER_FONT_SIZE);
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
	if (!fpsLabelTextView || fpsLabelTextView->IsDestroyed() || 
		!fpsValueTextView || fpsValueTextView->IsDestroyed())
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
void World_LevelBase::RegisterDebugToggle(
	InputSubsystem* input,
	std::string_view actionName,
	KeyCode key,
	const Action<>& onToggle)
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
}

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
#endif

bool World_LevelBase::PrepareFocusMask(const GPUDevice& device, const D3D12_RECT& bounds)
{
	const U32 WIDTH = static_cast<U32>(bounds.right - bounds.left);
	const U32 HEIGHT = static_cast<U32>(bounds.bottom - bounds.top);
	if (focusMask)
	{
		const auto DESCRIPTION = focusMask->texture.GetD3DResource().GetDesc();
		if (DESCRIPTION.Width == WIDTH && DESCRIPTION.Height == HEIGHT)
		{
			return true;
		}
	}

	ID3D12Device& d3dDevice = device.GetD3DDevice();
	const CD3DX12_HEAP_PROPERTIES HEAP_PROPERTIES(D3D12_HEAP_TYPE_DEFAULT);
	const auto DESCRIPTION = CD3DX12_RESOURCE_DESC::Tex2D(
		FOCUS_MASK_FORMAT, WIDTH, HEIGHT, 1, 1, 1, 0, D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET);
	const D3D12_CLEAR_VALUE CLEAR_VALUE{ .Format = FOCUS_MASK_FORMAT, .Color = { 0.0f, 0.0f, 0.0f, 0.0f } };

	Microsoft::WRL::ComPtr<ID3D12Resource> texture;
	const HRESULT TEXTURE_RESULT = d3dDevice.CreateCommittedResource(
		&HEAP_PROPERTIES,
		D3D12_HEAP_FLAG_NONE,
		&DESCRIPTION,
		D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
		&CLEAR_VALUE,
		IID_PPV_ARGS(texture.GetAddressOf()));
	if (FAILED(TEXTURE_RESULT))
	{
		LOG_ERROR("표적 마스크 텍스처를 생성하지 못했습니다.");
		return false;
	}

	const D3D12_DESCRIPTOR_HEAP_DESC RTV_DESCRIPTION{
		.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV,
		.NumDescriptors = 1
	};
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> renderTargetViews;
	const HRESULT RTV_RESULT =
		d3dDevice.CreateDescriptorHeap(&RTV_DESCRIPTION, IID_PPV_ARGS(renderTargetViews.GetAddressOf()));
	if (FAILED(RTV_RESULT))
	{
		LOG_ERROR("표적 마스크의 렌더 타깃 뷰를 준비하지 못했습니다.");
		return false;
	}

	d3dDevice.CreateRenderTargetView(texture.Get(), nullptr, renderTargetViews->GetCPUDescriptorHandleForHeapStart());
	focusMask.emplace(FocusMaskTarget{ GPUTexture2D(std::move(texture)), std::move(renderTargetViews) });
	return true;
}

void World_LevelBase::RenderFocusTargetOutline(SystemContext& context, const Actor* target)
{
	if (!focusMaskPipeline || !focusOutlinePipeline)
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

	const D3D12_RECT& bounds = commandBuffer.GetActiveTargetBounds();
	if (!PrepareFocusMask(renderSubsystem->GetGPUDevice(), bounds))
	{
		return;
	}

	const GPUTexture2D& maskTexture = focusMask->texture;
	const D3D12_CPU_DESCRIPTOR_HANDLE MASK_RTV = focusMask->renderTargetViews->GetCPUDescriptorHandleForHeapStart();
	constexpr F32 MASK_CLEAR_COLOR[]{ 0.0f, 0.0f, 0.0f, 0.0f };
	commandBuffer.Transition(maskTexture, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);

	// 장면의 깊이 버퍼와 분리하여 가려진 부위도 같은 마스크에 기록합니다.
	auto& commandList = commandBuffer.GetD3DCommandList();
	commandList.OMSetRenderTargets(1, &MASK_RTV, FALSE, nullptr);
	commandList.ClearRenderTargetView(MASK_RTV, MASK_CLEAR_COLOR, 0, nullptr);
	commandBuffer.SetGPUGraphicsPipeline(*focusMaskPipeline);
	commandBuffer.SetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	const BoundingFrustum* frustum = GetRenderFrustum();
	const auto belongsToTarget = [target](const Actor* actor) noexcept
	{
		for (const Transform* cursor = actor->GetTransform(); cursor; cursor = cursor->GetParent())
		{
			if (cursor->GetOwner() == target)
			{
				return true;
			}
		}

		return false;
	};

	for (const Actor* actor : GetActors())
	{
		if (!actor || !actor->IsEnabled() || actor->IsDestroyed() || !belongsToTarget(actor))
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

		const ObjectConstants OBJECT_CONSTANTS{ .world = worldMatrix };
		if (!commandBuffer.SetGraphicsConstants(OBJECT_CONSTANTS))
		{
			continue;
		}

		const GPUMesh& gpuMesh = mesh->GetGPUMesh();
		commandBuffer.SetVertexBuffer(0, gpuMesh.GetD3DVertexBufferView());
		commandBuffer.SetIndexBuffer(gpuMesh.GetD3DIndexBufferView());
		commandBuffer.DrawIndexedInstanced(gpuMesh.GetIndexCount(), 1);
	}

	commandBuffer.RestoreGPUTarget();
	commandBuffer.Transition(maskTexture, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);

	const std::array<const GPUTexture2D*, GPUCommandBuffer::TEXTURE_SLOT_COUNT> TEXTURES{ &maskTexture };
	const auto BOUND = commandBuffer.BindTextures(TEXTURES);
	if (!BOUND)
	{
		LOG_ERROR("표적 마스크를 바인딩하지 못했습니다: {}", BOUND.error());
		return;
	}

	commandBuffer.SetGPUGraphicsPipeline(*focusOutlinePipeline);
	commandBuffer.SetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	commandBuffer.Draw(3);
}

#ifdef _DEBUG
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
		if (!commandBuffer.SetGraphicsConstants(objectConstants) ||
			!commandBuffer.SetGraphicsConstants(2, outlineColor))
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
	if (!hpGauge || hpGauge->GetTransitionState() == TransitionState::IDLE)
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

	hpGauge->SetLabel(isRepairing ? "REPAIRING..." : HEALTH_GAUGE_LABEL);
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
	Actor* cameraActor = Instantiate();
	cameraActor->SetName("Minimap Camera");
	cameraActor->SetTag("Minimap Camera");
	minimapController = cameraActor->AddComponent<MinimapCameraController>();
	minimapController->Initialize(context, assets);
}

bool World_LevelBase::UpdatePlayerRepair(const SystemContext& context)
{
	Actor* player = FindActorByTag("Player");
	if (!player || player->IsDestroyed())
	{
		return false;
	}

	const HealthComponent* health = player->GetComponent<HealthComponent>();
	AutoRepairComponent*   repair = player->GetComponent<AutoRepairComponent>();
	const bool             canRepair = health && health->IsAlive() && repair;
	if (!canRepair)
	{
		return false;
	}

	const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

	if (hpGauge && health->GetHealth() < health->GetMaxHealth())
	{
		if (hpGauge->GetTransitionState() == TransitionState::IDLE)
		{
			hpGauge->UpdateRatio(static_cast<F32>(health->GetHealth()) / static_cast<F32>(health->GetMaxHealth()));
		}

		ShowHealthGauge();
	}

	return repair->Repair(time->GetDeltaTime());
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

			hpGauge->SetFillColor(ratio <= LOW_HEALTH_RATIO ? HEALTH_GAUGE_LOW_COLOR : HEALTH_GAUGE_NORMAL_COLOR);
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
				SpawnDestructionExplosion(actor, effectPosition, false);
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
	if (!scorchTexture)
	{
		return;
	}

	const Actor*            cameraActor = FindActorByTag("Main Camera");
	const PhysicsSubsystem* physics = GetSystemContext().GetAppSubsystem<PhysicsSubsystem>();
	const bool canProjectOnMesh = meshDecalProjector && cameraActor && physics;
	if (canProjectOnMesh)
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

			meshDecalProjector->ProjectOnMeshOrthographic(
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

	DecalProjector* decals = GetDecalProjector();
	if (!decals)
	{
		return;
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

void World_LevelBase::LeaveEnemyCrashScorch(
	Actor*               target,
	const Vector3D<F32>& point,
	const Vector3D<F32>& normal)
{
	if (!enemyDestructionScorchTexture)
	{
		return;
	}

	if (target->CompareTag("Terrain"))
	{
		if (DecalProjector* decals = target->GetComponent<DecalProjector>(); decals && decals->IsEnabled())
		{
			decals->Project(enemyDestructionScorchTexture, point, DESTRUCTION_SCORCH_SIZE);
		}

		return;
	}

	if (!meshDecalProjector || !target->CompareTag("Building"))
	{
		return;
	}

	const Vector3D<F32> up = Vector3D<F32>::GetUp();
	const Vector3D<F32> reference = std::abs(normal.Dot(up)) > 0.95f ? Vector3D<F32>::GetRight() : up;
	const Vector3D<F32> right = Vector3D<F32>::Cross(normal, reference).GetNormalized();
	const Vector3D<F32> vertical = Vector3D<F32>::Cross(right, normal);
	meshDecalProjector->ProjectOnMeshOrthographic(
		GetSystemContext(),
		target,
		point,
		right,
		vertical,
		-normal,
		enemyDestructionScorchTexture,
		DESTRUCTION_SCORCH_SIZE);
}

void World_LevelBase::SpawnDestructionDebris(
	const Vector3D<F32>& position,
	bool trackStageClear,
	bool isPlayerDebris)
{
	ParticleEffectActor* effect = Instantiate<ParticleEffectActor>();
	effect->GetTransform()->SetLocalPosition(position);
	effect->SetDebris(enemyCount, isPlayerDebris);

	if (trackStageClear)
	{
		TrackDestructionEffect(effect);
	}
}

void World_LevelBase::SpawnDestructionExplosion(
	const Actor* actor,
	const Vector3D<F32>& position,
	bool trackStageClear)
{
	ParticleEffectActor* effect = Instantiate<ParticleEffectActor>();
	effect->GetTransform()->SetLocalPosition(position);
	effect->SetExplosion(GetAircraftExplosionRangeBonus(actor, position));

	if (trackStageClear)
	{
		TrackDestructionEffect(effect);
	}
}

void World_LevelBase::TrackDestructionEffect(ParticleEffectActor* effect)
{
	++activeEnemyDestructionEffects;
	effect->SetOnComplete(
		[this]()
		{
			--activeEnemyDestructionEffects;
		});
}

void World_LevelBase::OnEnemyDead(Actor* actor)
{
	const Transform* transform = actor->GetTransform();
	Vector3D<F32>    position = transform->GetWorldPosition();
	if (const BoxCollider* collider = actor->GetComponent<BoxCollider>())
	{
		position = transform->TransformPoint(collider->GetCenter());
	}

	if (const EnemyJetController* jet = actor->GetComponent<EnemyJetController>())
	{
		if (const EnemyJetController::CrashContact* contact = jet->GetCrashContact())
		{
			LeaveEnemyCrashScorch(contact->target, contact->point, contact->normal);
		}
	}
	else
	{
		LeaveDestructionScorch(position, enemyDestructionScorchTexture);
	}

	SpawnDestructionDebris(position, true);
	SpawnDestructionExplosion(actor, position, true);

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
	SpawnDestructionExplosion(actor, effectPosition, false);
	LOG_INFO("배치 건물 파괴: 이름={}", actor->GetName());

	actor->Destroy();
}
