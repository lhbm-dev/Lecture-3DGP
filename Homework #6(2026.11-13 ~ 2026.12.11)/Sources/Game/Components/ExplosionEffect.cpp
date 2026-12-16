/**
 * @file
 * @brief 폭발 스프라이트를 재생하고 종료 후 효과 액터를 제거하는 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ExplosionEffect.hpp"

#include <algorithm>
#include <array>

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
	 * @brief 폭발 스프라이트 프레임 진행 키 목록.
	 */
	constexpr std::array EXPLOSION_FRAME_KEYS{ FloatKey{ 0.0f, 0.0f },
											   FloatKey{ EXPLOSION_DURATION,
														 static_cast<F32>(EXPLOSION_FRAME_COUNT) } };

	/**
	 * @brief 폭발 스프라이트 프레임 인덱스를 선형 보간하는 트랙.
	 */
	constexpr FloatTrack EXPLOSION_FRAME_TRACK{ EXPLOSION_FRAME_KEYS, EFloatInterpolation::LINEAR };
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
	const TextureAsset*  texture = assets->LoadAsset<TextureAsset>("Content/Textures/Fire_Explosion.dds");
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

	Animator*  animator = explosion->AddComponent<Animator>();
	const bool started = animator->Play(
		EXPLOSION_FRAME_TRACK,
		EXPLOSION_DURATION,
		[billboard](Actor*, F32 frame)
		{
			const U32 FRAME_INDEX = std::min(static_cast<U32>(std::max(0.0f, frame)), EXPLOSION_FRAME_COUNT - 1);
			billboard->SetFrameIndex(FRAME_INDEX);
		},
		[](Actor* target)
		{
			target->Destroy();
		});
	if (!started)
	{
		explosion->Destroy();
	}

	return started;
}
