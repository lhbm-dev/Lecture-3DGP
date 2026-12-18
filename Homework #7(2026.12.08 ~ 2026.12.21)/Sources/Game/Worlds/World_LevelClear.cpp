/**
 * @file
 * @brief 게임 클리어 화면과 타이틀 복귀 입력 구성 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelClear.hpp"

World_ResultBase::ResultScreenSpec World_LevelClear::GetResultScreenSpec() const noexcept
{
	return {
		.titleActorName = "Game Clear Text",
		.titleText = "GAME CLEAR",
		.missingDisplayMessage = "게임 클리어 화면을 표시할 디스플레이가 없습니다."
	};
}
