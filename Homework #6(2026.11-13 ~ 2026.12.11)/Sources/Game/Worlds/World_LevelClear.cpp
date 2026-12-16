/**
 * @file
 * @brief 게임 클리어 화면과 타이틀 복귀 입력 구성 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelClear.hpp"

#include "../Core/MyGame.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/UI.hpp"

#include "World_Title.hpp"

using namespace TUK;

void World_LevelClear::OnEnter(SystemContext& context)
{
	MyGame& game = static_cast<MyGame&>(context.GetApp());

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	{
		Actor* cameraActor = Instantiate();
		cameraActor->SetName("Camera");
		cameraActor->SetTag("Main Camera");

		Transform* cameraTransform = cameraActor->GetTransform();
		cameraTransform->SetLocalRotation(Quaternion<F32>{});
		cameraTransform->SetLocalPosition(Vector3D<F32>(0.0f, 0.0f, -10.0f));

		const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
		ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

		const Display* display = displays->GetDisplay(0);
		ASSERT_FMT(display, "게임 클리어 화면을 표시할 디스플레이가 없습니다.");

		const Vector2D<I32> clientSize = display->GetClientSize();
		Camera*             camera = cameraActor->AddComponent<Camera>();
		camera->SetViewport(
			CD3DX12_VIEWPORT(0.0f, 0.0f, static_cast<F32>(clientSize.GetX()), static_cast<F32>(clientSize.GetY())));
		camera->SetScissorRect(CD3DX12_RECT(0, 0, clientSize.GetX(), clientSize.GetY()));
		camera->SetClearColor(ColorRGBA<F32>::GetBlack());
	}

	{
		Actor* titleActor = Instantiate();
		titleActor->SetName("Game Clear Text");

		Transform* titleTransform = titleActor->GetTransform();
		titleTransform->SetLocalPosition({ 0.0f, -48.0f, 0.0f });
		titleTransform->SetLocalRotation(Quaternion<F32>{});
		titleTransform->SetLocalScale({ 400.0f, 72.0f, 1.0f });

		TextView* titleText = titleActor->AddComponent<TextView>();
		titleText->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);
		titleText->SetTexture(assets->LoadAsset<TextureAsset>("Content/Fonts/BMDOHYEON_ttf_0.dds"));
		titleText->SetFont(assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMDOHYEON_ttf.tukfont"));
		titleText->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat"));
		titleText->SetText("GAME CLEAR");
		titleText->SetFontSize(60.0f);
		titleText->SetColor(ColorRGBA<F32>::GetWhite());
	}

	{
		Actor* returnActor = Instantiate();
		returnActor->SetName("Return To Title Button");

		Transform* returnTransform = returnActor->GetTransform();
		returnTransform->SetLocalPosition({ 0.0f, 56.0f, 0.0f });
		returnTransform->SetLocalRotation(Quaternion<F32>{});
		returnTransform->SetLocalScale({ 400.0f, 56.0f, 1.0f });

		TextView* returnText = returnActor->AddComponent<TextView>();
		returnText->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);
		returnText->SetTexture(assets->LoadAsset<TextureAsset>("Content/Fonts/BMDOHYEON_ttf_0.dds"));
		returnText->SetFont(assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMDOHYEON_ttf.tukfont"));
		returnText->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat"));
		returnText->SetText("RETURN TO TITLE");
		returnText->SetFontSize(36.0f);
		returnText->SetColor(ColorRGBA<F32>::GetWhite());

		ButtonUI* returnButton = returnActor->AddComponent<ButtonUI>();
		returnButton->OnEnter() += [returnText]()
		{
			returnText->SetColor(ColorRGBA<F32>::GetYellow());
		};
		returnButton->OnExit() += [returnText]()
		{
			returnText->SetColor(ColorRGBA<F32>::GetWhite());
		};
		returnButton->OnClick() += [this, &game]()
		{
			WorldSubsystem* worlds = GetWorldSubsystem();
			static_cast<void>(game.RequestWorldChange(worlds->FindWorldByType<World_Title>()));
		};
	}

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

void World_LevelClear::OnExit(SystemContext& context)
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
