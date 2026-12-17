/**
 * @file
 * @brief 타이틀 메뉴와 레벨 시작·게임 종료 사용자 인터페이스 구성 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_Title.hpp"

#include "../Components/TitleAnimationSequence.hpp"
#include "../Core/MyGame.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/UI.hpp"

#include "World_LevelGrass.hpp"
#include "World_LevelRock.hpp"

using namespace TUK;

namespace
{
	constexpr F32 LOGO_FADE_END = 0.65f;
	constexpr F32 TITLE_FADE_END = 1.10f;
	constexpr F32 MAX_FADE_STEP = 1.0f / 30.0f;

	/**
	 * @brief 지정한 구간에서 투명도를 부드럽게 올리는 타이틀 페이드 클립을 생성합니다.
	 * @param[in] clipName 생성할 클립 이름
	 * @param[in] startTime 투명도가 올라가기 시작하는 시각(초)
	 * @param[in] endTime 투명도가 완료되는 시각(초)
	 * @return 투명도 커브와 완료 이벤트를 포함한 클립
	 */
	[[nodiscard]] std::unique_ptr<AnimationClip> CreateTitleFadeClip(std::string clipName, F32 startTime, F32 endTime)
	{
		auto clip = std::make_unique<AnimationClip>(std::move(clipName), TITLE_FADE_END);
		clip->AddCurveTrack("Alpha", AnimationCurve::SmoothStep(startTime, 0.0f, endTime, 1.0f));
		clip->AddEventAtTime(TITLE_FADE_END, "FadeComplete");
		return clip;
	}

	/**
	 * @brief 타이틀 로고와 부제목에 사용할 페이드 클립을 반환합니다.
	 * @return 로고 페이드 클립 참조
	 */
	[[nodiscard]] const AnimationClip& GetLogoFadeClip()
	{
		static const auto CLIP = CreateTitleFadeClip("TitleLogoFade", 0.0f, LOGO_FADE_END);
		return *CLIP;
	}

	/**
	 * @brief 타이틀 메뉴 버튼에 사용할 페이드 클립을 반환합니다.
	 * @return 버튼 페이드 클립 참조
	 */
	[[nodiscard]] const AnimationClip& GetButtonFadeClip()
	{
		static const auto CLIP = CreateTitleFadeClip("TitleButtonFade", LOGO_FADE_END, TITLE_FADE_END);
		return *CLIP;
	}

	/**
	 * @brief 지정한 타이틀 UI 요소에서 투명도 페이드 클립을 재생합니다.
	 * @param[in,out] text 페이드를 적용할 텍스트
	 * @param[in] clip 로고 또는 버튼의 투명도 페이드 클립
	 */
	void PlayTitleFade(TextView* text, const AnimationClip& clip)
	{
		Actor*    owner = text->GetOwner();
		Animator* animator = owner->AddComponent<Animator>();
		const F32 visibleAlpha = text->GetColor().GetA();

		animator->SetUpdateMode(EAnimatorUpdateMode::UNSCALED);
		animator->SetMaxDeltaTime(MAX_FADE_STEP);
		animator->BindProperty(
			"Alpha",
			[visibleAlpha](Actor* target, F32 alpha)
			{
				TextView* targetText = target->GetComponent<TextView>();
				if (!targetText)
				{
					return;
				}

				ColorRGBA<F32> color = targetText->GetColor();
				color.SetA(visibleAlpha * alpha);
				targetText->SetColor(color);
			});
		animator->BindEvent(
			"FadeComplete",
			[owner](const AnimationEvent&)
			{
				ButtonUI* targetButton = owner->GetComponent<ButtonUI>();
				if (!targetButton)
				{
					return;
				}

				targetButton->SetEnabled(true);
			});

		const bool started = animator->Play(&clip, EAnimationLoopMode::ONCE);
		ButtonUI*  button = owner->GetComponent<ButtonUI>();
		if (started && button)
		{
			button->SetEnabled(false);
		}
	}

	/**
	 * @brief 타이틀 화면용 메인 카메라와 궤도 연출 시퀀스를 생성합니다.
	 * @param[in,out] world 카메라를 배치할 월드
	 * @param[in] context 디스플레이 크기를 조회할 시스템 컨텍스트
	 * @return 생성된 타이틀 연출 시퀀스 컴포넌트
	 */
	[[nodiscard]] TitleAnimationSequence* CreateTitleCamera(WorldBase& world, const SystemContext& context)
	{
		const DisplaySubsystem* displays = context.GetEngineSubsystem<DisplaySubsystem>();
		ASSERT_FMT(displays, "디스플레이 서브시스템을 가져오지 못했습니다.");

		const Display* display = displays->GetDisplay(0);
		ASSERT_FMT(display, "타이틀 화면을 표시할 디스플레이가 없습니다.");

		const Vector2D<I32> clientSize = display->GetClientSize();

		Actor* cameraActor = world.Instantiate(Vector3D<F32>(0.0f, 0.0f, -10.0f), Quaternion<F32>{});
		cameraActor->SetName("Camera");
		cameraActor->SetTag("Main Camera");

		Camera* camera = cameraActor->AddComponent<Camera>();
		camera->SetViewport(
			CD3DX12_VIEWPORT(0.0f, 0.0f, static_cast<F32>(clientSize.GetX()), static_cast<F32>(clientSize.GetY())));
		camera->SetScissorRect(CD3DX12_RECT(0, 0, clientSize.GetX(), clientSize.GetY()));
		camera->SetClearColor(ColorRGBA<F32>::GetBlue());

		Actor* cameraTarget = world.Instantiate(Vector3D<F32>::GetZero());
		cameraTarget->SetName("Title Camera Target");

		TitleAnimationSequence* sequence = cameraActor->AddComponent<TitleAnimationSequence>();
		sequence->SetTarget(cameraTarget);
		return sequence;
	}

	/**
	 * @brief 타이틀 화면의 낮·밤 스카이박스를 생성하고 밤하늘 렌더러를 연출 시퀀스에 연결합니다.
	 * @param[in,out] world 스카이박스를 배치할 월드
	 * @param[in,out] assets 큐브맵과 머티리얼을 불러올 에셋 서브시스템
	 * @param[in,out] sequence 밤하늘 전환을 제어할 타이틀 연출 시퀀스
	 */
	void CreateTitleSkyboxes(WorldBase& world, AssetSubsystem* assets, TitleAnimationSequence* sequence)
	{
		const MaterialAsset* skyboxMaterial = assets->LoadAsset<MaterialAsset>("Content/Materials/Skybox.tukmat");

		{
			Actor* daySkybox = world.Instantiate();
			daySkybox->SetName("Skybox Day");
			daySkybox->SetTag("Skybox");

			SkyboxRenderer* dayRenderer = daySkybox->AddComponent<SkyboxRenderer>();
			dayRenderer->SetCubemap(assets->LoadAsset<CubemapAsset>("Content/Cubemaps/RetroSky/RetroDaySky.dds"));
			dayRenderer->SetMaterial(skyboxMaterial);
		}

		{
			Actor* cloudSkybox = world.Instantiate();
			cloudSkybox->SetName("Skybox Cloud");
			cloudSkybox->SetTag("Skybox");

			SkyboxRenderer* cloudRenderer = cloudSkybox->AddComponent<SkyboxRenderer>();
			cloudRenderer->SetCubemap(assets->LoadAsset<CubemapAsset>("Content/Cubemaps/RetroSky/RetroCloudLayer.dds"));
			cloudRenderer->SetMaterial(skyboxMaterial);
		}

		{
			Actor* nightSkybox = world.Instantiate();
			nightSkybox->SetName("Skybox Night");
			nightSkybox->SetTag("Skybox");

			SkyboxRenderer* nightRenderer = nightSkybox->AddComponent<SkyboxRenderer>();
			nightRenderer->SetCubemap(assets->LoadAsset<CubemapAsset>("Content/Cubemaps/RetroSky/RetroNightSky.dds"));
			nightRenderer->SetMaterial(skyboxMaterial);
			sequence->SetNightSkybox(nightRenderer);
		}
	}

	/**
	 * @brief 타이틀 화면의 방향광을 생성합니다.
	 * @param[in,out] world 방향광을 배치할 월드
	 */
	void CreateTitleLight(WorldBase& world)
	{
		Actor* lightActor =
			world.Instantiate(Vector3D<F32>(0.0f, 50.0f, 0.0f), Quaternion<F32>::Euler(50.0f, -30.0f, 0.0f));
		lightActor->SetName("Directional Light");
		lightActor->SetTag("Light");

		DirectionalLight* light = lightActor->AddComponent<DirectionalLight>();
		light->SetColor(ColorRGBA<F32>::GetWhite());
		light->SetIntensity(1.0f);
		light->SetAmbientColor(ColorRGBA<F32>(0.20f, 0.20f, 0.25f, 1.0f));
	}

	/**
	 * @brief 타이틀 로고와 부제목 텍스트를 생성하고 페이드 애니메이션을 연결합니다.
	 * @param[in,out] world UI를 배치할 월드
	 * @param[in,out] assets 폰트와 머티리얼을 불러올 에셋 서브시스템
	 */
	void CreateTitleLogo(WorldBase& world, AssetSubsystem* assets)
	{
		{
			Actor* logoActor = world.Instantiate();
			logoActor->SetName("Title Logo");

			Transform* logoTransform = logoActor->GetTransform();
			logoTransform->SetLocalPosition({ 0.0f, -145.0f, 0.0f });
			logoTransform->SetLocalRotation({ 0.0f, 0.0f, 0.0f, 1.0f });
			logoTransform->SetLocalScale({ 588.0f, 60.0f, 1.0f });

			TextView* titleText = logoActor->AddComponent<TextView>();
			titleText->SetTexture(assets->LoadAsset<TextureAsset>("Content/Fonts/BMDOHYEON_ttf_0.dds"));
			titleText->SetFont(assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMDOHYEON_ttf.tukfont"));
			titleText->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat"));
			titleText->SetText("3D GAME PROGRAMMING");
			titleText->SetFontSize(48.0f);
			PlayTitleFade(titleText, GetLogoFadeClip());
		}

		{
			Actor* subtitleActor = world.Instantiate();
			subtitleActor->SetName("Title Subtitle");

			Transform* subtitleTransform = subtitleActor->GetTransform();
			subtitleTransform->SetLocalPosition({ 219.0f, -90.0f, 0.0f });
			subtitleTransform->SetLocalRotation({ 0.0f, 0.0f, 0.0f, 1.0f });
			subtitleTransform->SetLocalScale({ 150.0f, 25.0f, 1.0f });

			TextView* subtitleText = subtitleActor->AddComponent<TextView>();
			subtitleText->SetTexture(assets->LoadAsset<TextureAsset>("Content/Fonts/BMDOHYEON_ttf_0.dds"));
			subtitleText->SetFont(assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMDOHYEON_ttf.tukfont"));
			subtitleText->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat"));
			subtitleText->SetText("2nd Homework");
			subtitleText->SetFontSize(20.0f);
			PlayTitleFade(subtitleText, GetLogoFadeClip());
		}
	}

	/**
	 * @brief 타이틀 화면의 메뉴 버튼 3종을 생성하고 페이드 및 클릭 동작을 연결합니다.
	 * @param[in,out] world UI를 배치할 월드
	 * @param[in,out] assets 폰트와 머티리얼을 불러올 에셋 서브시스템
	 * @param[in,out] worlds 스테이지 조회와 종료를 처리할 월드 서브시스템
	 * @param[in,out] game 암전과 월드 교체를 조율할 게임
	 */
	void CreateTitleButtons(WorldBase& world, AssetSubsystem* assets, WorldSubsystem* worlds, MyGame& game)
	{
		{
			Actor* tankActor = world.Instantiate();
			tankActor->SetName("Play Tank Button");

			Transform* tankTransform = tankActor->GetTransform();
			tankTransform->SetLocalPosition({ 0.0f, 40.0f, 0.0f });
			tankTransform->SetLocalRotation({ 0.0f, 0.0f, 0.0f, 1.0f });
			tankTransform->SetLocalScale({ 304.0f, 44.8f, 1.0f });

			TextView* tankText = tankActor->AddComponent<TextView>();
			tankText->SetTexture(assets->LoadAsset<TextureAsset>("Content/Fonts/BMDOHYEON_ttf_0.dds"));
			tankText->SetFont(assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMDOHYEON_ttf.tukfont"));
			tankText->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat"));
			tankText->SetText("PLAY WITH TANK");
			tankText->SetFontSize(32.0f);
			tankText->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);

			ButtonUI* tankButton = tankActor->AddComponent<ButtonUI>();
			PlayTitleFade(tankText, GetButtonFadeClip());
#ifdef _DEBUG
			tankButton->SetDebugMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/DebugUI.tukmat"));
#endif
			tankButton->OnEnter() += [tankText]()
			{
				tankText->SetColor(ColorRGBA<F32>::GetYellow());
			};
			tankButton->OnExit() += [tankText]()
			{
				tankText->SetColor(ColorRGBA<F32>::GetWhite());
			};
			tankButton->OnClick() += [worlds, &game]()
			{
				static_cast<void>(game.RequestWorldChange(worlds->FindWorldByType<World_LevelRock>()));
			};
		}

		{
			Actor* jetActor = world.Instantiate();
			jetActor->SetName("Play Jet Button");

			Transform* jetTransform = jetActor->GetTransform();
			jetTransform->SetLocalPosition({ 0.0f, 120.0f, 0.0f });
			jetTransform->SetLocalRotation({ 0.0f, 0.0f, 0.0f, 1.0f });
			jetTransform->SetLocalScale({ 304.0f, 44.8f, 1.0f });

			TextView* jetText = jetActor->AddComponent<TextView>();
			jetText->SetTexture(assets->LoadAsset<TextureAsset>("Content/Fonts/BMDOHYEON_ttf_0.dds"));
			jetText->SetFont(assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMDOHYEON_ttf.tukfont"));
			jetText->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat"));
			jetText->SetText("PLAY WITH JET");
			jetText->SetFontSize(32.0f);
			jetText->SetHorizontalAlignment(TextHorizontalAlignment::CENTER);

			ButtonUI* jetButton = jetActor->AddComponent<ButtonUI>();
			PlayTitleFade(jetText, GetButtonFadeClip());
#ifdef _DEBUG
			jetButton->SetDebugMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/DebugUI.tukmat"));
#endif
			jetButton->OnEnter() += [jetText]()
			{
				jetText->SetColor(ColorRGBA<F32>::GetYellow());
			};
			jetButton->OnExit() += [jetText]()
			{
				jetText->SetColor(ColorRGBA<F32>::GetWhite());
			};
			jetButton->OnClick() += [worlds, &game]()
			{
				static_cast<void>(game.RequestWorldChange(worlds->FindWorldByType<World_LevelGrass>()));
			};
		}

		{
			Actor* exitActor = world.Instantiate();
			exitActor->SetName("Exit Button");

			Transform* exitTransform = exitActor->GetTransform();
			exitTransform->SetLocalPosition({ 0.0f, 200.0f, 0.0f });
			exitTransform->SetLocalRotation({ 0.0f, 0.0f, 0.0f, 1.0f });
			exitTransform->SetLocalScale({ 73.6f, 44.8f, 1.0f });

			TextView* exitText = exitActor->AddComponent<TextView>();
			exitText->SetTexture(assets->LoadAsset<TextureAsset>("Content/Fonts/BMDOHYEON_ttf_0.dds"));
			exitText->SetFont(assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMDOHYEON_ttf.tukfont"));
			exitText->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat"));
			exitText->SetText("EXIT");
			exitText->SetFontSize(32.0f);

			ButtonUI* exitButton = exitActor->AddComponent<ButtonUI>();
			PlayTitleFade(exitText, GetButtonFadeClip());
#ifdef _DEBUG
			exitButton->SetDebugMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/DebugUI.tukmat"));
#endif
			exitButton->OnEnter() += [exitText]()
			{
				exitText->SetColor(ColorRGBA<F32>::GetYellow());
			};
			exitButton->OnExit() += [exitText]()
			{
				exitText->SetColor(ColorRGBA<F32>::GetWhite());
			};
			exitButton->OnClick() += [worlds]()
			{
				worlds->ExitWorld();
			};
		}
	}

	/**
	 * @brief 타이틀 화면 하단의 학번과 이름 안내 텍스트를 생성합니다.
	 * @param[in,out] world UI를 배치할 월드
	 * @param[in,out] assets 폰트와 머티리얼을 불러올 에셋 서브시스템
	 */
	void CreateStudentInfo(WorldBase& world, AssetSubsystem* assets)
	{
		Actor* studentInfoActor = world.Instantiate();
		studentInfoActor->SetName("Student Info");

		Transform* studentInfoTransform = studentInfoActor->GetTransform();
		studentInfoTransform->SetLocalPosition({ -190.0f, 275.0f, 0.0f });
		studentInfoTransform->SetLocalRotation({ 0.0f, 0.0f, 0.0f, 1.0f });
		studentInfoTransform->SetLocalScale({ 400.0f, 30.0f, 1.0f });

		TextView* studentInfoText = studentInfoActor->AddComponent<TextView>();
		studentInfoText->SetTexture(assets->LoadAsset<TextureAsset>("Content/Fonts/BMDOHYEON_ttf_0.dds"));
		studentInfoText->SetFont(assets->LoadAsset<BitmapFontAsset>("Content/Fonts/BMDOHYEON_ttf.tukfont"));
		studentInfoText->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/TextUI.tukmat"));
		studentInfoText->SetText("2023180030 LEE HYEOUN BEOM");
		studentInfoText->SetFontSize(20.0f);
	}
}

void World_Title::OnEnter(SystemContext& context)
{
	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	TitleAnimationSequence* sequence = CreateTitleCamera(*this, context);
	CreateTitleSkyboxes(*this, assets, sequence);
	CreateTitleLight(*this);
	CreateTitleLogo(*this, assets);
	CreateTitleButtons(*this, assets, GetWorldSubsystem(), static_cast<MyGame&>(context.GetApp()));
	CreateStudentInfo(*this, assets);
}
