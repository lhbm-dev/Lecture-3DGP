/**
 * @file
 * @brief 스테이지 결과 화면의 공통 카메라, UI 및 타이틀 복귀 입력 구성 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_ResultBase.hpp"

#include "../Actors/CameraActor.hpp"

#include "../Core/MyGame.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"
#include "Framework/UI.hpp"

#include "World_Title.hpp"

using namespace TUK;

void World_ResultBase::OnEnter(SystemContext& context)
{
	MyGame& game = static_cast<MyGame&>(context.GetApp());

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	const ResultScreenSpec spec = GetResultScreenSpec();

	CameraActor* cameraActor = Instantiate<CameraActor>();
	cameraActor->SetName("Camera");
	cameraActor->GetTransform()->SetLocalPosition(Vector3D<F32>(0.0f, 0.0f, -10.0f));
	cameraActor->GetTransform()->SetLocalRotation(Quaternion<F32>{});
	cameraActor->SetClearColor(ColorRGBA<F32>::GetBlack());
	cameraActor->SetMissingDisplayMessage(spec.missingDisplayMessage);

	const TextureAsset*    fontTexture = assets->LoadAsset<TextureAsset>("Content/Fonts/BMHANNAPro_0.dds");
	const BitmapFontAsset* fontAsset = assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMHANNAPro.tukfont");
	const MaterialAsset*   textMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat");
	ASSERT_FMT(fontTexture, "결과 화면 글꼴 텍스처를 불러오지 못했습니다: Content/Fonts/BMHANNAPro_0.dds");
	ASSERT_FMT(fontAsset, "결과 화면 글꼴을 불러오지 못했습니다: Content/Fonts/BMHANNAPro.tukfont");
	ASSERT_FMT(textMaterial, "결과 화면 텍스트 머티리얼을 불러오지 못했습니다: Content/Materials/TextUI.tukmat");

	TextWidget* titleWidget = Instantiate<TextWidget>();
	titleWidget->SetName(spec.titleActorName);
	titleWidget->SetRect({ 0.0f, -48.0f }, { 400.0f, 72.0f });
	titleWidget->SetTexture(fontTexture);
	titleWidget->SetFont(fontAsset);
	titleWidget->SetMaterial(textMaterial);
	titleWidget->SetText(std::string(spec.titleText));
	titleWidget->SetFontSize(60.0f);
	titleWidget->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);
	titleWidget->SetColor(ColorRGBA<F32>::GetWhite());

	TextWidget* returnWidget = Instantiate<TextWidget>();
	returnWidget->SetName("Return To Title Button");
	returnWidget->SetRect({ 0.0f, 56.0f }, { 400.0f, 56.0f });
	returnWidget->SetTexture(fontTexture);
	returnWidget->SetFont(fontAsset);
	returnWidget->SetMaterial(textMaterial);
	returnWidget->SetText("RETURN TO TITLE");
	returnWidget->SetFontSize(36.0f);
	returnWidget->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);
	returnWidget->SetColor(ColorRGBA<F32>::GetWhite());

	ButtonUI* returnButton = returnWidget->GetButton();
	returnButton->OnEnter() += [returnWidget]()
	{
		returnWidget->SetColor(ColorRGBA<F32>::GetYellow());
	};
	returnButton->OnExit() += [returnWidget]()
	{
		returnWidget->SetColor(ColorRGBA<F32>::GetWhite());
	};
	returnButton->OnClick() += [this, &game]()
	{
		WorldSubsystem* worlds = GetWorldSubsystem();
		static_cast<void>(game.RequestWorldChange(worlds->FindWorldByType<World_Title>()));
	};

	InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	if (InputAction* cancelAction = input->GetAction("Cancel"))
	{
		returnListenerId = cancelAction->OnStarted().AddListener(
			[this, &game](const InputActionContext&)
			{
				WorldSubsystem* worlds = GetWorldSubsystem();
				static_cast<void>(game.RequestWorldChange(worlds->FindWorldByType<World_Title>()));
			});
	}
}

void World_ResultBase::OnExit(SystemContext& context)
{
	if (returnListenerId == -1)
	{
		return;
	}

	InputSubsystem* input = context.GetAppSubsystem<InputSubsystem>();
	ASSERT_FMT(input, "InputSubsystem을 찾을 수 없습니다.");

	if (InputAction* cancelAction = input->GetAction("Cancel"))
	{
		cancelAction->OnStarted().RemoveListener(returnListenerId);
	}

	returnListenerId = -1;
}
