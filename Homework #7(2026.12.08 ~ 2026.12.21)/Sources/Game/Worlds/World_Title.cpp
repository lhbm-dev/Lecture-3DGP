/**
 * @file
 * @brief 타이틀 메뉴와 플레이어 기체 미리보기를 구성합니다.
 */

#include "Precompiled.hpp"
#include "World_Title.hpp"

#include <algorithm>
#include <optional>
#include <utility>

#include "../Actors/CameraActor.hpp"
#include "../Actors/DirectionalLightActor.hpp"
#include "../Actors/SkyboxActor.hpp"
#include "../Actors/TerrainActor.hpp"

#include "../Core/MyGame.hpp"

#include "Framework/Platform.hpp"

#include "World_LevelGrass.hpp"
#include "World_LevelRock.hpp"

using namespace TUK;

void World_Title::PlaceAircraftOnTerrain(Actor* aircraft, const Terrain* terrain) const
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
		const F32           offset = terrain->SampleHeightAtWorldPosition(contact) - contact.GetY();
		heightOffset = heightOffset ? std::max(*heightOffset, offset) : offset;
	}

	ASSERT_FMT(heightOffset.has_value(), "착륙 스키드를 찾을 수 없습니다.");

	Vector3D<F32> position = root->GetWorldPosition();
	position.SetY(position.GetY() + *heightOffset);
	root->SetWorldPosition(position);
}

void World_Title::SetDisplayModelVisible(Transform* root, bool visible) const
{
	for (Transform* node : root->GetOwner()->GetComponentsInChildren<Transform>(true))
	{
		node->GetOwner()->SetEnabled(visible);
	}
}

void World_Title::CreateSkyboxes()
{
	constexpr F32 INITIAL_CLOUD_YAW = -28.0f;
	constexpr F32 CLOUD_YAW_SPEED = 1.2f;
	constexpr F32 CELESTIAL_PITCH = 6.0f;

	SkyboxActor* daySkybox = Instantiate<SkyboxActor>();
	daySkybox->SetName("Skybox Day");
	daySkybox->SetCubemapPath("Content/Cubemaps/RetroDaySky.dds");
	daySkybox->SetInitialYaw(-36.0f);

	SkyboxActor* sunActor = Instantiate<SkyboxActor>();
	sunActor->SetName("Skybox Sun");
	sunActor->SetCubemapPath("Content/Cubemaps/RetroSunV2.dds");
	sunActor->SetInitialPitch(CELESTIAL_PITCH);
	sunDirection = sunActor->GetTransform()->GetWorldRotation() * SkyboxActor::SUN_DIRECTION.GetNormalized();

	SkyboxActor* nightActor = Instantiate<SkyboxActor>();
	nightActor->SetName("Skybox Night");
	nightActor->SetCubemapPath("Content/Cubemaps/RetroNightSky.dds");
	nightActor->SetInitialYaw(48.0f);
	nightSkybox = nightActor->GetSkyboxRenderer();

	SkyboxActor* moonActor = Instantiate<SkyboxActor>();
	moonActor->SetName("Skybox Moon");
	moonActor->SetCubemapPath("Content/Cubemaps/RetroMoon.dds");
	moonActor->SetInitialPitch(CELESTIAL_PITCH);
	moonDirection = moonActor->GetTransform()->GetWorldRotation() * SkyboxActor::MOON_DIRECTION.GetNormalized();
	moonSkybox = moonActor->GetSkyboxRenderer();

	// 낮 레이어 위에 밤 하늘과 달을 전환 비율로 합성하고 구름을 마지막에 그립니다.
	SkyboxActor* cloudActor = Instantiate<SkyboxActor>();
	cloudActor->SetName("Skybox Cloud");
	cloudActor->SetCubemapPath("Content/Cubemaps/RetroCloudLayer.dds");
	cloudActor->SetInitialYaw(INITIAL_CLOUD_YAW);
	cloudActor->SetYawSpeed(CLOUD_YAW_SPEED);
	cloudActor->SetUseUnscaledTime(true);
	cloudSkybox = cloudActor->GetSkyboxRenderer();
}

