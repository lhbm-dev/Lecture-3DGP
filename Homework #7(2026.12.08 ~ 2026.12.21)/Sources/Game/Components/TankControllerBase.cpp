/**
 * @file
 * @brief 플레이어와 적 전차가 공유하는 모델 연결, 조준 및 궤도 애니메이션을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TankControllerBase.hpp"

#include <algorithm>
#include <cmath>
#include <format>

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 전차 궤도의 UV 스크롤 커브를 담은 정규화 클립을 반환합니다.
	 * @return 궤도 스크롤 클립 참조
	 */
	[[nodiscard]] const AnimationClip& GetTreadScrollClip()
	{
		static const auto CLIP = []()
		{
			auto clip = std::make_unique<AnimationClip>("TankTreadScroll", 1.0f);
			clip->AddCurveTrack("TreadScroll", AnimationCurve::Linear(0.0f, 0.0f, 1.0f, 1.0f));
			return clip;
		}();
		return *CLIP;
	}

	/**
	 * @struct TrackLayout
	 * @brief 궤도 메시의 원본 UV 띠와 한 바퀴의 경로 길이를 정의합니다.
	 */
	struct TrackLayout
	{
		/**
		 * @brief 확장자를 제외한 메시 파일 이름.
		 */
		std::string_view meshName;

		/**
		 * @brief 원본 UV에서 바깥쪽과 안쪽 띠의 최소 및 최대 V 좌표.
		 */
		Vector4D<F32> scrollBands;

		/**
		 * @brief U 좌표가 한 바퀴 움직이는 데 필요한 경로 길이와 방향.
		 */
		F32 signedLoopLength;
	};

	/**
	 * @brief 현재 전차 에셋의 UV 띠와 정점 간 길이로부터 구한 궤도 설정.
	 */
	const std::array TRACK_LAYOUTS{
		TrackLayout{ "E_50_Track_L", { 0.1066f, 0.1595f, 0.0533f, 0.1062f }, -14.894f },
		TrackLayout{ "E_50_Track_R", { 0.1599f, 0.2128f, 0.0000f, 0.0529f }, -14.894f },
		TrackLayout{ "Panzer_VI_E_Track_L", { 0.0001f, 0.0566f, 0.1701f, 0.2266f }, 12.694f },
		TrackLayout{ "Panzer_VI_E_Track_R", { 0.0568f, 0.1133f, 0.1134f, 0.1699f }, 12.694f },
		TrackLayout{ "T_34_76(1942)_Track_L", { 0.0001f, 0.0380f, 0.1144f, 0.1523f }, 12.394f },
		TrackLayout{ "T_34_76(1942)_Track_R", { 0.0382f, 0.07615f, 0.07625f, 0.1142f }, 12.394f }
	};

	/**
	 * @brief 라디안을 도로 환산하는 배율.
	 */
	constexpr F32 RADIANS_TO_DEGREES = 180.0f / std::numbers::pi_v<F32>;

	/**
	 * @brief 부모 바로 아래에서 메시 이름의 접미사로 부품을 찾습니다.
	 * @param[in,out] parent 부품의 부모 변환
	 * @param[in] suffix 찾을 메시 이름의 접미사
	 * @return 일치하는 부품의 변환 포인터
	 * @retval nullptr 일치하는 부품이 없는 경우
	 */
	[[nodiscard]] Transform* FindChildByMeshSuffix(Transform& parent, std::string_view suffix) noexcept
	{
		for (Transform* child : parent.GetChildren())
		{
			const Actor*        childActor = child->GetOwner();
			const MeshRenderer* renderer = childActor->GetComponent<MeshRenderer>();
			const MeshAsset*    mesh = renderer ? renderer->GetMesh() : nullptr;
			if (mesh && mesh->GetName().ends_with(suffix))
			{
				return child;
			}
		}

		return nullptr;
	}

	/**
	 * @brief 진행 방향을 지형의 경사면에 투영해 차체 회전을 계산합니다.
	 * @param[in] forwardDirection 차체가 진행할 방향
	 * @param[in] surfaceNormal 차체에 적용할 위쪽 방향
	 * @return 지형에 맞춘 차체 회전
	 */
	Quaternion<F32> ComputeSlopeAlignedRotation(
		const Vector3D<F32>& forwardDirection,
		const Vector3D<F32>& surfaceNormal) noexcept
	{
		Vector3D<F32> up = surfaceNormal;
		if (up.GetSqrMagnitude() <= Mathf::EPSILON)
		{
			up = Vector3D<F32>::GetUp();
		}
		else
		{
			up.Normalize();
		}

		Vector3D<F32> alignedForward = Vector3D<F32>::ProjectOnPlane(forwardDirection, up);
		if (alignedForward.GetSqrMagnitude() <= Mathf::EPSILON)
		{
			alignedForward = forwardDirection;
		}

		if (alignedForward.GetSqrMagnitude() <= Mathf::EPSILON)
		{
			alignedForward = Vector3D<F32>::GetForward();
		}
		else
		{
			alignedForward.Normalize();
		}

		return Quaternion<F32>::LookRotation(alignedForward, up);
	}
}

