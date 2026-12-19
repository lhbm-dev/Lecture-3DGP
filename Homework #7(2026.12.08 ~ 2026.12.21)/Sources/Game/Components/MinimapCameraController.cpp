/**
 * @file
 * @brief 미니맵 카메라 추적과 좌표 표시를 정의합니다.
 */

#include "Precompiled.hpp"
#include "MinimapCameraController.hpp"

#include <algorithm>
#include <format>
#include <string>
#include <utility>

#include "Framework/Math.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

void MinimapCameraController::Initialize(const SystemContext& context, AssetSubsystem* assets)
{
	constexpr F32 MINIMAP_NEAR_PLANE = 1.0f;
	constexpr F32 MINIMAP_FAR_PLANE = 700.0f;

	const Quaternion<F32> topDownRotation =
		Quaternion<F32>::LookRotation(Vector3D<F32>::GetDown(), Vector3D<F32>::GetForward());
	GetTransform()->SetLocalPosition({ 0.0f, CAMERA_HEIGHT, 0.0f });
	GetTransform()->SetLocalRotation(topDownRotation);
	minimapCamera = GetOwner()->AddComponent<Camera>();
	minimapCamera->SetProjectionType(CameraProjectionType::ORTHOGRAPHIC);
	minimapCamera->SetDirectionalShadowsEnabled(false);
	minimapCamera->SetOrthoSize(MINIMAP_ORTHO_SIZE);
	minimapCamera->SetNearPlane(MINIMAP_NEAR_PLANE);
	minimapCamera->SetFarPlane(MINIMAP_FAR_PLANE);
	minimapCamera->SetClearColor(ColorRGBA<F32>(0.08f, 0.10f, 0.09f, 1.0f));

	const TextureAsset*    fontTexture = assets->LoadAsset<TextureAsset>("Content/Fonts/PSX-Chamfer_0.dds");
	const BitmapFontAsset* font = assets->LoadAsset<BitmapFontAsset>("Content/Fonts/PSX-Chamfer.tukfont");
	const MaterialAsset*   textMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat");

	const auto createCoordinateText =
		[this, fontTexture, font, textMaterial](std::string_view name, TextHorizontalAlignment alignment)
	{
		Actor* actor = GetWorld()->Instantiate();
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
			std::format("Minimap {} Label", MINIMAP_AXIS_LABELS[axis]),
			TextHorizontalAlignment::RIGHT);
		minimapCoordinateLabels[axis]->SetText(std::string(MINIMAP_AXIS_LABELS[axis]));
		minimapCoordinateValues[axis] = createCoordinateText(
			std::format("Minimap {} Value", MINIMAP_AXIS_LABELS[axis]),
			TextHorizontalAlignment::LEFT);
	}

	Refresh(context);
}

void MinimapCameraController::Refresh(const SystemContext& context)
{
	constexpr F32 MINIMAP_EXPANDED_ORTHO_SIZE = 360.0f;
	constexpr I32 MINIMAP_MARGIN = 24;
	constexpr I32 MINIMAP_MIN_SIZE = 160;
	constexpr I32 MINIMAP_MAX_SIZE = 260;
	constexpr I32 MINIMAP_EXPANDED_MIN_SIZE = 240;
	constexpr I32 MINIMAP_EXPANDED_MAX_SIZE = 380;

	if (!minimapCamera || minimapCamera->IsDestroyed())
	{
		return;
	}

	const Actor* cameraActor = minimapCamera->GetOwner();
	if (!cameraActor || cameraActor->IsDestroyed())
	{
		return;
	}

	const Actor* player = GetWorld()->FindActorByTag("Player");
	const bool   hasPlayer = player && !player->IsDestroyed();

	Vector3D<F32> playerPosition{};
	if (hasPlayer)
	{
		playerPosition = player->GetTransform()->GetWorldPosition();
		minimapCamera->GetTransform()->SetWorldPosition(
			Vector3D<F32>(playerPosition.GetX(), CAMERA_HEIGHT, playerPosition.GetZ()));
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
			labelWidths[axis] = minimapCoordinateLabels[axis]->MeasureTextWidth(MINIMAP_AXIS_LABELS[axis], MAX_FONT_SIZE) /
				MAX_FONT_SIZE;
			valueWidths[axis] = minimapCoordinateValues[axis]->MeasureTextWidth(coordinateTexts[axis], MAX_FONT_SIZE) /
				MAX_FONT_SIZE;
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

void MinimapCameraController::ToggleExpanded(const SystemContext& context)
{
	isMinimapExpanded = !isMinimapExpanded;
	Refresh(context);
}

const Camera* MinimapCameraController::GetCamera() const noexcept
{
	return minimapCamera;
}
