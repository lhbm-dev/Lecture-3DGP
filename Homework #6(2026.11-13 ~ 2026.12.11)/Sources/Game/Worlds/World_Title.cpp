/**
 * @file
 * @brief 타이틀 메뉴와 플레이어 기체 미리보기를 구성합니다.
 */

#include "Precompiled.hpp"
#include "World_Title.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

#include "../Core/MyGame.hpp"

#include "Framework/Content.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/UI.hpp"

#include "World_LevelGrass.hpp"
#include "World_LevelRock.hpp"

using namespace TUK;

namespace
{
	constexpr F32 PREVIEW_TURN_DURATION = 0.85f;
	constexpr F32 CAMERA_HEIGHT = 0.68f;
	constexpr F32 CAMERA_PITCH = -3.0f;
	constexpr F32 INITIAL_CLOUD_YAW = -28.0f;
	constexpr F32 CLOUD_YAW_SPEED = 1.2f;
	const ColorRGBA<F32> SELECTED_TEXT_COLOR(1.0f, 0.84f, 0.45f, 1.0f);

	/**
	 * @brief 양쪽 착륙 스키드의 메시 바닥을 기준으로 헬기의 지면 접촉 높이를 맞춥니다.
	 * @param[in,out] aircraft 전시용 헬기의 루트 액터
	 * @param[in] terrain 착륙 스키드가 닿을 지형
	 */
	void PlaceAircraftOnTerrain(Actor* aircraft, const Terrain* terrain)
	{
		Transform*         root = aircraft->GetTransform();
		std::optional<F32> heightOffset;
		for (const Transform* child : root->GetChildren())
		{
			const Actor*           part = child->GetOwner();
			const std::string_view name = part->GetName();
			if (name != "Left Skid" && name != "Right Skid")
			{
				continue;
			}

			const MeshRenderer* renderer = part->GetComponent<MeshRenderer>();
			const MeshAsset*    mesh = renderer ? renderer->GetMesh() : nullptr;
			ASSERT_FMT(mesh, "착륙 스키드의 메시를 찾을 수 없습니다.");

			Vector3D<F32> bottom = mesh->GetBoundsCenter();
			bottom.SetY(bottom.GetY() - mesh->GetBoundsExtents().GetY());

			const Vector3D<F32> contact = child->TransformPoint(bottom);
			const F32           OFFSET = terrain->SampleHeightAtWorldPosition(contact) - contact.GetY();
			heightOffset = heightOffset ? std::max(*heightOffset, OFFSET) : OFFSET;
		}

		ASSERT_FMT(heightOffset.has_value(), "착륙 스키드를 찾을 수 없습니다.");

		Vector3D<F32> position = root->GetWorldPosition();
		position.SetY(position.GetY() + *heightOffset);
		root->SetWorldPosition(position);
	}

	/**
	 * @brief 전시 모델을 구성하는 액터 전체의 표시 상태를 설정합니다.
	 * @param[in,out] root 전시 모델 계층의 루트 변환
	 * @param[in] visible 모델을 표시할지 여부
	 */
	void SetDisplayModelVisible(Transform* root, bool visible) noexcept
	{
		root->GetOwner()->SetEnabled(visible);

		for (Transform* child : root->GetChildren())
		{
			SetDisplayModelVisible(child, visible);
		}
	}
}

void World_Title::CreateSkyboxes(AssetSubsystem* assets)
{
	const MaterialAsset* material = assets->LoadAsset<MaterialAsset>("Content/Materials/Skybox.tukmat");
	const auto createSkybox = [&](std::string_view name, const std::filesystem::path& path, F32 yaw)
	{
		Actor* actor = Instantiate(Vector3D<F32>::GetZero(), Quaternion<F32>::Euler(0.0f, yaw, 0.0f));
		actor->SetName(name);
		actor->SetTag("Skybox");

		SkyboxRenderer* renderer = actor->AddComponent<SkyboxRenderer>();
		renderer->SetCubemap(assets->LoadAsset<CubemapAsset>(path));
		renderer->SetMaterial(material);
		return renderer;
	};

	createSkybox("Skybox Day", "Content/Cubemaps/RetroSky/RetroDaySky.dds", -36.0f);
	nightSkybox = createSkybox("Skybox Night", "Content/Cubemaps/RetroSky/RetroNightSky.dds", 48.0f);

	// 낮·밤 배경을 합성한 뒤 그 위에 구름을 그립니다.
	cloudYaw = INITIAL_CLOUD_YAW;
	cloudSkybox = createSkybox("Skybox Cloud", "Content/Cubemaps/RetroSky/RetroCloudLayer.dds", cloudYaw);
}

