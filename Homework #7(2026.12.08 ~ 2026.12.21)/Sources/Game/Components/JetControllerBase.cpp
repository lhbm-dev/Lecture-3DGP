/**
 * @file
 * @brief 플레이어와 적 제트기가 공유하는 이동 설정과 발사체 생성을 정의합니다.
 */

#include "Precompiled.hpp"
#include "JetControllerBase.hpp"

#include <algorithm>
#include <array>
#include <cmath>

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

#include "ProjectileController.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 변환 계층에서 지정한 이름과 일치하는 하위 노드를 재귀적으로 찾습니다.
	 * @param[in] parent 탐색을 시작할 부모 변환
	 * @param[in] nodeName 찾을 액터 이름
	 * @return 일치하는 하위 노드의 변환 포인터
	 * @retval nullptr 일치하는 노드가 없는 경우
	 */
	[[nodiscard]] const Transform* FindDescendantByName(const Transform* parent, std::string_view nodeName) noexcept
	{
		if (!parent)
		{
			return nullptr;
		}

		for (const Transform* child : parent->GetChildren())
		{
			if (const Actor* owner = child->GetOwner(); owner && owner->GetName() == nodeName)
			{
				return child;
			}

			if (const Transform* found = FindDescendantByName(child, nodeName))
			{
				return found;
			}
		}

		return nullptr;
	}

	/**
	 * @brief 정규화된 포구 섬광 진행률 커브와 종료 이벤트를 담은 클립을 반환합니다.
	 * @return 포구 섬광 재생 클립 참조
	 */
	[[nodiscard]] const AnimationClip& GetMuzzleFlashClip()
	{
		static const auto CLIP = []()
		{
			auto clip = std::make_unique<AnimationClip>("HelicopterMuzzleFlash", 1.0f);
			clip->AddCurveTrack("FlashProgress", AnimationCurve::Linear(0.0f, 0.0f, 1.0f, 1.0f));
			clip->AddEventAtTime(1.0f, "Destroy");
			return clip;
		}();
		return *CLIP;
	}
}

JetControllerBase::JetControllerBase(
	Actor*               owner,
	F32                  initialMoveSpeed,
	F32                  initialRotationSpeed,
	const Vector3D<F32>& initialMuzzleOffset) noexcept
	: ComponentBase(owner)
	, moveSpeed(initialMoveSpeed)
	, rotationSpeed(initialRotationSpeed)
	, muzzleOffset(initialMuzzleOffset)
{
}

Vector3D<F32> JetControllerBase::GetMuzzleWorldPosition(const Transform* transform) const noexcept
{
	if (const Transform* muzzle = FindDescendantByName(transform, "Muzzle"))
	{
		return muzzle->GetWorldPosition();
	}

	return transform->GetWorldPosition() + transform->TransformDirection(muzzleOffset);
}

void JetControllerBase::SpawnProjectile(
	const Vector3D<F32>&   position,
	const Quaternion<F32>& aimRotation,
	EProjectileSide        side,
	bool                   emitFlash)
{
	ProjectileController* controller = CreateProjectile(position, aimRotation, side);
	if (!controller)
	{
		return;
	}

	const bool IS_PLAYER_PROJECTILE = side == EProjectileSide::PLAYER;

	++firedShotCount;
	if (firedShotCount % TRACER_SHOT_INTERVAL == 0)
	{
		constexpr F32 TRACER_LIGHT_RANGE = 22.0f;
		constexpr F32 TRACER_LIGHT_INTENSITY = 18.0f;

		PointLight* tracerLight = controller->GetOwner()->AddComponent<PointLight>();
		tracerLight->SetColor(
			IS_PLAYER_PROJECTILE ? ColorRGBA<F32>(0.35f, 0.88f, 1.0f, 1.0f) : ColorRGBA<F32>(1.0f, 0.36f, 0.18f, 1.0f));
		tracerLight->SetRange(TRACER_LIGHT_RANGE);
		tracerLight->SetIntensity(TRACER_LIGHT_INTENSITY);
	}

	if (emitFlash)
	{
		SpawnMuzzleFlash(position);
	}
}

