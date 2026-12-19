/**
 * @file
 * @brief HUD 게이지의 구성과 표시 갱신을 정의합니다.
 */

#include "Precompiled.hpp"
#include "HudGaugeActor.hpp"

#include <algorithm>
#include <format>

#include "Framework/Content.hpp"

using namespace TUK;

bool HudGaugeActor::Initialize(
	AssetSubsystem* assets,
	USize row,
	const ColorRGBA<F32>& fillColor,
	std::string_view labelText,
	F32 extraOffsetY)
{
	const TextureAsset*  backgroundTexture = assets->LoadAsset<TextureAsset>("Content/Textures/HUDGaugeBackground.dds");
	const TextureAsset*  frameTexture = assets->LoadAsset<TextureAsset>("Content/Textures/HUDGaugeFrame.dds");
	const MaterialAsset* material = assets->LoadAsset<MaterialAsset>("Content/Materials/ImageUI.tukmat");
	const bool           hasRequiredAssets = backgroundTexture && frameTexture && material;
	if (!hasRequiredAssets)
	{
		return false;
	}

	constexpr F32 GAUGE_ROW_GAP = 8.0f;
	constexpr F32 GAUGE_BASE_Y = 180.0f;
	centerY = GAUGE_BASE_Y + static_cast<F32>(row) * (GAUGE_HEIGHT + GAUGE_ROW_GAP) + extraOffsetY;
	fillOpacity = fillColor.GetA();

	if (!labelText.empty())
	{
		constexpr F32 LABEL_HEIGHT = 22.0f;
		constexpr F32 LABEL_GAP = 4.0f;
		constexpr F32 LABEL_FONT_SIZE = 18.0f;
		const F32     labelCenterY = centerY - GAUGE_HEIGHT * 0.5f - LABEL_GAP - LABEL_HEIGHT * 0.5f;

		label = GetWorld()->Instantiate<TextWidget>();
		label->GetTransform()->SetParent(GetTransform());
		label->SetName(std::format("{} Label", GetName()));
		label->SetRect({ 0.0f, labelCenterY }, { GAUGE_WIDTH, LABEL_HEIGHT });
		label->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);
        label->SetTexture(assets->LoadAsset<TextureAsset>("Content/Fonts/PSX-Stencil_0.dds"));
		label->SetFont(assets->LoadAsset<BitmapFontAsset>("Content/Fonts/PSX-Stencil.tukfont"));
		label->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat"));
		label->SetFontSize(LABEL_FONT_SIZE);
		SetLabel(labelText);
	}

	background = CreateLayer(
		"Background", backgroundTexture, material, ColorRGBA<F32>(0.08f, 0.09f, 0.11f, GAUGE_BACKGROUND_OPACITY));
	fill = CreateLayer("Fill", backgroundTexture, material, fillColor);
	frame = CreateLayer("Frame", frameTexture, material, ColorRGBA<F32>::GetWhite());

	transition.SetOpenDuration(0.20f);
	transition.SetCloseDuration(0.35f);
	transition.SetCurve(AnimationCurve::SmoothStep(0.0f, 0.0f, 1.0f, 1.0f));
	SetVisible(false);
	return true;
}

void HudGaugeActor::Update(F32 remainingSeconds, F32 totalDuration)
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

void HudGaugeActor::UpdateRatio(F32 ratio) const noexcept
{
	const F32 clampedRatio = std::clamp(ratio, 0.0f, 1.0f);
	background->SetEnabled(true);
	frame->SetEnabled(true);
	if (label && !label->IsDestroyed())
	{
		label->SetEnabled(true);
	}

	if (clampedRatio <= 0.0f)
	{
		fill->SetEnabled(false);
		return;
	}

	const F32 fillWidth = GAUGE_WIDTH * clampedRatio;
	const F32 fillCenterX = left + INNER_LEFT_RATIO * GAUGE_WIDTH * (1.0f - clampedRatio) + fillWidth * 0.5f;

	fill->SetRect({ fillCenterX, centerY }, { fillWidth, GAUGE_HEIGHT });
	fill->SetEnabled(true);
}

void HudGaugeActor::SetActive(bool active) noexcept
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

void HudGaugeActor::UpdateTransition(SystemContext& context)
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

	const F32 opacity = transition.GetEvaluatedProgress();
	background->SetOpacity(GAUGE_BACKGROUND_OPACITY * opacity);
	fill->SetOpacity(fillOpacity * opacity);
	frame->SetOpacity(opacity);

	if (label)
	{
		label->SetOpacity(opacity);
	}
}

void HudGaugeActor::SetVisible(bool visible) const noexcept
{
	if (background && !background->IsDestroyed())
	{
		background->SetEnabled(visible);
	}

	if (fill && !fill->IsDestroyed())
	{
		fill->SetEnabled(visible);
	}

	if (frame && !frame->IsDestroyed())
	{
		frame->SetEnabled(visible);
	}

	if (label && !label->IsDestroyed())
	{
		label->SetEnabled(visible);
	}
}

TransitionState HudGaugeActor::GetTransitionState() const noexcept
{
	return transition.GetState();
}

void HudGaugeActor::SetLabel(std::string_view text)
{
	if (!label || labelText == text)
	{
		return;
	}

	labelText = text;
	label->SetText(labelText);
}

void HudGaugeActor::SetFillColor(const ColorRGBA<F32>& color) noexcept
{
	fill->SetColor(color);
}

ImageWidget* HudGaugeActor::CreateLayer(
	std::string_view suffix,
	const TextureAsset* texture,
	const MaterialAsset* material,
	const ColorRGBA<F32>& color)
{
	ImageWidget* layer = GetWorld()->Instantiate<ImageWidget>();
	layer->GetTransform()->SetParent(GetTransform());
	layer->SetName(std::format("{} {}", GetName(), suffix));
	layer->SetRect({ 0.0f, centerY }, { GAUGE_WIDTH, GAUGE_HEIGHT });
	layer->SetImage(texture);
	layer->SetMaterial(material);
	layer->SetColor(color);
	return layer;
}
