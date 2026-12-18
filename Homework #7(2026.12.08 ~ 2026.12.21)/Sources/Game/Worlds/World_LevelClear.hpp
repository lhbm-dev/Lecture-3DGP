/**
 * @file
 * @brief 게임 클리어 화면과 타이틀 복귀 입력 구성 인터페이스를 선언합니다.
 */

#pragma once

#include "World_ResultBase.hpp"

/**
 * @class World_LevelClear
 * @brief 게임 클리어 화면과 타이틀 복귀 입력 구성 기능을 제공합니다.
 */
class World_LevelClear final : public World_ResultBase
{
protected:
	/**
	 * @brief 게임 클리어 화면의 제목과 진단 문구 구성을 반환합니다.
	 * @return 게임 클리어 화면 표시 정보
	 */
	[[nodiscard]] ResultScreenSpec GetResultScreenSpec() const noexcept override;
};
