/**
 * @file
 * @brief 입력 상태를 비행체 회전, 이동과 발사 동작으로 변환하는 제어 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"

#include "JetControllerBase.hpp"

namespace TUK
{
	class InputSubsystem;
}

/**
 * @class PlayerJetController
 * @brief 입력 상태를 비행체 회전, 이동과 발사 동작으로 변환하는 제어 기능을 제공합니다.
 */
class PlayerJetController final : public JetControllerBase
{
public:
	explicit PlayerJetController(TUK::Entity* owner) noexcept;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 */
	void OnUpdate(TUK::SystemContext&) override;

	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 */
	void OnLateUpdate(TUK::SystemContext&) override;

	/**
	 * @brief 비트리거 콜라이더와의 충돌이 시작될 때 호출됩니다.
	 * @param[in] collision 충돌 대상 정보
	 */
	void OnCollisionEnter(const TUK::Collision& collision) override;

	/**
	 * @brief 가속 중 플레이어 전투기의 이동 속도에 적용하는 배율을 반환합니다.
	 * @return 가속 중 기본 이동 속도에 곱하는 배율
	 */
	[[nodiscard]] TUK::F32 GetBoostMultiplier() const noexcept;

	/**
	 * @brief 지정한 값으로 가속 중 기본 이동 속도에 적용할 배율을 설정합니다.
	 * @param[in] value 가속 중 기본 이동 속도에 곱할 배율
	 */
	void SetBoostMultiplier(TUK::F32 value) noexcept;

private:
	/**
	 * @brief 입력 방향에 따라 비행체를 이동시키고 지형 충돌 여부를 검사합니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 * @param[in] input 입력 상태를 조회할 입력 서브시스템
	 * @return 지형 충돌로 추락하지 않고 후속 갱신을 계속 진행할 수 있는지 여부
	 */
	[[nodiscard]] bool UpdateMovement(TUK::SystemContext& context, const TUK::InputSubsystem& input);

	/**
	 * @brief 지형에 충돌한 소유 엔티티의 제거를 예약합니다.
	 */
	void CrashIntoTerrain();

	/**
	 * @brief 기본 이동 속도.
	 */
	static constexpr TUK::F32 DEFAULT_MOVE_SPEED = 20.0f;

	/**
	 * @brief 기본 가속 배율.
	 */
	static constexpr TUK::F32 DEFAULT_BOOST_MULTIPLIER = 2.0f;

	/**
	 * @brief 기본 회전 속도.
	 */
	static constexpr TUK::F32 DEFAULT_ROTATION_SPEED = 0.1f;

	/**
	 * @brief 기본 총구 로컬 오프셋.
	 */
	static inline const TUK::Vector3D<TUK::F32> DEFAULT_MUZZLE_OFFSET{ 0.0f, 0.0f, 5.5f };

	/**
	 * @brief 가속 중 기본 이동 속도에 곱할 배율.
	 */
	TUK::F32 boostMultiplier = DEFAULT_BOOST_MULTIPLIER;
};

inline TUK::F32 PlayerJetController::GetBoostMultiplier() const noexcept
{
	return boostMultiplier;
}

inline void PlayerJetController::SetBoostMultiplier(TUK::F32 value) noexcept
{
	boostMultiplier = value;
}
