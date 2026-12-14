/**
 * @file
 * @brief 타이틀 화면 카메라 공전과 스카이박스 투명도 주기 갱신 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "TitleAnimationSequence.hpp"

#include "../Core/Time.hpp"

using namespace TUK;

void TitleAnimationSequence::OnLateUpdate()
{
	const F32 deltaTime = Time::GetUnscaledDeltaTime();

	/**
	 * @brief 한 바퀴에 해당하는 라디안 각도.
	 */
	constexpr F32 TWO_PI = 2.0f * std::numbers::pi_v<F32>;

	if (nightSkybox && !nightSkybox->IsDestroyed())
	{
		skyboxCycleTime = std::fmod(skyboxCycleTime + deltaTime, SKYBOX_CYCLE_DURATION);
		const F32 phase = TWO_PI * skyboxCycleTime / SKYBOX_CYCLE_DURATION;
		const F32 nightAlpha = 0.5f - 0.5f * std::cos(phase);

		ColorRGBA<F32> nightColor = nightSkybox->GetColor();
		nightColor.SetA(nightAlpha);
		nightSkybox->SetColor(nightColor);
	}

	if (!target || target->IsDestroyed())
	{
		return;
	}

	Transform*       cameraTransform = GetOwner()->GetComponent<Transform>();
	const Transform* targetTransform = target->GetComponent<Transform>();
	if (!cameraTransform || !targetTransform)
	{
		return;
	}

	orbitTime = std::fmod(orbitTime + deltaTime, ORBIT_DURATION);
	const F32           angle = TWO_PI * orbitTime / ORBIT_DURATION;
	const Vector3D<F32> offset{ std::sin(angle) * ORBIT_RADIUS, 0.0f, -std::cos(angle) * ORBIT_RADIUS };

	cameraTransform->SetWorldPosition(targetTransform->GetWorldPosition() + offset);
	cameraTransform->SetWorldRotation(Quaternion<F32>::LookRotation(-offset, Vector3D<F32>::GetUp()));
}
