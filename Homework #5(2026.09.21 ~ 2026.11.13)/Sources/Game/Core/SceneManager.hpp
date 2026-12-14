/**
 * @file
 * @brief 현재 장면과 전환 요청 사이의 교체 시점을 관리하는 함수를 선언합니다.
 */

#pragma once

#include "../UI/SceneTransition.hpp"

#include "Framework/Objects.hpp"

namespace SceneManager
{
	/**
	 * @brief 게임 코드에서 사용할 장면 서브시스템을 연결하고 전환 효과를 준비합니다.
	 * @param[in,out] subsystem 연결할 장면 서브시스템 포인터
	 */
	void Initialize(TUK::SceneSubsystem* subsystem) noexcept;

	/**
	 * @brief 장면 진입 리스너와 등록된 장면 색인을 정리합니다.
	 */
	void Release() noexcept;

	/**
	 * @brief 장면을 서브시스템에 등록하고 이름으로 찾을 수 있도록 색인합니다.
	 * @param[in] name 장면을 식별할 이름
	 * @param[in,out] scene 소유권을 이전해 등록할 장면
	 * @return 등록된 장면 포인터
	 * @retval nullptr 장면 서브시스템이 연결되지 않았거나 등록에 실패한 경우
	 */
	TUK::Scene* AddScene(std::string_view name, std::unique_ptr<TUK::Scene> scene);

	/**
	 * @brief 등록한 이름으로 장면을 조회합니다.
	 * @param[in] name 찾을 장면 이름
	 * @return 이름이 일치하는 장면 포인터
	 * @retval nullptr 일치하는 장면이 등록되지 않은 경우
	 */
	[[nodiscard]] TUK::Scene* FindSceneByName(std::string_view name) noexcept;

	/**
	 * @brief 현재 활성 장면을 반환합니다.
	 * @return 현재 활성 장면 포인터
	 * @retval nullptr 연결된 서브시스템이나 활성 장면이 없는 경우
	 */
	[[nodiscard]] TUK::Scene* GetCurrentScene() noexcept;

	/**
	 * @brief 지정한 장면으로 즉시 전환하거나 전환 효과를 거쳐 이동합니다.
	 * @param[in,out] targetScene 전환할 대상 장면 포인터
	 * @param[in] duration 전환 연출 지속 시간, 0 이하이면 즉시 전환
	 * @return 장면 전환 요청이 수락되었는지 여부
	 */
	bool LoadScene(TUK::Scene* targetScene, TUK::F32 duration = 0.35f);

	/**
	 * @brief 지정한 이름의 장면을 찾아 전환합니다.
	 * @param[in] name 전환할 대상 장면 이름
	 * @param[in] duration 전환 연출 지속 시간, 0 이하이면 즉시 전환
	 * @return 장면을 찾고 전환 요청이 수락되었는지 여부
	 */
	bool LoadScene(std::string_view name, TUK::F32 duration = 0.35f);

	/**
	 * @brief 화면 전환 효과가 현재 진행 중인지 확인합니다.
	 * @return 화면 전환 진행 여부
	 */
	[[nodiscard]] bool IsTransitioning() noexcept;
}
