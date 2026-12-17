/**
 * @file
 * @brief 방향광 컴포넌트를 내장하고 OnStart에서 직접광·주변광 속성을 적용하는 파생 액터를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"

/**
 * @class DirectionalLightActor
 * @brief DirectionalLight 컴포넌트와 직접광·주변광 초기화를 OnStart에서 수행하는 방향광 액터입니다.
 */
class DirectionalLightActor final : public TUK::Actor
{
public:
	using TUK::Actor::Actor;

	/**
	 * @brief 첫 갱신 직전에 DirectionalLight 컴포넌트를 준비하고 설정된 광원 속성을 적용합니다.
	 * @param[in,out] context 현재 프레임의 시스템 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

	/**
	 * @brief 내장 DirectionalLight 컴포넌트를 반환하며 없으면 생성해 부착합니다.
	 * @return DirectionalLight 컴포넌트 포인터
	 */
	[[nodiscard]] TUK::DirectionalLight* GetLight();

	/**
	 * @brief 직접광 색상을 설정합니다.
	 * @param[in] value 직접광 색상
	 */
	void SetColor(const TUK::ColorRGBA<TUK::F32>& value) noexcept;

	/**
	 * @brief 직접광 세기를 설정합니다.
	 * @param[in] value 직접광 세기
	 */
	void SetIntensity(TUK::F32 value) noexcept;

	/**
	 * @brief 주변광 색상을 설정합니다.
	 * @param[in] value 주변광 색상
	 */
	void SetAmbientColor(const TUK::ColorRGBA<TUK::F32>& value) noexcept;

private:
	/**
	 * @brief 직접광 색상.
	 */
	TUK::ColorRGBA<TUK::F32> color = TUK::ColorRGBA<TUK::F32>::GetWhite();

	/**
	 * @brief 직접광 세기.
	 */
	TUK::F32 intensity = 1.0f;

	/**
	 * @brief 주변광 색상.
	 */
	TUK::ColorRGBA<TUK::F32> ambientColor{ 0.15f, 0.15f, 0.15f, 1.0f };
};
