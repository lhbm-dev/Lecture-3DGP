/**
 * @file
 * @brief 전차 캐릭터의 공통 애니메이션 구성을 선언합니다.
 */

#pragma once

#include <string_view>

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"

/**
 * @class TankCharacter
 * @brief 전차의 대기·주행·발사 반동 애니메이터 구성을 제공합니다.
 */
class TankCharacter : public TUK::Character
{
public:
	using TUK::Character::Character;

protected:
	/**
	 * @brief 지정한 전차 에셋의 클립으로 애니메이터를 준비합니다.
	 * @param[in,out] assets 애니메이션 클립을 불러올 서브시스템
	 * @param[in] assetStem 전차 애니메이션 파일들의 공통 이름
	 */
	void InitializeTankAnimator(TUK::AssetSubsystem* assets, std::string_view assetStem);

private:
	/**
	 * @brief 전차 애니메이터가 사용하는 상태 머신.
	 */
	TUK::AnimatorController animatorController;
};
