/**
 * @file
 * @brief 게임 실행에 필요한 플러그인, 입력 액션, 월드 및 디스플레이 구성 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "MyGame.hpp"

#include "../Worlds/World_LevelClear.hpp"
#include "../Worlds/World_LevelFail.hpp"
#include "../Worlds/World_LevelGrass.hpp"
#include "../Worlds/World_LevelRock.hpp"
#include "../Worlds/World_Title.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

SystemStatus MyGame::Startup(SystemContext& context)
{
	if (!AddPlugin<InputPlugin>(context))
	{
		return SystemStatus::FAILURE;
	}

	if (!AddPlugin<WorldPlugin<>>(context))
	{
		return SystemStatus::FAILURE;
	}

	if (!AddPlugin<AssetPlugin>(context))
	{
		return SystemStatus::FAILURE;
	}

	if (!AddPlugin<PhysicsPlugin>(context))
	{
		return SystemStatus::FAILURE;
	}

	InputSubsystem* inputSubsystem = GetSubsystem<InputSubsystem>();
	ASSERT_FMT(inputSubsystem, "입력 서브시스템이 nullptr입니다.");

	if (InputAction* moveAction = inputSubsystem->AddAction("Move"))
	{
		moveAction->AddVector2DBinding(KeyCode::UP, KeyCode::DOWN, KeyCode::LEFT, KeyCode::RIGHT);
		moveAction->AddVector2DBinding(KeyCode::W, KeyCode::S, KeyCode::A, KeyCode::D);
	}

	if (InputAction* cancelAction = inputSubsystem->AddAction("Cancel"))
	{
		cancelAction->AddButtonBinding(KeyCode::ESCAPE);
	}

	WorldSubsystem* worldSubsystem = GetSubsystem<WorldSubsystem>();
	ASSERT_FMT(worldSubsystem, "월드 서브시스템이 nullptr입니다.");

	worldSubsystem->AddWorld(std::make_unique<World_Title>());
	worldSubsystem->AddWorld(std::make_unique<World_LevelGrass>());
	worldSubsystem->AddWorld(std::make_unique<World_LevelRock>());
	worldSubsystem->AddWorld(std::make_unique<World_LevelFail>());
	worldSubsystem->AddWorld(std::make_unique<World_LevelClear>());

	DisplaySubsystem* displaySubsystem = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displaySubsystem, "디스플레이 서브시스템이 nullptr입니다.");

	WCHAR caption[256]{};
	LoadStringW(GetModuleHandleW(nullptr), IDS_WNDCAPTION, caption, static_cast<I32>(std::size(caption)));

	DisplayOptions options{};
	options.caption = caption;
	options.position = Vector2D(100, 100);
	options.size = Vector2D(1280, 720);
	options.style = WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
	options.styleEx = WS_EX_APPWINDOW;
	options.show = SW_SHOW;

	auto result = displaySubsystem->CreateDisplay(context, options);
	if (!result)
	{
		LOG_ERROR("디스플레이 생성에 실패했습니다: {}", result.error());
		return SystemStatus::FAILURE;
	}

	result.value()->SetClientSize(options.size);

	worldTransition.Reset();
	pendingWorld = nullptr;

	worldSubsystem->OnWorldEnterCompleted() += [this](const WorldBase*)
	{
		worldTransition.EnterComplete();
	};
	worldSubsystem->OnWorldExitCompleted() += [this](const WorldBase*)
	{
		worldTransition.ExitComplete();
	};

	if (RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>())
	{
		renderTransitionListenerId = renderSubsystem->OnRender().AddListener(
			[this](SystemContext& renderContext)
			{
				worldTransition.Render(renderContext);
			});
	}

	return App::Startup(context);
}

SystemStatus MyGame::Routine(SystemContext& context)
{
	// 직전 프레임의 렌더링에서 문구를 완전히 표시한 뒤 월드 교체를 요청합니다.
	if (pendingWorld && worldTransition.IsLoadingLogoFullyVisible())
	{
		WorldSubsystem* worlds = GetSubsystem<WorldSubsystem>();
		ASSERT_FMT(worlds, "월드 서브시스템이 nullptr입니다.");

		const bool accepted = worlds->RequestWorldChange(pendingWorld);
		pendingWorld = nullptr;

		if (!accepted)
		{
			worldTransition.EnterComplete();
		}
	}

	const SystemStatus status = App::Routine(context);
	if (status != SystemStatus::CONTINUE)
	{
		return status;
	}

	worldTransition.UpdateOverlay(context);
	return status;
}

void MyGame::Shutdown(SystemContext& context)
{
	if (renderTransitionListenerId != 0)
	{
		if (RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>())
		{
			renderSubsystem->OnRender().RemoveListener(renderTransitionListenerId);
		}

		renderTransitionListenerId = 0;
	}

	pendingWorld = nullptr;
	App::Shutdown(context);
}

bool MyGame::RequestWorldChange(WorldBase* targetWorld)
{
	if (pendingWorld || worldTransition.GetState() == TransitionState::OPEN_COMPLETE)
	{
		return false;
	}

	const WorldSubsystem* worlds = GetSubsystem<WorldSubsystem>();
	ASSERT_FMT(worlds, "월드 서브시스템이 nullptr입니다.");

	if (!targetWorld || targetWorld == worlds->GetCurrentWorld())
	{
		return false;
	}

	if (!targetWorld->IsRegisteredWith(worlds))
	{
		return false;
	}

	pendingWorld = targetWorld;
	worldTransition.Exit();
	return true;
}