void World_Title::OnEnter(SystemContext& context)
{
	constexpr F32 CAMERA_HEIGHT = 0.68f;
	constexpr F32 CAMERA_PITCH = -3.0f;

	AssetSubsystem*         assets = context.GetAppSubsystem<AssetSubsystem>();
	const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");
	ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

	const Display* display = displays->GetDisplay(0);
	ASSERT_FMT(display, "타이틀 화면을 표시할 디스플레이가 없습니다.");

	const Vector2D<I32> clientSize = display->GetClientSize();

	CreateSkyboxes();

	TerrainActor* terrainActor = Instantiate<TerrainActor>();
	terrainActor->SetName("Title Terrain");
	terrainActor->SetTerrainAsset(assets->LoadAsset<TerrainAsset>("Content/Terrains/Terrain_Title.tukterrain"));
	terrainActor->SetMaterialPath("Content/Materials/TitleTerrain.tukmat");
	terrainActor->SetColliderEnabled(false);

	const Terrain* terrain = terrainActor->GetTerrain();
	ASSERT_FMT(terrain->IsValid(), "타이틀 지형을 불러오지 못했습니다.");

	terrainRenderer = terrainActor->GetMeshRenderer();

	Vector3D<F32>       tankPosition(-1.8f, 0.0f, 0.0f);
	const Vector3D<F32> aircraftPosition(-3.6f, 0.0f, 0.0f);
	tankPosition.SetY(terrain->SampleHeightAtWorldPosition(tankPosition) - 0.15f);

	// 전시 모델만 배치해 전투 입력과 물리 동작이 타이틀에 개입하지 않도록 합니다.
	const ModelAsset* tank = assets->LoadAsset<ModelAsset>("Content/Models/RetroPlayerTank.tukmodel");
	const ModelAsset* aircraft = assets->LoadAsset<ModelAsset>("Content/Models/RetroPlayerHeli.tukmodel");
	ASSERT_FMT(tank, "전시용 전차 모델을 불러오지 못했습니다.");
	ASSERT_FMT(aircraft, "전시용 헬기 모델을 불러오지 못했습니다.");

	// 포신과 로터의 길이가 달라도 두 기체의 전면과 왼쪽 면을 비슷한 각도로 담습니다.
	Actor* tankActor = Instantiate(tank, tankPosition, Quaternion<F32>::Euler(0.0f, 206.0f, 0.0f));
	Actor* aircraftActor = Instantiate(aircraft, aircraftPosition, Quaternion<F32>::Euler(0.0f, 198.0f, 0.0f));
	ASSERT_FMT(tankActor, "전시용 전차를 생성하지 못했습니다.");
	ASSERT_FMT(aircraftActor, "전시용 헬기를 생성하지 못했습니다.");

	PlaceAircraftOnTerrain(aircraftActor, terrain);
	tankTransform = tankActor->GetTransform();
	aircraftTransform = aircraftActor->GetTransform();
	SetDisplayModelVisible(aircraftTransform, false);

	Vector3D<F32> cameraPosition(-0.8f, 0.0f, -11.0f);
	cameraPosition.SetY(terrain->SampleHeightAtWorldPosition(cameraPosition) + CAMERA_HEIGHT);

	CameraActor* cameraActor = Instantiate<CameraActor>();
	cameraActor->SetName("Title Camera");
	cameraActor->GetTransform()->SetLocalPosition(cameraPosition);
	cameraActor->GetTransform()->SetLocalRotation(Quaternion<F32>::Euler(CAMERA_PITCH, 0.0f, 0.0f));
	cameraActor->SetClearColor(ColorRGBA<F32>(0.06f, 0.07f, 0.10f, 1.0f));
	cameraActor->SetFieldOfView(48.0f);
	cameraActor->SetMissingDisplayMessage("타이틀 화면을 표시할 디스플레이가 없습니다.");
	cameraTransform = cameraActor->GetTransform();

	titleLight = Instantiate<DirectionalLightActor>();
	titleLight->SetName("Title Directional Light");
	titleLight->GetLight()->SetDirection(Vector3D<F32>::GetForward());

	selectedMenuIndex.reset();
	menuConfirmTime.reset();
	isAircraftSelected = false;
	isAircraftVisible = false;
	isTurnToAircraft = false;
	turnProgress = 1.0f;
	ApplyEnvironment(0.0f);
	CreateMenuLayout(assets, clientSize);
	BindMenuEvents();
	SelectPreview(false);
}

