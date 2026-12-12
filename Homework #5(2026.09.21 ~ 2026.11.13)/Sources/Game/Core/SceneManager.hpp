/**
 * @file
 * @brief 현재 장면과 전환 요청 사이의 교체 시점을 관리합니다.
 */

#pragma once

#include "../UI/SceneTransition.hpp"

#include "Framework/Objects.hpp"

namespace SceneManager
{
	void Initialize(TUK::SceneSubsystem* subsystem) noexcept;
	void Release() noexcept;

	TUK::Scene* AddScene(std::string_view name, std::unique_ptr<TUK::Scene> scene);
	[[nodiscard]] TUK::Scene* FindSceneByName(std::string_view name) noexcept;
	[[nodiscard]] TUK::Scene* GetCurrentScene() noexcept;

	bool LoadScene(TUK::Scene* targetScene, TUK::F32 duration = 0.35f);
	bool LoadScene(std::string_view name, TUK::F32 duration = 0.35f);

	[[nodiscard]] bool IsTransitioning() noexcept;
}