void TankControllerBase::AttachPartLODs(AssetSubsystem* assets, std::string_view meshFolder)
{
	AttachPartLODsRecursive(assets, GetTransform(), meshFolder);
}

void TankControllerBase::AttachPartLODsRecursive(
	AssetSubsystem*  assets,
	Transform*       root,
	std::string_view meshFolder) const
{
	constexpr F32 TANK_PART_LOD1_MAX_SCREEN_HEIGHT = 0.085f;
	constexpr F32 MANTLET_CULL_SCREEN_HEIGHT = 0.030f;
	constexpr F32 BARREL_CULL_SCREEN_HEIGHT = 0.018f;

	if (!assets || !root)
	{
		return;
	}

	if (MeshRenderer* renderer = root->GetOwner()->GetComponent<MeshRenderer>())
	{
		if (const MeshAsset* mesh = renderer->GetMesh())
		{
			const std::string_view partName = mesh->GetName();
			if (partName == "GunMantlet")
			{
				renderer->SetCullScreenHeightRatio(MANTLET_CULL_SCREEN_HEIGHT);
			}
			else if (
				partName == "Hull" || partName == "Turret" || partName == "LeftTrack" || partName == "RightTrack" ||
				partName == "GunBarrel")
			{
				const MeshAsset* lod1Mesh =
					assets->LoadAsset<MeshAsset>(std::format("{}/{}_LOD1.tukmesh", meshFolder, partName));
				renderer->AddLODLevel(lod1Mesh, TANK_PART_LOD1_MAX_SCREEN_HEIGHT);
				if (partName == "GunBarrel")
				{
					renderer->SetCullScreenHeightRatio(BARREL_CULL_SCREEN_HEIGHT);
				}
			}
		}
	}

	for (Transform* child : root->GetChildren())
	{
		AttachPartLODsRecursive(assets, child, meshFolder);
	}
}

TankControllerBase::TreadFootprint TankControllerBase::GetTreadFootprint(USize side) const noexcept
{
	ASSERT_FMT(side < treadBindings.size(), "궤도 방향 번호가 범위를 벗어났습니다.");

	return treadBindings[side].footprint;
}

void TankControllerBase::BindTankModel(Transform& hull)
{
	BindTreads(hull);

	Transform* foundTurret = FindChildByMeshSuffix(hull, "Turret");
	Transform* foundMantlet = foundTurret ? FindChildByMeshSuffix(*foundTurret, "Mantlet") : nullptr;
	Transform* foundBarrel = nullptr;
	if (foundMantlet)
	{
		foundBarrel = FindChildByMeshSuffix(*foundMantlet, "GunBarrel");
		if (!foundBarrel)
		{
			foundBarrel = FindChildByMeshSuffix(*foundMantlet, "_Gun");
		}
	}
	if (!foundBarrel)
	{
		return;
	}

	const Matrix4x4<F32> barrelToHull =
		foundBarrel->GetLocalMatrix() * foundMantlet->GetLocalMatrix() * foundTurret->GetLocalMatrix();
	if (!barrelToHull.TryGetInverse(hullToBarrelAtRest))
	{
		return;
	}

	turret = foundTurret;
	mantlet = foundMantlet;
	barrel = foundBarrel;
	turretRest = turret->GetLocalRotation();
	mantletRest = mantlet->GetLocalRotation();
}

