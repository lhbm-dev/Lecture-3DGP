/**
 * @file
 * @brief 전차와 지형 배치를 구성하는 전차 스테이지 월드 타입을 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"

#include "World_LevelBase.hpp"

/**
 * @class World_LevelTank
 * @brief 전차 스테이지의 전차와 지형 배치를 제공합니다.
 */
class World_LevelTank : public World_LevelBase
{
private:
	/**
	 * @brief 스테이지의 환경과 전투 객체를 배치합니다.
	 * @param[in,out] context 카메라와 입력을 초기화할 시스템 컨텍스트
	 * @param[in,out] assets 에셋을 불러올 서브시스템
	 * @return 배치한 적의 수
	 */
	[[nodiscard]] TUK::USize CreateLevel(TUK::SystemContext& context, TUK::AssetSubsystem* assets) override;
};
