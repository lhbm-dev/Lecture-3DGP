#include "Precompiled.hpp"
#include "MyGame.hpp"

#include "../Worlds/World_LevelClear.hpp"
#include "../Worlds/World_LevelFail.hpp"
#include "../Worlds/World_LevelJet.hpp"
#include "../Worlds/World_LevelTank.hpp"
#include "../Worlds/World_Title.hpp"

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"

#include "MyWorldSubsystem.hpp"

using namespace TUK;

SystemStatus MyGame::Startup(SystemContext& systemContext)
{
	if (!AddPlugin<InputPlugin>(systemContext))
	{
		return SystemStatus::FAILURE;
	}

	if (!AddPlugin<WorldPlugin<MyWorldSubsystem>>(systemContext))
	{
		return SystemStatus::FAILURE;
	}

	if (!AddPlugin<AssetPlugin>(systemContext))
	{
		return SystemStatus::FAILURE;
	}

	if (!AddPlugin<PhysicsPlugin>(systemContext))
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

	MyWorldSubsystem* worldSubsystem = GetSubsystem<MyWorldSubsystem>();
	ASSERT_FMT(worldSubsystem, "월드 서브시스템이 nullptr입니다.");
	worldSubsystem->AddWorld(std::make_unique<World_Title>());
	worldSubsystem->AddWorld(std::make_unique<World_LevelJet>());
	worldSubsystem->AddWorld(std::make_unique<World_LevelTank>());
	worldSubsystem->AddWorld(std::make_unique<World_LevelFail>());
	worldSubsystem->AddWorld(std::make_unique<World_LevelClear>());

	DisplaySubsystem* displaySubsystem = systemContext.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(displaySubsystem, "디스플레이 서브시스템이 nullptr입니다.");

	TCHAR caption[256]{};
	LoadString(GetModuleHandle(nullptr), IDS_WNDCAPTION, caption, 256);

	DisplayOptions options{};
	options.caption = caption;
	options.position = Vector2D(100, 100);
	options.size = Vector2D(800, 600);
	options.style = WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
	options.styleEx = WS_EX_APPWINDOW;
	options.show = SW_SHOW;

	auto result = displaySubsystem->CreateDisplay(systemContext, options);
	if (!result)
	{
		LOG_ERROR("디스플레이 생성에 실패했습니다: {}", result.error());
		return SystemStatus::FAILURE;
	}

	result.value()->SetClientSize(options.size);

	return App::Startup(systemContext);
}