void TankControllerBase::AdvanceTreads(
	const Vector3D<F32>&   displacement,
	const Quaternion<F32>& previousRotation,
	const Quaternion<F32>& currentRotation,
	F32                    deltaTime)
{
	Vector3D<F32> previousForward = previousRotation * Vector3D<F32>::GetForward();
	Vector3D<F32> currentForward = currentRotation * Vector3D<F32>::GetForward();
	const F32     forwardDistance = displacement.Dot(previousForward);
	previousForward.SetY(0.0f);
	currentForward.SetY(0.0f);

	const F32 yawDelta =
		std::atan2(Vector3D<F32>::Cross(previousForward, currentForward).GetY(), previousForward.Dot(currentForward));

	F32 maxTreadDistance = std::abs(forwardDistance);
	for (const TankTreadBinding& binding : treadBindings)
	{
		const F32 distance = forwardDistance - yawDelta * binding.footprint.lateralOffset;
		maxTreadDistance = std::max(maxTreadDistance, std::abs(distance));
		if (!binding.animator || binding.animator->IsDestroyed())
		{
			continue;
		}

		binding.animator->Advance(static_cast<F64>(distance) / binding.signedLoopLength);
	}

	if (Animator* animator = GetOwner()->GetComponent<Animator>())
	{
		constexpr F32 MOVING_SPEED_THRESHOLD = 0.25f;
		constexpr F32 REFERENCE_DRIVE_SPEED = 12.0f;
		const F32     driveSpeed = deltaTime > 0.0f ? maxTreadDistance / deltaTime : 0.0f;
		const bool    isMoving = driveSpeed > MOVING_SPEED_THRESHOLD;
		const F32     directionSign = forwardDistance < -0.001f ? -1.0f : 1.0f;
		const F32     speedScale = std::clamp(driveSpeed / REFERENCE_DRIVE_SPEED, 0.5f, 2.2f);
		animator->SetBool("IsMoving", isMoving);
		animator->SetFloat("DriveSpeed", directionSign * speedScale);
	}
}

void TankControllerBase::TriggerFireAnimation() noexcept
{
	if (Animator* animator = GetOwner()->GetComponent<Animator>())
	{
		animator->SetTrigger("Fire");
	}
}

const Transform* TankControllerBase::GetBarrel() const noexcept
{
	return barrel;
}

Vector3D<F32> TankControllerBase::ToBarrelLocal(const Vector3D<F32>& hullOffset) const noexcept
{
	return hullToBarrelAtRest.MultiplyPoint(hullOffset);
}

void TankControllerBase::RotateAimBy(F32 yawDelta, F32 pitchDelta, F32 maxYawDegrees) noexcept
{
	if (!barrel)
	{
		return;
	}

	const F32 nextYaw = maxYawDegrees > 0.0f
		? std::clamp(std::remainder(yaw, 360.0f) + yawDelta, -maxYawDegrees, maxYawDegrees)
		: std::remainder(yaw + yawDelta, 360.0f);
	SetTurretYaw(nextYaw);
	SetGunPitch(std::clamp(pitch + pitchDelta, MIN_PITCH, MANUAL_MAX_PITCH));
}

void TankControllerBase::AimTowards(const Vector3D<F32>* point, F32 yawStep, F32 pitchStep, F32 maxDepression) noexcept
{
	if (!barrel)
	{
		return;
	}

	F32 desiredYaw = 0.0f;
	if (point)
	{
		const Quaternion<F32> neutralTurret = turretRest * turret->GetParent()->GetWorldRotation();
		const Vector3D<F32>   localTarget =
			Quaternion<F32>::Inverse(neutralTurret) * (*point - turret->GetWorldPosition());
		desiredYaw = localTarget.GetX() == 0.0f && localTarget.GetZ() == 0.0f
						 ? yaw
						 : std::atan2(localTarget.GetX(), localTarget.GetZ()) * RADIANS_TO_DEGREES;
	}

	const F32 yawError = std::remainder(desiredYaw - yaw, 360.0f);
	SetTurretYaw(std::remainder(yaw + std::clamp(yawError, -yawStep, yawStep), 360.0f));

	F32 desiredPitch = 0.0f;
	if (point)
	{
		const Quaternion<F32> neutralMantlet = mantletRest * turret->GetWorldRotation();
		const Vector3D<F32>   localTarget =
			Quaternion<F32>::Inverse(neutralMantlet) * (*point - mantlet->GetWorldPosition());
		desiredPitch =
			std::atan2(-localTarget.GetY(), std::hypot(localTarget.GetX(), localTarget.GetZ())) * RADIANS_TO_DEGREES;
		desiredPitch = std::clamp(desiredPitch, MIN_PITCH, maxDepression);
	}

	SetGunPitch(pitch + std::clamp(desiredPitch - pitch, -pitchStep, pitchStep));
}

