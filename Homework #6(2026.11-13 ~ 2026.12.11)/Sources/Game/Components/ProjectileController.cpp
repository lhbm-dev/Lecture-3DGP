/**
 * @file
 * @brief 발사체 이동, 명중 판정과 피격 대상 처리 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "ProjectileController.hpp"

#include <algorithm>
#include <array>
#include <cmath>

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Physics.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Utilities.hpp"

#include "HealthComponent.hpp"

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

	/**
	 * @brief 지정한 위치에 폭발 그림을 생성하고 재생이 끝나면 제거하도록 설정합니다.
	 * @param[in,out] context 폭발 그림에 필요한 리소스를 조회할 시스템 컨텍스트
	 * @param[in,out] world 폭발 그림을 배치할 월드
	 * @param[in] position 폭발 그림의 월드 위치
	 * @param[in] size 폭발 그림의 표시 크기
	 */
	void SpawnExplosionBillboard(SystemContext& context, World* world, const Vector3D<F32>& position, F32 size)
	{
		ASSERT_FMT(world, "월드가 nullptr입니다.");

		AssetSubsystem* assets = context.GetAppSubsystem<AssetSubsystem>();
		ASSERT_FMT(assets, "AssetSubsystem을 찾을 수 없습니다.");

		Entity* explosion = world->Instantiate(position);
		explosion->SetName("ExplosionBillboard");

		BillboardRenderer* billboard = explosion->AddComponent<BillboardRenderer>();
		billboard->SetMaterial(assets->LoadAsset<MaterialAsset>("Content/Materials/Billboard.tukmat"));
		billboard->SetTexture(assets->LoadAsset<TextureAsset>("Content/Textures/Fire_Explosion.dds"));
		billboard->SetSize(Vector2D<F32>(size, size));
		billboard->SetColumns(EXPLOSION_COLUMNS);
		billboard->SetRows(EXPLOSION_ROWS);

		Animator* animator = explosion->AddComponent<Animator>();
		animator->Play(
			EXPLOSION_FRAME_TRACK,
			EXPLOSION_DURATION,
			[](Entity* target, F32 frame)
			{
				if (BillboardRenderer* targetBillboard = target->GetComponent<BillboardRenderer>())
				{
					const U32 frameIndex = std::min(static_cast<U32>(std::max(0.0f, frame)), EXPLOSION_FRAME_COUNT - 1);
					targetBillboard->SetFrameIndex(frameIndex);
				}
			},
			[](Entity* target)
			{
				target->Destroy();
			});
	}
}

Quaternion<F32> ProjectileController::ComputeAimRotation(const Vector3D<F32>& direction) noexcept
{
	const Vector3D<F32> up = Vector3D<F32>::GetUp();
	const Vector3D<F32> shotUp = std::abs(direction.Dot(up)) > 0.99f ? Vector3D<F32>::GetForward() : up;
	return Quaternion<F32>::LookRotation(direction, shotUp);
}

Vector3D<F32> ProjectileController::SampleVisualScale()
{
	constexpr F32 MIN_SCALE = 6.0f;
	constexpr F32 MAX_SCALE = 8.0f;
	const F32     scale = Random::RandFloat(MIN_SCALE, MAX_SCALE);
	return Vector3D<F32>(scale, scale, scale);
}

void ProjectileController::OnStart([[maybe_unused]] SystemContext& context)
{
	elapsedTime = 0.0f;
}

void ProjectileController::OnUpdate(SystemContext& context)
{
	Entity*              owner = GetOwner();
	const F32            previousTime = elapsedTime;
	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 deltaTime = timeSubsystem->GetDeltaTime();
	elapsedTime = std::min(lifetime, elapsedTime + deltaTime);

	const Vector3D<F32> previousPosition = launchPosition + launchDirection * (moveSpeed * previousTime);
	const Vector3D<F32> position = launchPosition + launchDirection * (moveSpeed * elapsedTime);
	const F32           stepDistance = moveSpeed * (elapsedTime - previousTime);

	const PhysicsSubsystem* physics = context.GetAppSubsystem<PhysicsSubsystem>();
	ASSERT_FMT(physics, "PhysicsSubsystem을 찾을 수 없습니다.");

	RaycastHit nearestHit{};
	if (!targetTag.empty() && stepDistance > 0.0f)
	{
		const auto isProjectileTarget = [this](const Collider* collider)
		{
			const Entity* hitEntity = collider->GetOwner();
			return hitEntity->CompareTag(targetTag) || hitEntity->CompareTag("Terrain");
		};

		static_cast<void>(physics->Raycast(
			Ray{ .origin = previousPosition, .direction = launchDirection },
			nearestHit,
			stepDistance,
			LayerMask(LayerMask::ALL),
			isProjectileTarget));
	}

	if (!nearestHit.entity)
	{
		GetTransform()->SetWorldPosition(position);

		if (elapsedTime >= lifetime)
		{
			owner->Destroy();
		}

		return;
	}

	const bool isTargetHit = nearestHit.entity->CompareTag(targetTag);
	SpawnExplosionBillboard(context, GetWorld(), nearestHit.point, isTargetHit ? 8.0f : 5.0f);

	if (!isTargetHit)
	{
		owner->Destroy();
		return;
	}

	if (HealthComponent* health = nearestHit.entity->GetComponent<HealthComponent>())
	{
		health->TakeDamage(1);
		LOG_INFO("대상 피격: 이름={}, 현재 체력={}", nearestHit.entity->GetName(), health->GetHealth());
	}
	else
	{
		nearestHit.entity->Destroy();
	}

	LOG_INFO(
		"발사체 명중: 발사체 이름={}, 태그={}; 대상 이름={}, 태그={}",
		owner->GetName(),
		owner->GetTag(),
		nearestHit.entity->GetName(),
		nearestHit.entity->GetTag());

	owner->Destroy();
}