void World_Title::OnEnter(SystemContext& context)
{
	AssetSubsystem*         assets = context.GetAppSubsystem<AssetSubsystem>();
	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	const Display* display = displays->GetDisplay(0);
	ASSERT_FMT(display, "타이틀 화면을 표시할 디스플레이가 없습니다.");

	const Vector2D<I32> clientSize = display->GetClientSize();

	CreateSkyboxes(assets);
	const MaterialAsset* terrainMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/TitleTerrain.tukmat");
	ASSERT_FMT(terrainMaterial, "타이틀 지형의 머티리얼을 불러오지 못했습니다.");

	Actor* terrainActor = Instantiate();
	terrainActor->SetName("Title Terrain");

	Terrain* terrain = terrainActor->AddComponent<Terrain>();
	terrain->SetTerrain(assets->LoadAsset<TerrainAsset>("Content/Terrains/Terrain_Title.tukterrain"));
	ASSERT_FMT(terrain->IsValid(), "타이틀 지형을 불러오지 못했습니다.");

	terrainRenderer = terrainActor->AddComponent<MeshRenderer>();
	terrainRenderer->SetMaterial(terrainMaterial);

	Vector3D<F32>       tankPosition(-1.8f, 0.0f, 0.0f);
	const Vector3D<F32> AIRCRAFT_POSITION(-3.6f, 0.0f, 0.0f);
	tankPosition.SetY(terrain->SampleHeightAtWorldPosition(tankPosition) - 0.15f);

	// 전시 모델만 배치해 전투 입력과 물리 동작이 타이틀에 개입하지 않도록 합니다.
	const ModelAsset* tank =
		assets->LoadAsset<ModelAsset>("Content/Models/RetroVehicles/RetroPlayerTank.tukmodel");
	const ModelAsset* aircraft =
		assets->LoadAsset<ModelAsset>("Content/Models/RetroHelicopters/RetroPlayerHeli.tukmodel");
	ASSERT_FMT(tank, "전시용 전차 모델을 불러오지 못했습니다.");
	ASSERT_FMT(aircraft, "전시용 헬기 모델을 불러오지 못했습니다.");

	// 포신과 로터의 길이가 달라도 두 기체의 전면과 왼쪽 면을 비슷한 각도로 담습니다.
	Actor* tankActor = Instantiate(tank, tankPosition, Quaternion<F32>::Euler(0.0f, 206.0f, 0.0f));
	Actor* aircraftActor = Instantiate(aircraft, AIRCRAFT_POSITION, Quaternion<F32>::Euler(0.0f, 198.0f, 0.0f));
	ASSERT_FMT(tankActor, "전시용 전차를 생성하지 못했습니다.");
	ASSERT_FMT(aircraftActor, "전시용 헬기를 생성하지 못했습니다.");

	PlaceAircraftOnTerrain(aircraftActor, terrain);
	tankTransform = tankActor->GetTransform();
	aircraftTransform = aircraftActor->GetTransform();
	SetDisplayModelVisible(aircraftTransform, false);

	Vector3D<F32> cameraPosition(-0.8f, 0.0f, -11.0f);
	cameraPosition.SetY(terrain->SampleHeightAtWorldPosition(cameraPosition) + CAMERA_HEIGHT);

	Actor* cameraActor = Instantiate(cameraPosition, Quaternion<F32>::Euler(CAMERA_PITCH, 0.0f, 0.0f));
	cameraActor->SetName("Title Camera");
	cameraActor->SetTag("Main Camera");

	Camera* camera = cameraActor->AddComponent<Camera>();
	camera->SetViewport(
		CD3DX12_VIEWPORT(0.0f, 0.0f, static_cast<F32>(clientSize.GetX()), static_cast<F32>(clientSize.GetY())));
	camera->SetScissorRect(CD3DX12_RECT(0, 0, clientSize.GetX(), clientSize.GetY()));
	camera->SetClearColor(ColorRGBA<F32>(0.06f, 0.07f, 0.10f, 1.0f));
	camera->SetFieldOfView(48.0f);
	cameraTransform = cameraActor->GetTransform();

	Actor* lightActor = Instantiate(Vector3D<F32>(0.0f, 50.0f, 0.0f), Quaternion<F32>::Euler(40.0f, -12.0f, 0.0f));
	lightActor->SetName("Title Directional Light");
	titleLight = lightActor->AddComponent<DirectionalLight>();

	isAircraftSelected = false;
	isAircraftVisible = false;
	isTurnToAircraft = false;
	turnProgress = 1.0f;
	ApplyEnvironment(0.0f);
	CreateMenu(assets, static_cast<MyGame&>(context.GetApp()), clientSize);
}

