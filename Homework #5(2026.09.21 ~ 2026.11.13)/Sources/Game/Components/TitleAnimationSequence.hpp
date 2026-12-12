#pragma once

#include "Framework/Graphics.hpp"
#include "Framework/Objects.hpp"

/**
 * @class TitleAnimationSequence
 * @brief 타이틀 화면의 카메라와 배경 연출을 시간에 따라 진행합니다.
 */
class TitleAnimationSequence final : public TUK::Component
{
public:
	using Component::Component;

	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 */
	void OnLateUpdate() override;

	/**
	 * @brief 대상을 반환합니다.
	 * @return 대상 포인터
	 */
	[[nodiscard]] const TUK::GameObject* GetTarget() const noexcept;

	/**
	 * @brief 대상을 지정합니다.
	 * @param[in] value 새로 설정할 대상
	 */
	void SetTarget(const TUK::GameObject* value) noexcept;

	/**
	 * @brief `NightSkybox`를 반환합니다.
	 * @return `NightSkybox` 포인터
	 */
	[[nodiscard]] const TUK::SkyboxRenderer* GetNightSkybox() const noexcept;

	/**
	 * @brief `NightSkybox`를 지정합니다.
	 * @param value 새로 설정할 `NightSkybox`
	 */
	void SetNightSkybox(TUK::SkyboxRenderer* value) noexcept;

private:
	/**
	 * @brief `ORBIT_RADIUS`.
	 */
	static constexpr TUK::F32 ORBIT_RADIUS = 10.0f;

	/**
	 * @brief `ORBIT_DURATION`.
	 */
	static constexpr TUK::F32 ORBIT_DURATION = 90.0f;

	/**
	 * @brief `SKYBOX_CYCLE_DURATION`.
	 */
	static constexpr TUK::F32 SKYBOX_CYCLE_DURATION = 30.0f;

	/**
	 * @brief 대상.
	 */
	const TUK::GameObject* target = nullptr;

	/**
	 * @brief `nightSkybox`.
	 */
	TUK::SkyboxRenderer* nightSkybox = nullptr;

	/**
	 * @brief orbit 시간.
	 */
	TUK::F32 orbitTime = 0.0f;

	/**
	 * @brief skybox 주기 시간.
	 */
	TUK::F32 skyboxCycleTime = 0.0f;
};

inline const TUK::GameObject* TitleAnimationSequence::GetTarget() const noexcept
{
	return target;
}

inline void TitleAnimationSequence::SetTarget(const TUK::GameObject* value) noexcept
{
	target = value;
	orbitTime = 0.0f;
}

inline const TUK::SkyboxRenderer* TitleAnimationSequence::GetNightSkybox() const noexcept
{
	return nightSkybox;
}

inline void TitleAnimationSequence::SetNightSkybox(TUK::SkyboxRenderer* value) noexcept
{
	nightSkybox = value;
	skyboxCycleTime = 0.0f;
	if (nightSkybox)
	{
		TUK::ColorRGBA<TUK::F32> nightColor = nightSkybox->GetColor();
		nightColor.SetA(0.0f);
		nightSkybox->SetColor(nightColor);
	}
}
