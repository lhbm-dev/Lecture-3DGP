/**
 * @file
 * @brief GPU 파티클 시뮬레이터와 렌더러를 내장해 연기 등 파티클 이펙트를 재생하는 파생 액터를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

/**
 * @enum SmokeEffectPreset
 * @brief 연기 파티클 이펙트의 모양과 방출 속도를 결정하는 프리셋을 정의합니다.
 */
enum class SmokeEffectPreset : TUK::U8
{
	/**
	 * @brief 주포 발사 직후 포구에서 뿜어져 나오는 연기를 의미합니다.
	 */
	MUZZLE,

	/**
	 * @brief 체력이 낮아진 기체에서 옅게 피어오르는 경증 손상 연기를 의미합니다.
	 */
	DAMAGE_LIGHT,

	/**
	 * @brief 체력이 위급한 기체에서 짙고 빠르게 피어오르는 중증 손상 연기를 의미합니다.
	 */
	DAMAGE_HEAVY
};

/**
 * @class ParticleEffectActor
 * @brief ParticleSimulator와 ParticleRenderer를 OnStart에서 구성해 단발성 파티클 이펙트를 재생합니다.
 */
class ParticleEffectActor final : public TUK::Actor
{
public:
	using TUK::Actor::Actor;

	/**
	 * @brief 첫 갱신 직전에 시뮬레이터와 렌더러 컴포넌트를 부착하고 설정된 프리셋을 적용합니다.
	 * @param[in,out] context 에셋 서브시스템에 접근할 시스템 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

	/**
	 * @brief 재생할 연기 이펙트 프리셋을 설정합니다.
	 * @param[in] value 적용할 연기 프리셋
	 */
	void SetSmokePreset(SmokeEffectPreset value) noexcept;

	/**
	 * @brief 방향성 연기의 진행 방향을 설정합니다.
	 * @param[in] value 월드 공간 진행 방향
	 */
	void SetLaunchDirection(const TUK::Vector3D<TUK::F32>& value) noexcept;

	/**
	 * @brief 기체 크기에 맞춰 입자 크기와 속도에 곱할 배율을 설정합니다.
	 * @param[in] value 크기 배율
	 */
	void SetScaleFactor(TUK::F32 value) noexcept;

private:
	/**
	 * @brief 적용할 연기 이펙트 프리셋.
	 */
	SmokeEffectPreset preset = SmokeEffectPreset::MUZZLE;

	/**
	 * @brief 방향성 연기의 월드 공간 진행 방향.
	 */
	TUK::Vector3D<TUK::F32> launchDirection = TUK::Vector3D<TUK::F32>::GetUp();

	/**
	 * @brief 입자 크기와 이동 속도에 곱할 배율.
	 */
	TUK::F32 scaleFactor = 1.0f;
};