void World_Title::CreateMenu(AssetSubsystem* assets, MyGame& game, const Vector2D<I32>& clientSize)
{
	const TextureAsset*    fontTexture = assets->LoadAsset<TextureAsset>("Content/Fonts/BMHANNAPro_0.dds");
	const BitmapFontAsset* font = assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMHANNAPro.tukfont");
	const MaterialAsset*   textMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat");

	constexpr F32 SCREEN_MARGIN_X = 48.0f;
	constexpr F32 TOP_MARGIN = 44.0f;
	constexpr F32 BOTTOM_MARGIN = 26.0f;
	constexpr F32 LOGO_WIDTH = 760.0f;
	constexpr F32 LOGO_HEIGHT = 68.0f;
	constexpr F32 SUBTITLE_GAP = 10.0f;
	constexpr F32 SUBTITLE_WIDTH = 280.0f;
	constexpr F32 SUBTITLE_HEIGHT = 28.0f;
	constexpr F32 STUDENT_INFO_WIDTH = 440.0f;
	constexpr F32 STUDENT_INFO_HEIGHT = 28.0f;
	constexpr F32 MENU_ROW_HEIGHT = 64.0f;
	constexpr F32 MENU_ROW_STEP = 74.0f;
	constexpr F32 MENU_FONT_SIZE = 58.0f;
	constexpr F32 ACTIVE_MENU_FONT_SIZE = MENU_FONT_SIZE * 1.08f;
	constexpr F32 MENU_GLYPH_WIDTH_SCALE = 0.88f;
	constexpr F32 BUTTON_HIT_PADDING_X = 28.0f;
	constexpr F32 INDICATOR_WIDTH = 36.0f;
	constexpr F32 INDICATOR_GAP = 18.0f;

	const F32 HALF_WIDTH = static_cast<F32>(clientSize.GetX()) * 0.5f;
	const F32 HALF_HEIGHT = static_cast<F32>(clientSize.GetY()) * 0.5f;
	const F32 LEFT_EDGE = -HALF_WIDTH + SCREEN_MARGIN_X;
	const F32 RIGHT_EDGE = HALF_WIDTH - SCREEN_MARGIN_X;
	const F32 LOGO_CENTER_Y = -HALF_HEIGHT + TOP_MARGIN + LOGO_HEIGHT * 0.5f;
	const F32 SUBTITLE_CENTER_Y = LOGO_CENTER_Y + LOGO_HEIGHT * 0.5f + SUBTITLE_GAP + SUBTITLE_HEIGHT * 0.5f;
	const F32 BOTTOM_ROW_CENTER = HALF_HEIGHT - BOTTOM_MARGIN - MENU_ROW_HEIGHT * 0.5f;

	std::array<F32, 128> glyphAdvances{};
	if (font && font->GetPointSize() > 0.0f)
	{
		const F32 POINT_SIZE = font->GetPointSize();
		for (const FontCharacterData& character : font->GetCharacters())
		{
			if (character.unicode < glyphAdvances.size())
			{
				glyphAdvances[character.unicode] = character.advance / POINT_SIZE;
			}
		}
	}

	const auto measureTextWidth = [&glyphAdvances](std::string_view text, F32 fontSize, F32 glyphWidthScale)
	{
		F32 advanceSum = 0.0f;
		for (unsigned char character : text)
		{
			const F32 advance = character < glyphAdvances.size() ? glyphAdvances[character] : 0.55f;
			advanceSum += advance > 0.0f ? advance : 0.55f;
		}

		return advanceSum * fontSize * glyphWidthScale;
	};

	const auto createText = [&](
		std::string_view name,
		std::string label,
		const Vector3D<F32>& position,
		const Vector3D<F32>& size,
		F32 fontSize,
		TextHorizontalAlignment alignment,
		const ColorRGBA<F32>& color = ColorRGBA<F32>::GetWhite())
	{
		Actor* actor = Instantiate(position, Quaternion<F32>{});
		actor->SetName(name);
		actor->GetTransform()->SetLocalScale(size);

		TextView* view = actor->AddComponent<TextView>();
		view->SetTexture(fontTexture);
		view->SetFont(font);
		view->SetMaterial(textMaterial);
		view->SetText(std::move(label));
		view->SetFontSize(fontSize);
		view->SetColor(color);
		view->SetHorizontalAlignment(alignment);
		return view;
	};

	createText(
		"Title Logo",
		"3D GAME PROGRAMMING",
		{ RIGHT_EDGE - LOGO_WIDTH * 0.5f, LOGO_CENTER_Y, 0.0f },
		{ LOGO_WIDTH, LOGO_HEIGHT, 1.0f },
		64.0f,
		TextHorizontalAlignment::RIGHT);

	createText(
		"Title Subtitle",
		"2ND HOMEWORK",
		{ RIGHT_EDGE - SUBTITLE_WIDTH * 0.5f, SUBTITLE_CENTER_Y, 0.0f },
		{ SUBTITLE_WIDTH, SUBTITLE_HEIGHT, 1.0f },
		24.0f,
		TextHorizontalAlignment::RIGHT,
		ColorRGBA<F32>(0.88f, 0.84f, 0.72f, 0.92f));

	createText(
		"Student Info",
		"2023180030 LEE HYEOUN BEOM",
		{ LEFT_EDGE + STUDENT_INFO_WIDTH * 0.5f, HALF_HEIGHT - BOTTOM_MARGIN - STUDENT_INFO_HEIGHT * 0.5f, 0.0f },
		{ STUDENT_INFO_WIDTH, STUDENT_INFO_HEIGHT, 1.0f },
		20.0f,
		TextHorizontalAlignment::LEFT,
		ColorRGBA<F32>(0.92f, 0.93f, 0.96f, 0.82f));

	TextView* indicatorText = createText(
		"Menu Indicator",
		">",
		{ RIGHT_EDGE, BOTTOM_ROW_CENTER, 0.0f },
		{ INDICATOR_WIDTH, MENU_ROW_HEIGHT, 1.0f },
		ACTIVE_MENU_FONT_SIZE,
		TextHorizontalAlignment::RIGHT,
		SELECTED_TEXT_COLOR);

	struct MenuEntry final
	{
		TextView* text = nullptr;
		F32       baseTextWidth = 0.0f;
		F32       activeTextWidth = 0.0f;
		F32       rowCenter = 0.0f;
	};

	const auto createMenuEntry = [&](std::string_view name, std::string label, F32 rowCenter)
	{
		const F32 baseWidth = measureTextWidth(label, MENU_FONT_SIZE, MENU_GLYPH_WIDTH_SCALE);
		const F32 activeWidth = measureTextWidth(label, ACTIVE_MENU_FONT_SIZE, MENU_GLYPH_WIDTH_SCALE);
		const F32 hitWidth = std::max(140.0f, baseWidth + BUTTON_HIT_PADDING_X);

		TextView* text = createText(
			name,
			std::move(label),
			{ RIGHT_EDGE - hitWidth * 0.5f, rowCenter, 0.0f },
			{ hitWidth, MENU_ROW_HEIGHT, 1.0f },
			MENU_FONT_SIZE,
			TextHorizontalAlignment::RIGHT);
		text->SetGlyphWidthScale(MENU_GLYPH_WIDTH_SCALE);
		return MenuEntry{
			.text = text,
			.baseTextWidth = baseWidth,
			.activeTextWidth = activeWidth,
			.rowCenter = rowCenter };
	};

	const MenuEntry tankEntry =
		createMenuEntry("Play Mech Button", "PLAY WITH MECH", BOTTOM_ROW_CENTER - 2.0f * MENU_ROW_STEP);
	const MenuEntry aircraftEntry =
		createMenuEntry("Play Aircraft Button", "PLAY WITH AIRCRAFT", BOTTOM_ROW_CENTER - MENU_ROW_STEP);
	const MenuEntry exitEntry = createMenuEntry("Exit Button", "EXIT", BOTTOM_ROW_CENTER);

	const auto setMenuActive = [](const MenuEntry& entry, bool active)
	{
		entry.text->SetColor(active ? SELECTED_TEXT_COLOR : ColorRGBA<F32>::GetWhite());
		entry.text->SetFontSize(active ? ACTIVE_MENU_FONT_SIZE : MENU_FONT_SIZE);
	};
	const auto activateMenu = [tankEntry, aircraftEntry, exitEntry, indicatorText, setMenuActive, RIGHT_EDGE](
								  const MenuEntry& activeEntry)
	{
		setMenuActive(tankEntry, activeEntry.text == tankEntry.text);
		setMenuActive(aircraftEntry, activeEntry.text == aircraftEntry.text);
		setMenuActive(exitEntry, activeEntry.text == exitEntry.text);

		const F32 indicatorCenterX =
			RIGHT_EDGE - activeEntry.activeTextWidth - INDICATOR_GAP - INDICATOR_WIDTH * 0.5f;
		indicatorText->GetTransform()->SetLocalPosition(Vector3D<F32>(indicatorCenterX, activeEntry.rowCenter, 0.0f));
	};
	activateMenu(tankEntry);

	WorldSubsystem* worlds = GetWorldSubsystem();
	const auto      selectPreview = [this, tankEntry, aircraftEntry, activateMenu](bool selectAircraft)
	{
		isAircraftSelected = selectAircraft;
		activateMenu(selectAircraft ? aircraftEntry : tankEntry);
	};

	ButtonUI* tankButton = tankEntry.text->GetOwner()->AddComponent<ButtonUI>();
	tankButton->OnEnter() += [selectPreview]()
	{
		selectPreview(false);
	};
	tankButton->OnClick() += [worlds, &game]()
	{
		static_cast<void>(game.RequestWorldChange(worlds->FindWorldByType<World_LevelRock>()));
	};

	ButtonUI* aircraftButton = aircraftEntry.text->GetOwner()->AddComponent<ButtonUI>();
	aircraftButton->OnEnter() += [selectPreview]()
	{
		selectPreview(true);
	};
	aircraftButton->OnClick() += [worlds, &game]()
	{
		static_cast<void>(game.RequestWorldChange(worlds->FindWorldByType<World_LevelGrass>()));
	};

	ButtonUI* exitButton = exitEntry.text->GetOwner()->AddComponent<ButtonUI>();
	exitButton->OnEnter() += [exitEntry, activateMenu]()
	{
		activateMenu(exitEntry);
	};
	exitButton->OnExit() += [this, tankEntry, aircraftEntry, activateMenu]()
	{
		activateMenu(isAircraftSelected ? aircraftEntry : tankEntry);
	};
	exitButton->OnClick() += [worlds]()
	{
		worlds->ExitWorld();
	};
}

