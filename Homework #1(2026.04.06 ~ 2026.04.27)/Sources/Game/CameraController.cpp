/**
 * @file
 * @brief 대상 변환의 위치와 시선을 따라가는 카메라 추적 제어를 정의합니다.
 */

#include "Precompiled.hpp"
#include "CameraController.hpp"

#include "Framework/Framework.hpp"

using namespace TUK;

Transform* CameraController::GetTarget() const
{
	return target;
}

void CameraController::SetTarget(Transform* newTarget)
{
	target = newTarget;
	followVelocity = Vector3D::GetZero();
}

const Vector3D& CameraController::GetOffset() const
{
	return offset;
}

void CameraController::SetOffset(const Vector3D& newOffset)
{
	offset = newOffset;
}

void CameraController::OnLateUpdate()
{
	if (!target)
	{
		return;
	}

	Transform* transform = GetTransform();
	if (!transform)
	{
		return;
	}

	const Quaternion targetRotation = target->GetWorldRotation();
	const Vector3D   targetPosition = target->GetWorldPosition() + (targetRotation * offset);

	const Vector3D currentPosition = transform->GetWorldPosition();
	const Vector3D smoothedPosition = Vector3D::SmoothDamp(
		currentPosition,
		targetPosition,
		followVelocity,
		0.125f,
		std::numeric_limits<float>::infinity(),
		Timer::GetDeltaTime());

	transform->SetWorldPosition(smoothedPosition);

	const Vector3D toTarget = target->GetWorldPosition() - smoothedPosition;
	if (toTarget.IsZero())
	{
		return;
	}

	transform->SetWorldRotation(Quaternion::LookRotation(toTarget, targetRotation * Vector3D::GetUp()));
}