ProjectileController* JetControllerBase::CreateProjectile(
	const Vector3D<F32>&   position,
	const Quaternion<F32>& aimRotation,
	EProjectileSide        side)
{
	if (!projectileMesh || !projectileMaterial)
	{
		return nullptr;
	}

	WorldBase* world = GetWorld();

	const bool            isPlayerProjectile = side == EProjectileSide::PLAYER;
	const Vector3D<F32>   direction = aimRotation * Vector3D<F32>::GetForward();
	const Quaternion<F32> rotation = Quaternion<F32>::Euler(90.0f, 0.0f, 0.0f) * aimRotation;

	Actor* projectile = world->Instantiate(position, rotation);
	projectile->SetName(isPlayerProjectile ? "Player Projectile" : "Enemy Projectile");
	projectile->SetTag(isPlayerProjectile ? "PlayerProjectile" : "EnemyProjectile");
	projectile->GetTransform()->SetLocalScale(ProjectileController::SampleVisualScale());

	MeshRenderer* renderer = projectile->AddComponent<MeshRenderer>();
	renderer->SetMesh(projectileMesh);
	renderer->SetMaterial(projectileMaterial);
	renderer->SetColor(
		isPlayerProjectile ? ColorRGBA<F32>(0.2f, 0.8f, 1.0f, 1.0f) : ColorRGBA<F32>(1.0f, 0.3f, 0.2f, 1.0f));

	ProjectileController* controller = projectile->AddComponent<ProjectileController>();
	controller->SetLaunchPosition(position);
	controller->SetLaunchDirection(direction);
	controller->SetMoveSpeed(projectileSpeed);
	controller->SetGravity(projectileGravity);
	controller->SetLifetime(projectileLifetime);
	controller->SetTargetTag(isPlayerProjectile ? "Enemy" : "Player");

	return controller;
}

F32 JetControllerBase::GetMoveSpeed() const noexcept
{
	return moveSpeed;
}

void JetControllerBase::SetMoveSpeed(F32 value) noexcept
{
	moveSpeed = value;
}

F32 JetControllerBase::GetRotationSpeed() const noexcept
{
	return rotationSpeed;
}

void JetControllerBase::SetRotationSpeed(F32 value) noexcept
{
	rotationSpeed = value;
}

F32 JetControllerBase::GetMaxAltitude() const noexcept
{
	return maxAltitude;
}

void JetControllerBase::SetMaxAltitude(F32 value) noexcept
{
	maxAltitude = value;
}

F32 JetControllerBase::GetProjectileSpeed() const noexcept
{
	return projectileSpeed;
}

void JetControllerBase::SetProjectileSpeed(F32 value) noexcept
{
	projectileSpeed = value;
}

F32 JetControllerBase::GetProjectileLifetime() const noexcept
{
	return projectileLifetime;
}

void JetControllerBase::SetProjectileLifetime(F32 value) noexcept
{
	projectileLifetime = value;
}

F32 JetControllerBase::GetProjectileGravity() const noexcept
{
	return projectileGravity;
}

void JetControllerBase::SetProjectileGravity(F32 value) noexcept
{
	projectileGravity = value;
}

void JetControllerBase::SetProjectileAssets(const MeshAsset* mesh, const MaterialAsset* material) noexcept
{
	projectileMesh = mesh;
	projectileMaterial = material;
}

const Vector3D<F32>& JetControllerBase::GetMuzzleOffset() const noexcept
{
	return muzzleOffset;
}

void JetControllerBase::SetMuzzleOffset(const Vector3D<F32>& value) noexcept
{
	muzzleOffset = value;
}

F32 JetControllerBase::GetMuzzleFlashSize() const noexcept
{
	return muzzleFlashSize;
}

void JetControllerBase::SetMuzzleFlashSize(F32 value) noexcept
{
	muzzleFlashSize = value;
}

F32 JetControllerBase::GetMuzzleFlashDuration() const noexcept
{
	return muzzleFlashDuration;
}

void JetControllerBase::SetMuzzleFlashDuration(F32 value) noexcept
{
	muzzleFlashDuration = value;
}