void World_Title::OnLateUpdate(SystemContext& context)
{
	const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 DELTA_TIME = time->GetUnscaledDeltaTime();
	cloudYaw = std::fmod(cloudYaw + CLOUD_YAW_SPEED * DELTA_TIME, 360.0f);
	cloudSkybox->GetTransform()->SetLocalRotation(Quaternion<F32>::Euler(0.0f, cloudYaw, 0.0f));

	if (turnProgress >= 1.0f)
	{
		if (isAircraftSelected == isAircraftVisible)
		{
			return;
		}

		isTurnToAircraft = isAircraftSelected;
		turnProgress = 0.0f;
	}

	turnProgress = std::min(1.0f, turnProgress + DELTA_TIME / PREVIEW_TURN_DURATION);
	const F32 EASED_PROGRESS = turnProgress * turnProgress * (3.0f - 2.0f * turnProgress);
	const F32 YAW = turnProgress < 1.0f ? 360.0f * EASED_PROGRESS : 0.0f;
	cameraTransform->SetLocalRotation(Quaternion<F32>::Euler(CAMERA_PITCH, YAW, 0.0f));

	// 카메라가 전시 공간의 반대편을 볼 때 기체를 교체합니다.
	if (turnProgress >= 0.5f && isAircraftVisible != isTurnToAircraft)
	{
		SetDisplayModelVisible(tankTransform, !isTurnToAircraft);
		SetDisplayModelVisible(aircraftTransform, isTurnToAircraft);
		isAircraftVisible = isTurnToAircraft;
	}

	ApplyEnvironment(isTurnToAircraft ? EASED_PROGRESS : 1.0f - EASED_PROGRESS);
}

void World_Title::ApplyEnvironment(F32 nightBlend)
{
	nightSkybox->SetColor(ColorRGBA<F32>(1.0f, 1.0f, 1.0f, nightBlend));
	cloudSkybox->SetColor(ColorRGBA<F32>(1.0f - 0.60f * nightBlend, 1.0f - 0.52f * nightBlend, 1.0f - 0.36f * nightBlend, 1.0f));
	terrainRenderer->SetColor(ColorRGBA<F32>(1.0f, 1.0f, 1.0f, nightBlend));

	titleLight->SetColor(ColorRGBA<F32>(1.0f - 0.28f * nightBlend, 1.0f - 0.14f * nightBlend, 1.0f, 1.0f));
	titleLight->SetIntensity(1.0f - 0.50f * nightBlend);
	titleLight->SetAmbientColor(ColorRGBA<F32>(0.24f - 0.09f * nightBlend, 0.24f - 0.06f * nightBlend, 0.29f, 1.0f));
}
