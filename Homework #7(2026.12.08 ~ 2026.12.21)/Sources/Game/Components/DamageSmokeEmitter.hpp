/**
 * @file
 * @brief 손상된 전투 액터에서 주기적으로 연기를 방출하는 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

#include "../Actors/ParticleEffectActor.hpp"

/**
 * @class DamageSmokeEmitter
 * @brief 체력이 낮은 전투 액터의 배기구 또는 상단에서 연기를 주기적으로 방출합니다.
 */
class DamageSmokeEmitter final : public TUK::ComponentBase
{
public:
	using TUK::ComponentBase::ComponentBase;

	/**
	 * @brief 이동과 피해 처리가 끝난 뒤 손상 상태에 따라 연기를 방출합니다.
	 * @param[in,out] context 경과 시간에 접근할 시스템 컨텍스트
	 */
	void OnLateUpdate(TUK::SystemContext& context) override;

	/**
	 * @brief 연기를 내기 시작하는 체력 상한을 설정합니다.
	 * @param[in] value 연기를 방출할 수 있는 최대 현재 체력
	 */
	void SetLightSmokeHealthThreshold(TUK::I32 value) noexcept;

private:
	/**
	 * @brief 지정한 위치에 손상 연기 파티클 액터를 생성합니다.
	 * @param[in] position 연기를 방출할 월드 위치
	 * @param[in] preset 적용할 연기 프리셋
	 * @param[in] scaleFactor 기체 크기에 맞춘 배율
	 */
	void EmitSmokeAt(const TUK::Vector3D<TUK::F32>& position, SmokeEffectPreset preset, TUK::F32 scaleFactor);

	/**
	 * @brief 연기를 내기 시작하는 체력 상한.
	 */
	TUK::I32 lightSmokeHealthThreshold = 15;

	/**
	 * @brief 다음 연기 방출까지 진행된 비율. 1이면 즉시 방출합니다.
	 */
	TUK::F32 emissionProgress = 1.0f;

	/**
	 * @brief 배기구가 여러 개인 기체에서 경증 시 교대 방출할 인덱스.
	 */
	TUK::USize exhaustIndex = 0;
};
