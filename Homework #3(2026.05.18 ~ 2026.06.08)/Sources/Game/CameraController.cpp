/**
 * @file
 * @brief 대상 추적 카메라 위치 보간과 1인칭·3인칭 시점 전환을 정의합니다.
 */

#include "Precompiled.hpp"
#include "CameraController.hpp"

#include "Framework/Framework.hpp"

using namespace TUK;

Transform* CameraController::GetTarget() const noexcept
{
	return target;
}

void CameraController::SetTarget(Transform* newTarget) noexcept
{
	target = newTarget;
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

bool CameraController::IsFirstPerson() const noexcept
{
	return isFirstPerson;
}

void CameraController::SetFirstPerson(bool newIsFirstPerson) noexcept
{
	if (isFirstPerson == newIsFirstPerson)
	{
		return;
	}

	isFirstPerson = newIsFirstPerson;
	followVelocity = Vector3D::GetZero();
}

const Vector3D& CameraController::GetFirstPersonOffset() const noexcept
{
	return firstPersonOffset;
}

void CameraController::SetFirstPersonOffset(const Vector3D& newOffset) noexcept
{
	firstPersonOffset = newOffset;
}

void CameraController::OnLateUpdate()
{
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

	if (target == nullptr)
	{
		return;
	}

	if (InputSystem::GetInstance().IsKeyPressed(KeyCode::ENTER))
	{
		SetFirstPerson(!isFirstPerson);
	}

	const Quaternion targetRotation{ target->GetWorldRotation() };
	if (isFirstPerson)
	{
		const Vector3D targetPosition{ target->GetWorldPosition() + (targetRotation * firstPersonOffset) };
		transform->SetWorldPosition(targetPosition);
		transform->SetWorldRotation(targetRotation);
		return;
	}

	const Vector3D targetPosition{ target->GetWorldPosition() + (targetRotation * offset) };

	const Vector3D currentPosition{ transform->GetWorldPosition() };
	const Vector3D smoothedPosition{ Vector3D::SmoothDamp(
		currentPosition,
		targetPosition,
		followVelocity,
		followSmoothTime,
		std::numeric_limits<float>::infinity(),
		TimeSystem::GetInstance().GetDeltaTime()) };

	transform->SetWorldPosition(smoothedPosition);

	const Vector3D toTarget{ target->GetWorldPosition() - transform->GetWorldPosition() };
	if (toTarget.GetSqrMagnitude() > Mathf::Epsilon)
	{
		transform->SetWorldRotation(
			Quaternion::LookRotation(toTarget.GetNormalized(), targetRotation * Vector3D::GetUp()));
	}
	else
	{
		transform->SetWorldRotation(targetRotation);
	}
}
