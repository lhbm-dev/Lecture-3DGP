/**
 * @file
 * @brief 폭발 스프라이트와 점광원을 재생하고 종료 후 제거하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ExplosionEffect.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 폭발 그림의 가로 프레임 수.
	 */
	constexpr U32 EXPLOSION_COLUMNS = 8;

	/**
	 * @brief 폭발 그림의 세로 프레임 수.
	 */
	constexpr U32 EXPLOSION_ROWS = 8;

	/**
	 * @brief 폭발 그림의 전체 프레임 수.
	 */
	constexpr U32 EXPLOSION_FRAME_COUNT = EXPLOSION_COLUMNS * EXPLOSION_ROWS;

	/**
	 * @brief 폭발 그림의 재생 시간(초).
	 */
	constexpr F32 EXPLOSION_DURATION = 0.8f;

	/**
	 * @brief 폭발 스프라이트 프레임 진행 커브와 종료 이벤트를 담은 클립을 반환합니다.
	 * @return 폭발 빌보드 재생 클립 참조
	 */
	[[nodiscard]] const AnimationClip& GetExplosionFrameClip()
	{
		static const auto CLIP = []()
		{
			auto clip = std::make_unique<AnimationClip>("ExplosionBillboard", EXPLOSION_DURATION);
			clip->AddCurveTrack(
				"BillboardFrame",
				AnimationCurve::Linear(0.0f, 0.0f, EXPLOSION_DURATION, static_cast<F32>(EXPLOSION_FRAME_COUNT)));
			clip->AddEventAtTime(EXPLOSION_DURATION, "Destroy");
			return clip;
		}();
		return *CLIP;
	}

	/**
	 * @brief 폭발 점광원의 지속 시간(초).
	 */
	constexpr F32 EXPLOSION_LIGHT_DURATION = 0.35f;

	/**
	 * @brief 폭발 점광원 밝기 감쇠 커브와 종료 이벤트를 담은 클립을 반환합니다.
	 * @return 폭발 점광원 재생 클립 참조
	 */
	[[nodiscard]] const AnimationClip& GetExplosionLightClip()
	{
		static const auto CLIP = []()
		{
			auto clip = std::make_unique<AnimationClip>("ExplosionLight", EXPLOSION_LIGHT_DURATION);
			clip->AddCurveTrack(
				"LightIntensity",
				AnimationCurve(
					{ CurveKey{ 0.0f, 7.0f },
					  CurveKey{ 0.10f, 2.5f },
					  CurveKey{ EXPLOSION_LIGHT_DURATION, 0.0f } },
					ECurveInterpolation::LINEAR));
			clip->AddEventAtTime(EXPLOSION_LIGHT_DURATION, "Destroy");
			return clip;
		}();
		return *CLIP;
	}
}

void AttachExplosionLight(Actor* explosion, F32 range)
{
	constexpr F32 EXPLOSION_LIGHT_HEIGHT = 0.8f;

	Actor* lightActor = explosion->GetWorld()->Instantiate(
		{ 0.0f, EXPLOSION_LIGHT_HEIGHT, 0.0f },
		Quaternion<F32>{},
		explosion->GetTransform());
	lightActor->SetName("Explosion Light");

	PointLight* light = lightActor->AddComponent<PointLight>();
	light->SetColor(ColorRGBA<F32>{ 1.0f, 0.55f, 0.20f, 1.0f });
	light->SetRange(range);

	Animator* animator = lightActor->AddComponent<Animator>();
	animator->BindProperty(
		"LightIntensity",
		[light](Actor*, F32 intensity)
		{
			light->SetIntensity(intensity);
		});
	animator->BindEvent(
		"Destroy",
		[lightActor](const AnimationEvent&)
		{
			lightActor->Destroy();
		});
	const bool started = animator->Play(&GetExplosionLightClip(), EAnimationLoopMode::ONCE);
	if (!started)
	{
		lightActor->Destroy();
	}
}

bool SpawnExplosionBillboard(
	SystemContext& context,
	WorldBase* world,
	const Vector3D<F32>& position,
	F32 size)
{
	ASSERT_FMT(world, "월드를 찾을 수 없습니다.");

	AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
	ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

	const MaterialAsset* material = assets->LoadAsset<MaterialAsset>("Content/Materials/Billboard.tukmat");
	const TextureAsset*  texture = assets->LoadAsset<TextureAsset>("Content/Textures/Explosion Fire and Smoke.dds");
	if (!material || !texture)
	{
		return false;
	}

	Actor* explosion = world->Instantiate(position);
	explosion->SetName("ExplosionBillboard");

	BillboardRenderer* billboard = explosion->AddComponent<BillboardRenderer>();
	billboard->SetMaterial(material);
	billboard->SetTexture(texture);
	billboard->SetSize(Vector2D<F32>(size, size));
	billboard->SetColumns(EXPLOSION_COLUMNS);
	billboard->SetRows(EXPLOSION_ROWS);

	Animator* animator = explosion->AddComponent<Animator>();
	animator->BindProperty(
		"BillboardFrame",
		[billboard](Actor*, F32 frame)
		{
			const U32 FRAME_INDEX = std::min(static_cast<U32>(std::max(0.0f, frame)), EXPLOSION_FRAME_COUNT - 1);
			billboard->SetFrameIndex(FRAME_INDEX);
		});
	animator->BindEvent(
		"Destroy",
		[explosion](const AnimationEvent&)
		{
			explosion->Destroy();
		});
	const bool started = animator->Play(&GetExplosionFrameClip(), EAnimationLoopMode::ONCE);
	if (!started)
	{
		explosion->Destroy();
		return false;
	}

	constexpr F32 EXPLOSION_LIGHT_RANGE_SCALE = 1.5f;
	AttachExplosionLight(explosion, size * EXPLOSION_LIGHT_RANGE_SCALE);
	return true;
}
