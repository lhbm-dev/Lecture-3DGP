/**
 * @file
 * @brief 플레이어 전차 액터의 전투 컴포넌트 구성을 선언합니다.
 */

#pragma once

#include "TankCharacter.hpp"

class PlayerCameraController;

/**
 * @class PlayerTank
 * @brief 플레이어가 조종하는 전차의 컴포넌트와 애니메이터, 부품 LOD를 초기화합니다.
 */
class PlayerTank final : public TankCharacter
{
public:
	using TankCharacter::TankCharacter;

	/**
	 * @brief 플레이어 전차를 추적할 카메라 컨트롤러를 지정합니다.
	 * @param[in] value 플레이어 카메라 컨트롤러 포인터
	 */
	void SetCameraController(PlayerCameraController* value) noexcept;

	/**
	 * @brief 첫 갱신 직전에 전차 컴포넌트와 애니메이터, 부품 LOD를 초기화합니다.
	 * @param[in,out] context 에셋과 시스템에 접근할 실행 컨텍스트
	 */
	void OnStart(TUK::SystemContext& context) override;

private:
	/**
	 * @brief 플레이어 전차를 추적하는 카메라 컨트롤러.
	 */
	PlayerCameraController* cameraController = nullptr;
};
