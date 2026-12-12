#pragma once

#include <filesystem>

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

#include "Transition.hpp"

/**
 * @class WorldTransition
 * @brief 월드 전환 화면에 페이드 애니메이션을 표시합니다.
 */
class WorldTransition : public Transition
{
public:
	/**
	 * @brief 월드 렌더링 뒤 활성 렌더 타깃 전체에 페이드를 그립니다.
	 * @param systemContext 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void Render(TUK::SystemContext& systemContext) const;

	/**
	 * @brief 활성 상태에 해당하는지 확인합니다.
	 * @return 해당 전환의 진행 여부
	 */
	[[nodiscard]] bool IsActive() const noexcept;

	/**
	 * @brief 페이드 색상을 반환합니다.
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
	 * @brief 머터리얼 경로.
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
