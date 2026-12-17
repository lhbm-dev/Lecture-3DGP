/**
 * @file
 * @brief 전투기 배치를 구성하는 제트 스테이지 월드 타입을 선언합니다.
 */

#pragma once

#include <string_view>

#include "Framework/Core.hpp"

#include "World_LevelBase.hpp"

/**
 * @class World_LevelGrass
 * @brief 초원 스테이지의 전투기 배치를 제공합니다.
 */
class World_LevelGrass : public World_LevelBase
{
public:
	using World_LevelBase::World_LevelBase;

private:
	/**
	 * @brief 스테이지의 환경과 전투 객체를 배치합니다.
	 * @param[in,out] context 카메라와 입력을 초기화할 시스템 컨텍스트
	 * @param[in,out] assets 에셋을 불러올 서브시스템
	 * @return 배치한 적의 수
	 */
	[[nodiscard]] TUK::USize CreateLevel(TUK::SystemContext& context, TUK::AssetSubsystem* assets) override;

	/**
	 * @brief 적 파괴 시 남은 적 수 알림 문구에 사용할 비행체 유닛 복수 명칭을 반환합니다.
	 * @return 적 유닛 복수 영문 명칭("aircraft")
	 */
	[[nodiscard]] std::string_view GetEnemyUnitPluralName() const noexcept override;
};
