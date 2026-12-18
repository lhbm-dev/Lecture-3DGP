/**
 * @file
 * @brief 연기·파편·폭발 파티클을 재생하는 액터를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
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

	/**
	 * @brief 파괴 파편 프리셋을 선택합니다.
	 * @param[in] variant 파편 메시를 선택할 번호
	 * @param[in] playerDebris 플레이어 기체의 파편을 사용하려면 참
	 */
	void SetDebris(TUK::USize variant, bool playerDebris) noexcept;

	/**
	 * @brief 파괴 폭발 프리셋과 점광원의 추가 범위를 설정합니다.
	 * @param[in] lightRangeBonus 점광원의 기본 범위에 더할 거리
	 */
	void SetExplosion(TUK::F32 lightRangeBonus = 0.0f) noexcept;

	/**
	 * @brief 재생 완료 또는 리소스 로드 실패를 알릴 콜백을 설정합니다.
	 * @param[in] callback 효과가 종료될 때 호출할 함수
	 */
	void SetOnComplete(TUK::Action<> callback) noexcept;

private:
	/**
	 * @brief 선택한 연기 프리셋의 시뮬레이터와 렌더러를 준비합니다.
	 * @param[in,out] assets 머티리얼을 불러올 서브시스템
	 * @param[in] compute 입자 시뮬레이션 셰이더
	 * @return 재생 준비에 성공하면 참
	 */
	[[nodiscard]] bool StartSmoke(TUK::AssetSubsystem* assets, const TUK::ShaderAsset* compute);

	/**
	 * @brief 선택한 파편 메시의 시뮬레이터와 렌더러를 준비합니다.
	 * @param[in,out] assets 메시와 머티리얼을 불러올 서브시스템
	 * @param[in] compute 입자 시뮬레이션 셰이더
	 * @return 재생 준비에 성공하면 참
	 */
	[[nodiscard]] bool StartDebris(TUK::AssetSubsystem* assets, const TUK::ShaderAsset* compute);

	/**
	 * @brief 폭발 입자와 조명의 재생을 준비합니다.
	 * @param[in,out] assets 머티리얼을 불러올 서브시스템
	 * @param[in] compute 입자 시뮬레이션 셰이더
	 * @return 재생 준비에 성공하면 참
	 */
	[[nodiscard]] bool StartExplosion(TUK::AssetSubsystem* assets, const TUK::ShaderAsset* compute);

	/**
	 * @brief 재생할 파티클 종류.
	 */
	TUK::ParticleMode mode = TUK::ParticleMode::SMOKE;

	/**
	 * @brief 파편 메시를 선택할 번호.
	 */
	TUK::USize debrisVariant = 0;

	/**
	 * @brief 플레이어 기체의 파편 프리셋 사용 여부.
	 */
	bool isPlayerDebris = false;

	/**
	 * @brief 효과 종료를 알릴 콜백.
	 */
	TUK::Action<> onComplete;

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

	/**
	 * @brief 폭발 점광원의 기본 범위에 더할 거리.
	 */
	TUK::F32 explosionLightRangeBonus = 0.0f;
};
