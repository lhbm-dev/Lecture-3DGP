/**
 * @file
 * @brief 플레이어 제트기 액터의 전투 컴포넌트 구성을 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"

class PlayerCameraController;

/**
 * @class PlayerJet
 * @brief 플레이어가 조종하는 비행 기체의 컴포넌트와 로터 애니메이터를 초기화합니다.
 */
class PlayerJet final : public TUK::Character
{
public:
	using TUK::Character::Character;

	/**
	 * @brief 플레이어 기체를 추적할 카메라 컨트롤러를 지정합니다.
	 * @param[in] value 플레이어 카메라 컨트롤러 포인터
	 */
	void SetCameraController(PlayerCameraController* value) noexcept;

	/**
	 * @brief 첫 갱신 직전에 기체 컴포넌트와 로터 애니메이터를 초기화합니다.
	 * @param[in,out] context 에셋과 시스템에 접근할 실행 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

private:
	/**
	 * @brief 플레이어 헬기의 로터 회전 상태 머신을 구성합니다.
	 * @param[in,out] assets 애니메이션 클립을 불러올 에셋 서브시스템
	 */
	void BuildAnimatorController(TUK::AssetSubsystem* assets);

	/**
	 * @brief 플레이어 기체를 추적하는 카메라 컨트롤러.
	 */
	PlayerCameraController* cameraController = nullptr;

	/**
	 * @brief 플레이어 헬기의 로터 회전 상태 머신 컨트롤러.
	 */
	TUK::AnimatorController animatorController;
};
