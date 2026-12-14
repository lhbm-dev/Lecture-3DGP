/**
 * @file
 * @brief 월드 전환 화면의 페이드 애니메이션 표시 인터페이스를 선언합니다.
 */

#pragma once

#include <filesystem>

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

#include "Transition.hpp"

/**
 * @class WorldTransition
 * @brief 월드 전환 화면의 페이드 애니메이션 표시 기능을 제공합니다.
 */
class WorldTransition : public Transition
{
public:
	/**
	 * @brief 월드 렌더링 뒤 활성 렌더 타깃 전체에 페이드를 그립니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void Render(TUK::SystemContext& context) const;

	/**
	 * @brief 화면 전환 페이드가 현재 진행 중인지 확인합니다.
	 * @return 해당 전환의 진행 여부
	 */
	[[nodiscard]] bool IsActive() const noexcept;

	/**
	 * @brief 월드 전환 중 화면을 가리는 페이드 색상을 반환합니다.
	 * @return 페이드 색상 참조
	 */
	[[nodiscard]] const TUK::ColorRGBA<TUK::F32>& GetFadeColor() const noexcept;

	/**
	 * @brief 지정한 색으로 월드 전환 중 화면을 가릴 색을 설정합니다.
	 * @param[in] value 월드 전환 중 화면을 덮을 색
	 */
	void SetFadeColor(const TUK::ColorRGBA<TUK::F32>& value) noexcept;

private:
	/**
	 * @brief 화면 전환 페이드 렌더링에 사용할 머티리얼 파일 경로.
	 */
	std::filesystem::path materialPath = "Content/Materials/WorldTransition.tukmat";

	/**
	 * @brief 월드 전환 중 화면을 가릴 색상.
	 */
	TUK::ColorRGBA<TUK::F32> fadeColor{ 0.0f, 0.0f, 0.0f, 1.0f };
};

inline bool WorldTransition::IsActive() const noexcept
{
	return GetState() != TransitionState::IDLE && GetState() != TransitionState::CLOSE_COMPLETE;
}

inline const TUK::ColorRGBA<TUK::F32>& WorldTransition::GetFadeColor() const noexcept
{
	return fadeColor;
}

inline void WorldTransition::SetFadeColor(const TUK::ColorRGBA<TUK::F32>& value) noexcept
{
	fadeColor = value;
}