F32 JetControllerBase::GetMuzzleFlashLightIntensity() const noexcept
{
	return muzzleFlashLightIntensity;
}

void JetControllerBase::SetMuzzleFlashLightIntensity(F32 value) noexcept
{
	muzzleFlashLightIntensity = value;
}

F32 JetControllerBase::GetMuzzleFlashLightRangeScale() const noexcept
{
	return muzzleFlashLightRangeScale;
}

void JetControllerBase::SetMuzzleFlashLightRangeScale(F32 value) noexcept
{
	muzzleFlashLightRangeScale = value;
}

const ColorRGBA<F32>& JetControllerBase::GetMuzzleFlashLightColor() const noexcept
{
	return muzzleFlashLightColor;
}

void JetControllerBase::SetMuzzleFlashLightColor(const ColorRGBA<F32>& value) noexcept
{
	muzzleFlashLightColor = value;
}

F32 JetControllerBase::GetMuzzleFlashLightFadeExponent() const noexcept
{
	return muzzleFlashLightFadeExponent;
}

void JetControllerBase::SetMuzzleFlashLightFadeExponent(F32 value) noexcept
{
	if (std::isfinite(value) && value > 0.0f)
	{
		muzzleFlashLightFadeExponent = value;
	}
}

void JetControllerBase::SpawnMuzzleFlash(const Vector3D<F32>& position)
{
	if (!std::isfinite(muzzleFlashDuration) || muzzleFlashDuration <= 0.0f)
	{
		return;
	}

	constexpr U32 ATLAS_COLUMNS = 4;
	constexpr U32 ATLAS_ROWS = 2;
	constexpr U32 FRAME_COUNT = ATLAS_COLUMNS * ATLAS_ROWS;

	Transform*          parent = GetTransform();
	const Vector3D<F32> localPosition = parent->InverseTransformPoint(position);
	Actor*              flash = GetWorld()->Instantiate(localPosition, Quaternion<F32>{}, parent);
	flash->SetName("Helicopter Muzzle Flash");

	PointLight* light = flash->AddComponent<PointLight>();
	light->SetColor(muzzleFlashLightColor);
	light->SetRange(muzzleFlashSize * muzzleFlashLightRangeScale);

	BillboardRenderer* billboard = nullptr;
	if (AssetSubsystem* assets = GetSystemContext().GetAppSubsystem<AssetSubsystem>())
	{
		const MaterialAsset* material = assets->LoadAsset<MaterialAsset>("Content/Materials/Billboard.tukmat");
		const TextureAsset*  texture = assets->LoadAsset<TextureAsset>("Content/Textures/HelicopterMuzzleFlash.dds");
		if (material && texture)
		{
			billboard = flash->AddComponent<BillboardRenderer>();
			billboard->SetMaterial(material);
			billboard->SetTexture(texture);
			billboard->SetColumns(ATLAS_COLUMNS);
			billboard->SetRows(ATLAS_ROWS);
			billboard->SetSize(Vector2D<F32>{ muzzleFlashSize, muzzleFlashSize });
		}
	}

	Animator* animator = flash->AddComponent<Animator>();
	animator->SetSpeed(1.0f / muzzleFlashDuration);
	animator->BindProperty(
		"FlashProgress",
		[light, billboard, lightIntensity = muzzleFlashLightIntensity,
		 lightFadeExponent = muzzleFlashLightFadeExponent](Actor*, F32 progress)
		{
			const F32 REMAINING = 1.0f - progress;
			light->SetIntensity(lightIntensity * std::pow(REMAINING, lightFadeExponent));
			if (billboard)
			{
				const U32 FRAME = (std::min)(static_cast<U32>(progress * FRAME_COUNT), FRAME_COUNT - 1);
				billboard->SetFrameIndex(FRAME);
			}
		});
	animator->BindEvent(
		"Destroy",
		[flash](const AnimationEvent&)
		{
			flash->Destroy();
		});
	const bool PLAYING = animator->Play(&GetMuzzleFlashClip(), EAnimationLoopMode::ONCE);
	if (!PLAYING)
	{
		flash->Destroy();
	}
}