TextWidget* World_Title::CreateMenuText(
	const TextureAsset*     fontTexture,
	const BitmapFontAsset*  font,
	const MaterialAsset*    textMaterial,
	std::string_view        name,
	std::string             label,
	const Vector2D<F32>&    position,
	const Vector2D<F32>&    size,
	F32                     fontSize,
	TextHorizontalAlignment alignment,
	const ColorRGBA<F32>&   color)
{
	TextWidget* widget = Instantiate<TextWidget>();
	widget->SetName(name);
	widget->SetRect(position, size);
	widget->SetTexture(fontTexture);
	widget->SetFont(font);
	widget->SetMaterial(textMaterial);
	widget->SetText(std::move(label));
	widget->SetFontSize(fontSize);
	widget->SetHorizontalAlignment(alignment);
	widget->SetColor(color);
	return widget;
}

World_Title::MenuEntry World_Title::CreateMenuEntry(
	const TextureAsset*    fontTexture,
	const BitmapFontAsset* font,
	const MaterialAsset*   textMaterial,
	std::string_view       name,
	std::string            label,
	F32                    rowCenter)
{
	constexpr F32 MENU_ROW_HEIGHT = 64.0f;
	constexpr F32 MENU_FONT_SIZE = 58.0f;
	constexpr F32 MENU_GLYPH_WIDTH_SCALE = 0.88f;
	constexpr F32 BUTTON_HIT_PADDING_X = 28.0f;

	TextWidget* widget = CreateMenuText(
		fontTexture,
		font,
		textMaterial,
		name,
		label,
		{ menuRightEdge, rowCenter },
		{ 140.0f, MENU_ROW_HEIGHT },
		MENU_FONT_SIZE,
		TextHorizontalAlignment::RIGHT);
	TextView* text = widget->GetTextView();
	text->SetFont(font);
	text->SetGlyphWidthScale(MENU_GLYPH_WIDTH_SCALE);
	widget->SetGlyphWidthScale(MENU_GLYPH_WIDTH_SCALE);

	const F32 baseWidth = text->MeasureTextWidth(label, MENU_FONT_SIZE);
	const F32 activeWidth = baseWidth;
	const F32 hitWidth = std::max(140.0f, baseWidth + BUTTON_HIT_PADDING_X);
	widget->SetRect({ menuRightEdge - hitWidth * 0.5f, rowCenter }, { hitWidth, MENU_ROW_HEIGHT });

	return MenuEntry{ .widget = widget, .activeTextWidth = activeWidth, .rowCenter = rowCenter };
}

void World_Title::ActivateMenuEntry(USize activeIndex)
{
	constexpr F32 MENU_ROW_HEIGHT = 64.0f;
	constexpr F32 MENU_FONT_SIZE = 58.0f;
	constexpr F32 INDICATOR_WIDTH = 36.0f;
	constexpr F32 INDICATOR_GAP = 18.0f;

	for (USize index = 0; index < menuEntries.size(); ++index)
	{
     menuEntries[index].widget->SetFontSize(MENU_FONT_SIZE);
	}

	const MenuEntry& activeEntry = menuEntries[activeIndex];
	const F32        indicatorCenterX = menuRightEdge - activeEntry.activeTextWidth - INDICATOR_GAP - INDICATOR_WIDTH * 0.5f;
	indicatorWidget->SetRect({ indicatorCenterX, activeEntry.rowCenter }, { INDICATOR_WIDTH, MENU_ROW_HEIGHT });
	indicatorWidget->SetEnabled(true);
}

