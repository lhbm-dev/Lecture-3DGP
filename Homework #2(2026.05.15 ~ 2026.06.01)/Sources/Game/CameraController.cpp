/**
 * @file
 * @brief 대상 추적 카메라 위치 보간과 1인칭·3인칭 시점 전환을 정의합니다.
 */

#include "Precompiled.hpp"
#include "CameraController.hpp"

#include "Framework/Framework.hpp"

using namespace TUK;

Transform* CameraController::ResolveTarget()
{
	GameObject* owner{ GetOwner() };
	if (owner == nullptr)
	{
		return nullptr;
	}

	Scene* scene{ owner->GetScene() };
	if (scene == nullptr)
	{
		return nullptr;
	}

	GameObject* targetObject{ nullptr };
	if (useTargetTag)
	{
		targetObject = scene->FindObjectByTag(targetTag);
	}
	else
	{
		targetObject = scene->FindObjectByName(targetName);
	}

	if (targetObject == nullptr || targetObject->IsDestroyed())
	{
		return nullptr;
	}

	return targetObject->GetComponent<Transform>();
}

Transform* CameraController::GetTarget() noexcept
{
	return ResolveTarget();
}

void CameraController::SetTarget(Transform* newTarget) noexcept
{
	targetTag.clear();
	targetName.clear();
	useTargetTag = false;

	if (newTarget == nullptr)
	{
		return;
	}

	GameObject* targetOwner{ newTarget->GetOwner() };
	if (targetOwner == nullptr)
	{
		return;
	}

	const std::wstring_view tag{ targetOwner->GetTag() };
	if (!tag.empty() && tag != L"Untagged")
	{
		targetTag.assign(tag);
		useTargetTag = true;
		return;
	}

	targetName.assign(targetOwner->GetName());
}

const Vector3D& CameraController::GetOffset() const noexcept
{
	return offset;
}

void CameraController::SetOffset(const Vector3D& newOffset) noexcept
{
	offset = newOffset;
}

const Vector3D& CameraController::GetFollowVelocity() const noexcept
{
	return followVelocity;
}

void CameraController::SetFollowVelocity(const Vector3D& velocity) noexcept
{
	followVelocity = velocity;
}

float CameraController::GetSmoothTime() const noexcept
{
	return followSmoothTime;
}

void CameraController::SetSmoothTime(float smoothTime) noexcept
{
	followSmoothTime = smoothTime;
}

void CameraController::SetFirstPersonOffset(const Vector3D& newOffset) noexcept
{
	firstPersonOffset = newOffset;
}

void CameraController::SetThirdPersonOffset(const Vector3D& newOffset) noexcept
{
	thirdPersonOffset = newOffset;
	offset = newOffset;
}

void CameraController::SetCrosshairObject(GameObject* crosshair) noexcept
{
	crosshairObject = crosshair;
	if (crosshairObject != nullptr)
	{
		crosshairObject->SetActive(isFirstPerson);
	}
}

void CameraController::OnLateUpdate(float deltaTime)
{
	Transform* target{ ResolveTarget() };
	if (target == nullptr)
	{
		if (crosshairObject != nullptr)
		{
			crosshairObject->SetActive(false);
		}

		return;
	}

	GameObject* owner{ GetOwner() };
	if (owner == nullptr)
	{
		return;
	}

	Transform* transform{ owner->GetComponent<Transform>() };
	if (transform == nullptr)
	{
		return;
	}

	if (InputSystem::GetInstance().IsKeyPressed(KeyCode::ENTER))
	{
		isFirstPerson = !isFirstPerson;
		offset = isFirstPerson ? firstPersonOffset : thirdPersonOffset;
		if (crosshairObject != nullptr)
		{
			crosshairObject->SetActive(isFirstPerson);
		}
	}

	const Quaternion targetRotation{ target->GetWorldRotation() };
	const Vector3D   targetPosition{ target->GetWorldPosition() + (targetRotation * offset) };

	if (isFirstPerson)
	{
		transform->SetWorldPosition(targetPosition);
		transform->SetWorldRotation(targetRotation);
		return;
	}

	const Vector3D currentPosition{ transform->GetWorldPosition() };
	const Vector3D smoothedPosition{ Vector3D::SmoothDamp(
		currentPosition,
		targetPosition,
		followVelocity,
		followSmoothTime,
		std::numeric_limits<float>::infinity(),
		deltaTime) };

	transform->SetWorldPosition(smoothedPosition);

	const Vector3D toTarget{ target->GetWorldPosition() - smoothedPosition };
	if (toTarget.IsZero())
	{
		return;
	}

	transform->SetWorldRotation(Quaternion::LookRotation(toTarget, targetRotation * Vector3D::GetUp()));
}
