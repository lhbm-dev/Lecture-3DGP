/**
 * @file
 * @brief 과제 게임 앱의 서브시스템 등록과 창·로더 초기화 절차를 정의합니다.
 */

#include "Precompiled.hpp"
#include "MyGame.hpp"

#include "Worlds/World_Stage.hpp"

#include "Resource.hpp"

using namespace TUK;

SystemStatus MyGame::Startup()
{
	displaySubsystem = Engine::GetInstance().GetSubsystem<DisplaySubsystem>();
	if (!displaySubsystem)
	{
		return SystemStatus::FAILURE;
	}

	renderSubsystem = Engine::GetInstance().GetSubsystem<RenderSubsystem>();
	if (!renderSubsystem)
	{
		return SystemStatus::FAILURE;
	}

	worldSubsystem = AddSubsystem<WorldSubsystem>();
	if (!worldSubsystem)
	{
		return SystemStatus::FAILURE;
	}

	inputSubsystem = AddSubsystem<InputSubsystem>();
	if (!inputSubsystem)
	{
		return SystemStatus::FAILURE;
	}

	assetSubsystem = AddSubsystem<AssetSubsystem>();
	if (!assetSubsystem)
	{
		return SystemStatus::FAILURE;
	}

	renderSubsystem->AddListener(worldSubsystem, &WorldSubsystem::PreRender);
	renderSubsystem->AddListener(worldSubsystem, &WorldSubsystem::Render);
	renderSubsystem->AddListener(worldSubsystem, &WorldSubsystem::PostRender);

	for (const Stage stage :
		 { Stage::TITLE, Stage::MENU, Stage::TUTORIAL, Stage::LEVEL_1, Stage::LEVEL_2, Stage::LEVEL_3 })
	{
		worldSubsystem->AddWorld(std::make_unique<World_Stage>(stage));
	}

	EventSubsystem* eventSubsystem = Engine::GetInstance().GetSubsystem<EventSubsystem>();
	if (!eventSubsystem)
	{
		return SystemStatus::FAILURE;
	}

	eventSubsystem->AddListener<InputActivationEvent>(inputSubsystem, &InputSubsystem::OnActivation);
	eventSubsystem->AddListener<DisplayCreateEvent>(inputSubsystem, &InputSubsystem::OnCreate);
	eventSubsystem->AddListener<DisplayCloseEvent>(inputSubsystem, &InputSubsystem::OnClose);
	eventSubsystem->AddListener<DisplayFocusEvent>(inputSubsystem, &InputSubsystem::OnFocus);

	/**
	 * @brief 과제 창의 제목 표시줄에 표시할 이름.
	 */
	constexpr TCHAR CAPTION[] = TEXT("Homework #4(2026.05.18 ~ 2026.06.17)");

	DisplayOptions options{};
	options.caption = CAPTION;
	options.position = Vector2D(100, 100);
	options.size = Vector2D(1280, 960);
	options.style = WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
	options.styleEx = WS_EX_APPWINDOW;
	options.show = SW_SHOW;

	auto result = displaySubsystem->CreateDisplay(options);
	if (!result)
	{
		return SystemStatus::FAILURE;
	}

	auto& device = renderSubsystem->GetDevice();
	assetSubsystem->AddLoader<ModelAssetLoader>(device, *assetSubsystem);
	assetSubsystem->AddLoader<MaterialAssetLoader>(device, *assetSubsystem, DXGI_FORMAT_R8G8B8A8_UNORM);
	assetSubsystem->AddLoader<ShaderAssetLoader>();

	return App::Startup();
}