void World_Title::SelectPreview(bool selectAircraft)
{
	isAircraftSelected = selectAircraft;
	selectedMenuIndex = selectAircraft ? 1 : 0;
	ActivateMenuEntry(*selectedMenuIndex);
}

void World_Title::CreateMenuLayout(AssetSubsystem* assets, const Vector2D<I32>& clientSize)
{
	const TextureAsset* logoTexture = assets->LoadAsset<TextureAsset>("Content/Fonts/PSX-Bevel_0.dds");
	ASSERT_FMT(logoTexture, "타이틀 글꼴 텍스처를 불러오지 못했습니다: Content/Fonts/PSX-Tower_0.dds");

	const BitmapFontAsset* logoFont = assets->LoadAsset<BitmapFontAsset>("Content/Fonts/PSX-Bevel.tukfont");
	ASSERT_FMT(logoFont, "타이틀 글꼴을 불러오지 못했습니다: Content/Fonts/PSX-Tower.tukfont");

	const TextureAsset* menuTexture = assets->LoadAsset<TextureAsset>("Content/Fonts/PSX-Tower_0.dds");
	ASSERT_FMT(menuTexture, "타이틀 메뉴 글꼴 텍스처를 불러오지 못했습니다: Content/Fonts/PSX-Tower_0.dds");

	const BitmapFontAsset* menuFont = assets->LoadAsset<BitmapFontAsset>("Content/Fonts/PSX-Tower.tukfont");
	ASSERT_FMT(menuFont, "타이틀 메뉴 글꼴을 불러오지 못했습니다: Content/Fonts/PSX-Tower.tukfont");

	const MaterialAsset* textMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat");
	ASSERT_FMT(textMaterial, "타이틀 텍스트 머티리얼을 불러오지 못했습니다: Content/Materials/TextUI.tukmat");

	constexpr F32        SCREEN_MARGIN_X = 48.0f;
	constexpr F32        TOP_MARGIN = 44.0f;
	constexpr F32        BOTTOM_MARGIN = 26.0f;
	constexpr F32        LOGO_WIDTH = 760.0f;
	constexpr F32        LOGO_HEIGHT = 68.0f;
	constexpr F32        SUBTITLE_GAP = 10.0f;
	constexpr F32        SUBTITLE_WIDTH = 280.0f;
	constexpr F32        SUBTITLE_HEIGHT = 28.0f;
	constexpr F32        STUDENT_INFO_WIDTH = 440.0f;
	constexpr F32        STUDENT_INFO_HEIGHT = 28.0f;
	constexpr F32        MENU_ROW_HEIGHT = 64.0f;
	constexpr F32        MENU_ROW_STEP = 74.0f;
	constexpr F32        ACTIVE_MENU_FONT_SIZE = 58.0f * 1.08f;
	constexpr F32        INDICATOR_WIDTH = 36.0f;
	const ColorRGBA<F32> selectedTextColor(1.0f, 0.84f, 0.45f, 1.0f);

	const F32 halfWidth = static_cast<F32>(clientSize.GetX()) * 0.5f;
	const F32 halfHeight = static_cast<F32>(clientSize.GetY()) * 0.5f;
	const F32 leftEdge = -halfWidth + SCREEN_MARGIN_X;
	menuRightEdge = halfWidth - SCREEN_MARGIN_X;
	const F32 logoCenterY = -halfHeight + TOP_MARGIN + LOGO_HEIGHT * 0.5f;
	const F32 subtitleCenterY = logoCenterY + LOGO_HEIGHT * 0.5f + SUBTITLE_GAP + SUBTITLE_HEIGHT * 0.5f;
	const F32 bottomRowCenter = halfHeight - BOTTOM_MARGIN - MENU_ROW_HEIGHT * 0.5f;

	static_cast<void>(CreateMenuText(
		logoTexture,
		logoFont,
		textMaterial,
		"Title Logo",
		"3D GAME PROGRAMMING",
		{ menuRightEdge - LOGO_WIDTH * 0.5f, logoCenterY },
		{ LOGO_WIDTH, LOGO_HEIGHT },
		64.0f,
		TextHorizontalAlignment::RIGHT));

	static_cast<void>(CreateMenuText(
		logoTexture,
		logoFont,
		textMaterial,
		"Title Subtitle",
		"3RD HOMEWORK",
		{ menuRightEdge - SUBTITLE_WIDTH * 0.5f, subtitleCenterY },
		{ SUBTITLE_WIDTH, SUBTITLE_HEIGHT },
		24.0f,
		TextHorizontalAlignment::RIGHT,
		ColorRGBA<F32>(0.88f, 0.84f, 0.72f, 0.92f)));

	static_cast<void>(CreateMenuText(
		logoTexture,
		logoFont,
		textMaterial,
		"Student Info",
		"2023180030 LEE HYEOUN BEOM",
		{ leftEdge + STUDENT_INFO_WIDTH * 0.5f, halfHeight - BOTTOM_MARGIN - STUDENT_INFO_HEIGHT * 0.5f },
		{ STUDENT_INFO_WIDTH, STUDENT_INFO_HEIGHT },
		20.0f,
		TextHorizontalAlignment::LEFT,
		ColorRGBA<F32>(0.92f, 0.93f, 0.96f, 0.82f)));

	indicatorWidget = CreateMenuText(
		menuTexture,
		menuFont,
		textMaterial,
		"Menu Indicator",
		">",
		{ menuRightEdge, bottomRowCenter },
		{ INDICATOR_WIDTH, MENU_ROW_HEIGHT },
		ACTIVE_MENU_FONT_SIZE,
		TextHorizontalAlignment::RIGHT,
		selectedTextColor);
	indicatorWidget->SetEnabled(false);

	menuEntries[0] = CreateMenuEntry(
		menuTexture,
		menuFont,
		textMaterial,
		"Play Mech Button",
		"PLAY WITH MECH",
		bottomRowCenter - 2.0f * MENU_ROW_STEP);
	menuEntries[1] = CreateMenuEntry(
		menuTexture,
		menuFont,
		textMaterial,
		"Play Aircraft Button",
		"PLAY WITH AIRCRAFT",
		bottomRowCenter - MENU_ROW_STEP);
	menuEntries[2] = CreateMenuEntry(
		menuTexture,
		menuFont,
		textMaterial,
		"Exit Button",
		"EXIT",
		bottomRowCenter);
}

