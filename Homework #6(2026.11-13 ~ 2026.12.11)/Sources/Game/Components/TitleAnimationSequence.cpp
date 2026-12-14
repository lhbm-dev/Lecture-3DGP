/**
 * @file
 * @brief 타이틀 화면의 카메라 궤도와 배경 낮밤 전환 연출 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TitleAnimationSequence.hpp"

#include <array>
#include <cmath>
#include <numbers>

#include "Framework/Content.hpp"

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

void TitleAnimationSequence::OnLateUpdate(SystemContext& context)
{
	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 deltaTime = timeSubsystem->GetUnscaledDeltaTime();

	static constexpr std::array SKYBOX_KEYS{ FloatKey{ 0.0f, 0.0f },
											 FloatKey{ SKYBOX_CYCLE_DURATION / 2.0f, 1.0f },
											 FloatKey{ SKYBOX_CYCLE_DURATION, 0.0f } };
	static constexpr FloatTrack SKYBOX_TRACK{ SKYBOX_KEYS, EFloatInterpolation::EASE_IN_OUT_SINE };

	static constexpr std::array ORBIT_KEYS{ FloatKey{ 0.0f, 0.0f },
											FloatKey{ ORBIT_DURATION, 2.0f * std::numbers::pi_v<F32> } };
	static constexpr FloatTrack ORBIT_TRACK{ ORBIT_KEYS };

	if (nightSkybox && !nightSkybox->IsDestroyed())
	{
		skyboxPlayback.Advance(deltaTime, SKYBOX_CYCLE_DURATION, EAnimationLoopMode::LOOP);
		ColorRGBA<F32> nightColor = nightSkybox->GetColor();
		nightColor.SetA(SKYBOX_TRACK.Sample(skyboxPlayback.GetPosition()));
		nightSkybox->SetColor(nightColor);
	}

	if (!target || target->IsDestroyed())
	{
		return;
	}

	Transform*       cameraTransform = GetTransform();
	const Transform* targetTransform = target->GetTransform();

	orbitPlayback.Advance(deltaTime, ORBIT_DURATION, EAnimationLoopMode::LOOP);
	const F32           angle = ORBIT_TRACK.Sample(orbitPlayback.GetPosition());
	const Vector3D<F32> offset{ std::sin(angle) * ORBIT_RADIUS, 0.0f, -std::cos(angle) * ORBIT_RADIUS };

	cameraTransform->SetWorldPosition(targetTransform->GetWorldPosition() + offset);
	cameraTransform->SetWorldRotation(Quaternion<F32>::LookRotation(-offset, Vector3D<F32>::GetUp()));
}
