/**
 * @file
 * @brief 타이틀 화면의 카메라 궤도와 배경 낮밤 전환 연출 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TitleAnimationSequence.hpp"

#include "Framework/Content.hpp"

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

void TitleAnimationSequence::OnLateUpdate(SystemContext& context)
{
	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 deltaTime = timeSubsystem->GetUnscaledDeltaTime();

	static const AnimationCurve SKYBOX_CURVE(
		{ CurveKey{ 0.0f, 0.0f },
		  CurveKey{ SKYBOX_CYCLE_DURATION / 2.0f, 1.0f },
		  CurveKey{ SKYBOX_CYCLE_DURATION, 0.0f } },
		ECurveInterpolation::EASE_IN_OUT_SINE);
	static const AnimationCurve ORBIT_CURVE = AnimationCurve::Linear(0.0f, 0.0f, ORBIT_DURATION, 2.0f * std::numbers::pi_v<F32>);

	if (nightSkybox && !nightSkybox->IsDestroyed())
	{
		skyboxPlayback.Advance(deltaTime, SKYBOX_CYCLE_DURATION, EAnimationLoopMode::LOOP);
		ColorRGBA<F32> nightColor = nightSkybox->GetColor();
		nightColor.SetA(SKYBOX_CURVE.Evaluate(skyboxPlayback.GetPosition()));
		nightSkybox->SetColor(nightColor);
	}

	if (!target || target->IsDestroyed())
	{
		return;
	}

	Transform*       cameraTransform = GetTransform();
	const Transform* targetTransform = target->GetTransform();

	orbitPlayback.Advance(deltaTime, ORBIT_DURATION, EAnimationLoopMode::LOOP);
	const F32           angle = ORBIT_CURVE.Evaluate(orbitPlayback.GetPosition());
	const Vector3D<F32> offset{ std::sin(angle) * ORBIT_RADIUS, 0.0f, -std::cos(angle) * ORBIT_RADIUS };

	cameraTransform->SetWorldPosition(targetTransform->GetWorldPosition() + offset);
	cameraTransform->SetWorldRotation(Quaternion<F32>::LookRotation(-offset, Vector3D<F32>::GetUp()));
}