void TankControllerBase::AimTowardsDirection(
	const Vector3D<F32>& direction,
	F32                  yawStep,
	F32                  pitchStep,
	F32                  maxDepression) noexcept
{
	if (!barrel || direction.GetSqrMagnitude() <= Mathf::EPSILON)
	{
		return;
	}

	const Quaternion<F32> neutralTurret = turretRest * turret->GetParent()->GetWorldRotation();
	const Vector3D<F32>   localTurretDirection = Quaternion<F32>::Inverse(neutralTurret) * direction;
	const F32             desiredYaw =
		localTurretDirection.GetX() == 0.0f && localTurretDirection.GetZ() == 0.0f
			? yaw
			: std::atan2(localTurretDirection.GetX(), localTurretDirection.GetZ()) * RADIANS_TO_DEGREES;

	const F32 yawError = std::remainder(desiredYaw - yaw, 360.0f);
	SetTurretYaw(std::remainder(yaw + std::clamp(yawError, -yawStep, yawStep), 360.0f));

	const Quaternion<F32> neutralMantlet = mantletRest * turret->GetWorldRotation();
	const Vector3D<F32>   localMantletDirection = Quaternion<F32>::Inverse(neutralMantlet) * direction;
	F32                   desiredPitch =
		std::atan2(
			-localMantletDirection.GetY(),
			std::hypot(localMantletDirection.GetX(), localMantletDirection.GetZ())) *
		RADIANS_TO_DEGREES;
	desiredPitch = std::clamp(desiredPitch, MIN_PITCH, maxDepression);

	SetGunPitch(pitch + std::clamp(desiredPitch - pitch, -pitchStep, pitchStep));
}

Vector3D<F32> TankControllerBase::ComputeBallisticDirection(
	const Vector3D<F32>& launchPosition,
	const Vector3D<F32>& targetPosition,
	F32                  projectileSpeed,
	F32                  projectileGravity) const noexcept
{
	const Vector3D<F32> offset = targetPosition - launchPosition;
	if (offset.GetSqrMagnitude() <= Mathf::EPSILON)
	{
		return GetTransform()->GetForward();
	}

	const Vector3D<F32> horizontalOffset{ offset.GetX(), 0.0f, offset.GetZ() };
	const F32           horizontalDistance = horizontalOffset.GetMagnitude();
	const F32           gravity = -projectileGravity;
	if (horizontalDistance <= Mathf::EPSILON || std::abs(gravity) <= Mathf::EPSILON || projectileSpeed <= Mathf::EPSILON)
	{
		return offset.GetNormalized();
	}

	const F64 speedSq = static_cast<F64>(projectileSpeed) * projectileSpeed;
	const F64 g = static_cast<F64>(gravity);
	const F64 r = static_cast<F64>(horizontalDistance);
	const F64 h = static_cast<F64>(offset.GetY());
	const F64 discriminant = speedSq * speedSq - g * (g * r * r + 2.0 * h * speedSq);
	if (discriminant < 0.0)
	{
		return offset.GetNormalized();
	}

	const F64           tanTheta = (speedSq - std::sqrt(discriminant)) / (g * r);
	const F64           pitchRadians = std::atan(tanTheta);
	const F32           cosPitch = static_cast<F32>(std::cos(pitchRadians));
	const F32           sinPitch = static_cast<F32>(std::sin(pitchRadians));
	const Vector3D<F32> horizontalDirection = horizontalOffset / horizontalDistance;
	return (horizontalDirection * cosPitch + Vector3D<F32>::GetUp() * sinPitch).GetNormalized();
}

Quaternion<F32> TankControllerBase::ExtractHorizontalYawRotation(const Quaternion<F32>& rotation) const noexcept
{
	Vector3D<F32> horizontalForward = rotation * Vector3D<F32>::GetForward();
	horizontalForward.SetY(0.0f);
	if (horizontalForward.GetSqrMagnitude() <= Mathf::EPSILON)
	{
		return Quaternion<F32>::GetIdentity();
	}

	horizontalForward.Normalize();
	return Quaternion<F32>::LookRotation(horizontalForward, Vector3D<F32>::GetUp());
}

F32 TankControllerBase::ComputeTiltBlendFactor(F32 alignSpeed, F32 deltaTime) const noexcept
{
	if (alignSpeed <= 0.0f)
	{
		return 1.0f;
	}

	return Mathf::Clamp(alignSpeed * deltaTime, 0.0f, 1.0f);
}

