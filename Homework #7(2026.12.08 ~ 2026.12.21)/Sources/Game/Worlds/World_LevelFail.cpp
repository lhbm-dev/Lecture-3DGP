/**
 * @file
 * @brief 게임 실패 화면과 타이틀 복귀 입력 구성 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "World_LevelFail.hpp"

World_ResultBase::ResultScreenSpec World_LevelFail::GetResultScreenSpec() const noexcept
{
	return {
		.titleActorName = "Game Over Text",
		.titleText = "GAME OVER",
		.missingDisplayMessage = "게임 오버 화면을 표시할 디스플레이가 없습니다."
	};
}