void World_Title::BindMenuEvents()
{
	WorldSubsystem* worlds = GetWorldSubsystem();

	for (USize index = 0; index < 2; ++index)
	{
		ButtonUI* button = menuEntries[index].widget->GetButton();
		button->OnClick() += [this, index]()
		{
			if (menuConfirmTime)
			{
				return;
			}

			if (selectedMenuIndex == index)
			{
				menuConfirmTime = 0.0f;
				return;
			}

			SelectPreview(index == 1);
		};
	}

	ButtonUI* exitButton = menuEntries[2].widget->GetButton();
	exitButton->OnClick() += [worlds]()
	{
		worlds->ExitWorld();
	};
}

void World_Title::OnLateUpdate(SystemContext& context)
{
	constexpr F32 PREVIEW_TURN_DURATION = 0.85f;
	constexpr F32 CAMERA_PITCH = -3.0f;

	const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(time, "TimeSubsystem을 찾을 수 없습니다.");

	constexpr F32 CONFIRM_BLINK_INTERVAL = 0.1f;
	constexpr U32 CONFIRM_BLINK_STEPS = 6;
	const F32     deltaTime = time->GetUnscaledDeltaTime();
	bool          hideConfirmedButton = false;

	if (menuConfirmTime)
	{
		*menuConfirmTime += deltaTime;
		constexpr F32 CONFIRM_DURATION = CONFIRM_BLINK_INTERVAL * CONFIRM_BLINK_STEPS;
		if (*menuConfirmTime >= CONFIRM_DURATION)
		{
			menuConfirmTime.reset();

			WorldSubsystem* worlds = GetWorldSubsystem();
			WorldBase*      target = selectedMenuIndex == 0
				? static_cast<WorldBase*>(worlds->FindWorldByType<World_LevelRock>())
				: worlds->FindWorldByType<World_LevelGrass>();
			MyGame&         game = static_cast<MyGame&>(context.GetApp());
			static_cast<void>(game.RequestWorldChange(target));
		}
		else
		{
			const U32 blinkStep = static_cast<U32>(*menuConfirmTime / CONFIRM_BLINK_INTERVAL);
			hideConfirmedButton = blinkStep % 2 == 0;
		}
	}

	for (USize index = 0; index < menuEntries.size(); ++index)
	{
		TextWidget*    widget = menuEntries[index].widget;
		const bool     isSelected = selectedMenuIndex == index;
		const bool     isHovered = widget->GetButton()->IsHovered();
		ColorRGBA<F32> color = isSelected
			? ColorRGBA<F32>(1.0f, 0.84f, 0.45f, 1.0f)
			: ColorRGBA<F32>::GetWhite();

		if (isHovered || (isSelected && menuConfirmTime))
		{
            color = ColorRGBA<F32>(1.0f, 0.84f, 0.45f, 1.0f);
		}

		color.SetA(isSelected && hideConfirmedButton ? 0.0f : 1.0f);
		widget->SetColor(color);
	}

	if (turnProgress >= 1.0f)
	{
		if (isAircraftSelected == isAircraftVisible)
		{
			return;
		}

		isTurnToAircraft = isAircraftSelected;
		turnProgress = 0.0f;
	}

	turnProgress = std::min(1.0f, turnProgress + deltaTime / PREVIEW_TURN_DURATION);
	const F32 easedProgress = turnProgress * turnProgress * (3.0f - 2.0f * turnProgress);
	const F32 yaw = turnProgress < 1.0f ? 360.0f * easedProgress : 0.0f;
	cameraTransform->SetLocalRotation(Quaternion<F32>::Euler(CAMERA_PITCH, yaw, 0.0f));

	// 카메라가 전시 공간의 반대편을 볼 때 기체를 교체합니다.
	if (turnProgress >= 0.5f && isAircraftVisible != isTurnToAircraft)
	{
		SetDisplayModelVisible(tankTransform, !isTurnToAircraft);
		SetDisplayModelVisible(aircraftTransform, isTurnToAircraft);
		isAircraftVisible = isTurnToAircraft;
	}

	ApplyEnvironment(isTurnToAircraft ? easedProgress : 1.0f - easedProgress);
}

