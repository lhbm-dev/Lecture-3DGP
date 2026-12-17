/**
 * @file
 * @brief 매 프레임 일정한 각속도로 소유 액터를 회전시키는 범용 컴포넌트를 정의합니다.
 */

#include "Precompiled.hpp"
#include "AutoRotateComponent.hpp"

#include <cmath>

#include "Framework/Platform.hpp"

using namespace TUK;

void AutoRotateComponent::OnLateUpdate(SystemContext& context)
{
	const TimeSubsystem* time = context.GetEngineSubsystem<TimeSubsystem>();
	if (!time || time->GetDeltaTime() <= 0.0f)
	{
		return;
	}

	const F32 deltaTime = useUnscaledTime ? time->GetUnscaledDeltaTime() : time->GetDeltaTime();
	if (deltaTime <= 0.0f)
	{
		return;
	}

	eulerAngles += angularVelocity * deltaTime;
	eulerAngles.SetX(std::fmod(eulerAngles.GetX(), 360.0f));
	eulerAngles.SetY(std::fmod(eulerAngles.GetY(), 360.0f));
	eulerAngles.SetZ(std::fmod(eulerAngles.GetZ(), 360.0f));

	GetTransform()->SetLocalRotation(Quaternion<F32>::Euler(eulerAngles.GetX(), eulerAngles.GetY(), eulerAngles.GetZ()));
}