Quaternion<F32> TankControllerBase::AlignToTerrain(
	Vector3D<F32>&       worldPosition,
	const Vector3D<F32>& forwardDirection,
	F32                  blendFactor) noexcept
{
	Vector3D<F32>  targetUp = Vector3D<F32>::GetUp();
	const Actor*   terrainActor = GetWorld()->FindActorByTag("Terrain");
	const Terrain* terrain = terrainActor ? terrainActor->GetComponent<Terrain>() : nullptr;
	if (terrain && terrain->IsValid())
	{
		worldPosition.SetY(terrain->SampleHeightAtWorldPosition(worldPosition));
		targetUp = terrain->SampleNormalAtWorldPosition(worldPosition);
	}

	const F32 clampedBlend = Mathf::Clamp(blendFactor, 0.0f, 1.0f);
	if (smoothedUp.GetSqrMagnitude() <= Mathf::EPSILON)
	{
		smoothedUp = targetUp;
	}
	else
	{
		smoothedUp = Vector3D<F32>::Slerp(smoothedUp, targetUp, clampedBlend);
	}

	if (smoothedUp.GetSqrMagnitude() <= Mathf::EPSILON)
	{
		smoothedUp = Vector3D<F32>::GetUp();
	}
	else
	{
		smoothedUp.Normalize();
	}

	return ComputeSlopeAlignedRotation(forwardDirection, smoothedUp);
}

bool TankControllerBase::ResolveTerrainSlope(
	const Vector3D<F32>& previousPosition,
	Vector3D<F32>&       targetPosition) const noexcept
{
	const Actor*   terrainActor = GetWorld()->FindActorByTag("Terrain");
	const Terrain* terrain = terrainActor ? terrainActor->GetComponent<Terrain>() : nullptr;
	if (!terrain || !terrain->IsValid())
	{
		return false;
	}

	constexpr F32 BOUNDARY_MARGIN = 4.0f;
	constexpr F32 MAX_CLIMBABLE_SLOPE_DEGREES = 40.0f;
	const F32     minClimbableNormalY = std::cos(MAX_CLIMBABLE_SLOPE_DEGREES * std::numbers::pi_v<F32> / 180.0f);

	const F32 halfWidth = std::max(0.0f, terrain->GetLocalWidth() * 0.5f - BOUNDARY_MARGIN);
	const F32 halfDepth = std::max(0.0f, terrain->GetLocalDepth() * 0.5f - BOUNDARY_MARGIN);
	const F32 clampedX = std::clamp(targetPosition.GetX(), -halfWidth, halfWidth);
	const F32 clampedZ = std::clamp(targetPosition.GetZ(), -halfDepth, halfDepth);
	bool      blocked = clampedX != targetPosition.GetX() || clampedZ != targetPosition.GetZ();
	targetPosition.SetX(clampedX);
	targetPosition.SetZ(clampedZ);

	const F32           previousHeight = terrain->SampleHeightAtWorldPosition(previousPosition);
	const F32           targetHeight = terrain->SampleHeightAtWorldPosition(targetPosition);
	const Vector3D<F32> targetNormal = terrain->SampleNormalAtWorldPosition(targetPosition);
	if (targetNormal.GetY() >= minClimbableNormalY || targetHeight <= previousHeight)
	{
		return blocked;
	}

	Vector3D<F32> downhillHorizontal(targetNormal.GetX(), 0.0f, targetNormal.GetZ());
	if (downhillHorizontal.GetSqrMagnitude() > Mathf::EPSILON)
	{
		downhillHorizontal.Normalize();

		Vector3D<F32> horizontalDelta = targetPosition - previousPosition;
		horizontalDelta.SetY(0.0f);

		const F32 intoSlope = horizontalDelta.Dot(downhillHorizontal);
		if (intoSlope < 0.0f)
		{
			horizontalDelta -= downhillHorizontal * intoSlope;
		}

		Vector3D<F32> slidPosition = previousPosition + horizontalDelta;
		slidPosition.SetX(std::clamp(slidPosition.GetX(), -halfWidth, halfWidth));
		slidPosition.SetZ(std::clamp(slidPosition.GetZ(), -halfDepth, halfDepth));

		const F32           slidHeight = terrain->SampleHeightAtWorldPosition(slidPosition);
		const Vector3D<F32> slidNormal = terrain->SampleNormalAtWorldPosition(slidPosition);
		if (slidNormal.GetY() >= minClimbableNormalY || slidHeight <= previousHeight)
		{
			targetPosition.SetX(slidPosition.GetX());
			targetPosition.SetZ(slidPosition.GetZ());
			return true;
		}
	}

	targetPosition.SetX(previousPosition.GetX());
	targetPosition.SetZ(previousPosition.GetZ());
	return true;
}

