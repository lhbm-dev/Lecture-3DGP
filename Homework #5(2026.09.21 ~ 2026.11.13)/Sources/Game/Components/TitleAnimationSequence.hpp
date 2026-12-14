/**
 * @file
 * @brief 타이틀 화면의 카메라 공전과 낮·밤 스카이박스 연출 컴포넌트를 선언합니다.
 */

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
	 * @retval nullptr 공전 대상이 설정되지 않은 경우
	 */
	[[nodiscard]] const TUK::GameObject* GetTarget() const noexcept;

	/**
	 * @brief 대상을 지정합니다.
	 * @param[in] value 새로 설정할 대상
	 */
	void SetTarget(const TUK::GameObject* value) noexcept;

	/**
	 * @brief 밤 하늘 스카이박스 렌더러를 반환합니다.
	 * @return 밤 하늘 스카이박스 렌더러 포인터
	 * @retval nullptr 밤 하늘 스카이박스 렌더러가 설정되지 않은 경우
	 */
	[[nodiscard]] const TUK::SkyboxRenderer* GetNightSkybox() const noexcept;

	/**
	 * @brief 밤 하늘 스카이박스 렌더러를 지정합니다.
	 * @param[in,out] value 투명도를 조절할 밤 하늘 스카이박스 렌더러
	 */
	void SetNightSkybox(TUK::SkyboxRenderer* value) noexcept;

private:
	/**
	 * @brief 타이틀 카메라의 공전 반경.
	 */
	static constexpr TUK::F32 ORBIT_RADIUS = 10.0f;

	/**
	 * @brief 카메라가 대상을 한 바퀴 도는 데 걸리는 시간(초).
	 */
	static constexpr TUK::F32 ORBIT_DURATION = 90.0f;

	/**
	 * @brief 낮과 밤 스카이박스 전환 한 주기의 길이(초).
	 */
	static constexpr TUK::F32 SKYBOX_CYCLE_DURATION = 30.0f;

	/**
	 * @brief 대상.
	 */
	const TUK::GameObject* target = nullptr;

	/**
	 * @brief 밤 하늘 투명도를 조절할 스카이박스 렌더러.
	 */
	TUK::SkyboxRenderer* nightSkybox = nullptr;

	/**
	 * @brief 공전 애니메이션 누적 경과 시간.
	 */
	TUK::F32 orbitTime = 0.0f;

	/**
	 * @brief 스카이박스 낮밤 전환 주기 누적 경과 시간.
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
