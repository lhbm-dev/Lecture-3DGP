/**
 * @file
 * @brief 타이틀 화면의 카메라 궤도와 배경 낮밤 전환 연출 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Content.hpp"

#include "Framework/Actors.hpp"
#include "Framework/Graphics.hpp"

/**
 * @class TitleAnimationSequence
 * @brief 타이틀 화면의 카메라 궤도와 배경 낮밤 전환 연출 기능을 제공합니다.
 */
class TitleAnimationSequence final : public TUK::ComponentBase
{
public:
	using ComponentBase::ComponentBase;

	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 */
	void OnLateUpdate(TUK::SystemContext&) override;

	/**
	 * @brief 타이틀 화면 카메라의 위치 기준이 되는 액터를 반환합니다.
	 * @return 카메라 위치 기준 액터 포인터
	 */
	[[nodiscard]] const TUK::Actor* GetTarget() const noexcept;

	/**
	 * @brief 지정한 액터를 타이틀 화면 카메라의 위치 기준으로 설정합니다.
	 * @param[in] value 카메라 위치 기준으로 삼을 대상 액터
	 */
	void SetTarget(const TUK::Actor* value) noexcept;

	/**
	 * @brief 밤하늘 스카이박스 렌더러를 반환합니다.
	 * @return 밤하늘 스카이박스 렌더러 포인터
	 */
	[[nodiscard]] const TUK::SkyboxRenderer* GetNightSkybox() const noexcept;

	/**
	 * @brief 밤하늘 스카이박스 렌더러를 설정합니다.
	 * @param[in] value 새로 설정할 밤하늘 스카이박스 렌더러
	 */
	void SetNightSkybox(TUK::SkyboxRenderer* value) noexcept;

private:
	/**
	 * @brief 타이틀 카메라가 대상을 중심으로 회전하는 반경.
	 */
	static constexpr TUK::F32 ORBIT_RADIUS = 10.0f;

	/**
	 * @brief 타이틀 카메라가 대상을 한 바퀴 도는 데 걸리는 시간(초).
	 */
	static constexpr TUK::F32 ORBIT_DURATION = 90.0f;

	/**
	 * @brief 낮과 밤이 한 번 순환하는 데 걸리는 시간(초).
	 */
	static constexpr TUK::F32 SKYBOX_CYCLE_DURATION = 30.0f;

	/**
	 * @brief 타이틀 화면에서 카메라 위치의 기준으로 삼는 액터.
	 */
	const TUK::Actor* target = nullptr;

	/**
	 * @brief 타이틀 화면의 밤하늘을 표시하는 렌더러.
	 */
	TUK::SkyboxRenderer* nightSkybox = nullptr;

	/**
	 * @brief 타이틀 카메라의 회전 재생 상태.
	 */
	TUK::AnimationPlayback orbitPlayback;

	/**
	 * @brief 타이틀 화면의 낮밤 전환 재생 상태.
	 */
	TUK::AnimationPlayback skyboxPlayback;
};

inline const TUK::Actor* TitleAnimationSequence::GetTarget() const noexcept
{
	return target;
}

inline void TitleAnimationSequence::SetTarget(const TUK::Actor* value) noexcept
{
	target = value;
	orbitPlayback.Reset();
}

inline const TUK::SkyboxRenderer* TitleAnimationSequence::GetNightSkybox() const noexcept
{
	return nightSkybox;
}

inline void TitleAnimationSequence::SetNightSkybox(TUK::SkyboxRenderer* value) noexcept
{
	nightSkybox = value;
	skyboxPlayback.Reset();
	if (nightSkybox)
	{
		TUK::ColorRGBA<TUK::F32> nightColor = nightSkybox->GetColor();
		nightColor.SetA(0.0f);
		nightSkybox->SetColor(nightColor);
	}
}