void TankControllerBase::BindTreads(Transform& hull)
{
	const Vector3D<F32> hullScale = hull.GetWorldScale();
	for (Transform* child : hull.GetChildren())
	{
		Actor*              childOwner = child->GetOwner();
		const MeshRenderer* renderer = childOwner->GetComponent<MeshRenderer>();
		const MeshAsset*    mesh = renderer ? renderer->GetMesh() : nullptr;
		if (!mesh)
		{
			continue;
		}

		const TrackLayout* matchedLayout = nullptr;
		for (const TrackLayout& layout : TRACK_LAYOUTS)
		{
			if (mesh->GetName() == layout.meshName)
			{
				matchedLayout = &layout;
				break;
			}
		}

		const bool isRetroTrack = mesh->GetName().ends_with("Track");
		if (!matchedLayout && !isRetroTrack)
		{
			continue;
		}

		const Matrix4x4<F32>& localMatrix = child->GetLocalMatrix();
		const F32             localX = localMatrix.MultiplyPoint(mesh->GetBoundsCenter()).GetX();
		TankTreadBinding&     binding = treadBindings[localX < 0.0f ? 0 : 1];
		const Vector3D<F32>&  extents = mesh->GetBoundsExtents();
		const F32             halfWidth =
			std::abs(localMatrix.MultiplyVector({ extents.GetX(), 0.0f, 0.0f }).GetX()) +
			std::abs(localMatrix.MultiplyVector({ 0.0f, extents.GetY(), 0.0f }).GetX()) +
			std::abs(localMatrix.MultiplyVector({ 0.0f, 0.0f, extents.GetZ() }).GetX());
		binding.footprint = { localX * hullScale.GetX(), 2.0f * halfWidth * std::abs(hullScale.GetX()) };

		if (!matchedLayout)
		{
			continue;
		}

		const F32 loopLength = matchedLayout->signedLoopLength * std::abs(hullScale.GetZ());
		if (loopLength == 0.0f)
		{
			continue;
		}

		Animator* treadAnimator = childOwner->GetComponent<Animator>();
		if (!treadAnimator)
		{
			treadAnimator = childOwner->AddComponent<Animator>();
		}

		treadAnimator->SetSpeed(0.0f);
		treadAnimator->BindProperty(
			"TreadScroll",
			[bands = matchedLayout->scrollBands](Actor* target, F32 offset)
			{
				if (MeshRenderer* targetRenderer = target->GetComponent<MeshRenderer>())
				{
					targetRenderer->SetTextureScroll(bands, offset);
				}
			});
		if (treadAnimator->Play(&GetTreadScrollClip(), EAnimationLoopMode::LOOP))
		{
			binding.animator = treadAnimator;
			binding.signedLoopLength = loopLength;
		}
	}
}

void TankControllerBase::SetTurretYaw(F32 angle) noexcept
{
	if (angle != yaw)
	{
		yaw = angle;
		turret->SetLocalRotation(Quaternion<F32>::Euler(0.0f, yaw, 0.0f) * turretRest);
	}
}

void TankControllerBase::SetGunPitch(F32 angle) noexcept
{
	if (angle != pitch)
	{
		pitch = angle;
		mantlet->SetLocalRotation(Quaternion<F32>::Euler(pitch, 0.0f, 0.0f) * mantletRest);
	}
}

#ifdef _DEBUG
void TankControllerBase::GetDebugAimRay(
	const Vector3D<F32>& muzzleOffset,
	Vector3D<F32>&       outOrigin,
	Vector3D<F32>&       outDirection) const noexcept
{
	if (barrel)
	{
		outOrigin = barrel->GetWorldMatrix().MultiplyPoint3x4(ToBarrelLocal(muzzleOffset));
		outDirection = barrel->GetForward().GetNormalized();
		return;
	}

	const Transform* transform = GetTransform();
	outOrigin = transform->GetWorldMatrix().MultiplyPoint3x4(muzzleOffset);
	outDirection = transform->GetForward().GetNormalized();
}
#endif
