/**
 * @file
 * @brief 게임의 월드 전환 시점과 화면 페이드 제어 인터페이스를 선언합니다.
 */

#pragma once

#include "Framework/Objects.hpp"

#include "../UI/WorldTransition.hpp"

/**
 * @class MyWorldSubsystem
 * @brief 게임의 월드 전환 시점과 화면 페이드 제어 기능을 제공합니다.
 */
class MyWorldSubsystem final : public TUK::WorldSubsystem
{
public:
	/**
	 * @brief 실패 화면은 바로 예약하고 그 외 화면은 페이드로 화면을 덮은 뒤 예약합니다.
	 * @param[in] targetWorld 교체할 대상 월드
	 * @return 전환 요청을 수락했는지 여부
	 */
	[[nodiscard]] bool RequestWorldChange(TUK::World* targetWorld) override;

	/**
	 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 * @return 시작 월드를 선택했는지 나타내는 상태
	 */
	TUK::SystemStatus OnStartup(TUK::SystemContext& context) override;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
	 */
	TUK::SystemStatus OnUpdate(TUK::SystemContext& context) override;

	/**
	 * @brief 현재 월드와 UI의 후처리 뒤에 화면 전환을 그립니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void PostRender(TUK::SystemContext& context) override;

private:
	/**
	 * @brief 페이드로 화면을 완전히 덮었을 때 월드 교체를 예약합니다.
	 */
	void OnFadeCovered();

	/**
	 * @brief 새 월드가 초기화되면 화면을 다시 드러내기 시작합니다.
	 * @param[in] enteredWorld 진입한 월드
	 */
	void OnWorldEntered(TUK::const World* enteredWorld);

	/**
	 * @brief 월드 퇴장 시 해당 월드에서 보류 중이던 전환을 취소합니다.
	 * @param[in] exitedWorld 퇴장한 월드
	 */
	void OnWorldExited(TUK::const World* exitedWorld) noexcept;

	/**
	 * @brief 화면이 덮였을 때 교체할 대상 월드.
	 */
	TUK::World* fadeTargetWorld = nullptr;

	/**
	 * @brief 월드 엔티티와 별개로 보관하는 화면 전환.
	 */
	WorldTransition worldTransition;
};