void World_Title::ApplyEnvironment(F32 nightBlend)
{
	nightSkybox->SetColor(ColorRGBA<F32>(1.0f, 1.0f, 1.0f, nightBlend));
	moonSkybox->SetColor(ColorRGBA<F32>(1.0f, 1.0f, 1.0f, nightBlend));
	cloudSkybox->SetColor(ColorRGBA<F32>(1.0f - 0.60f * nightBlend, 1.0f - 0.52f * nightBlend, 1.0f - 0.36f * nightBlend, 1.0f));
	terrainRenderer->SetColor(ColorRGBA<F32>(1.0f, 1.0f, 1.0f, nightBlend));

	constexpr F32 LIGHT_DISTANCE = 50.0f;
	const auto    toCelestial = Vector3D<F32>::Lerp(sunDirection, moonDirection, nightBlend).GetNormalized();
	Transform*    lightTransform = titleLight->GetTransform();
	lightTransform->SetLocalPosition(toCelestial * LIGHT_DISTANCE);
	lightTransform->LookAt(Vector3D<F32>::GetZero());

	titleLight->SetColor(ColorRGBA<F32>(1.0f - 0.28f * nightBlend, 1.0f - 0.14f * nightBlend, 1.0f, 1.0f));
	titleLight->SetIntensity(1.0f - 0.50f * nightBlend);
	titleLight->SetAmbientColor(ColorRGBA<F32>(0.24f - 0.09f * nightBlend, 0.24f - 0.06f * nightBlend, 0.29f, 1.0f));
}
