/**
 * @file
 * @brief 게임 실행에 필요한 플러그인, 입력 액션, 월드 및 디스플레이 구성 인터페이스를 선언합니다.
 */

#pragma once

#include "../UI/WorldTransition.hpp"

#include "Framework/Core.hpp"

namespace TUK
{
	class WorldBase;
}

/**
 * @class MyGame
 * @brief 게임 실행에 필요한 플러그인, 입력 액션, 월드 및 디스플레이 구성 기능을 제공합니다.
 */
class MyGame : public TUK::App
{
public:
	/**
	 * @brief 해당 게임을 초기화합니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 * @return 게임 실행에 필요한 구성을 마쳤는지 나타내는 시작 상태
	 */
	TUK::SystemStatus Startup(TUK::SystemContext& context) override;

	/**
	 * @brief 매 프레임 예약된 월드 교체와 로딩 화면을 갱신합니다.
	 * @param[in,out] context 해당 프레임의 시스템 컨텍스트
	 * @return 게임 프레임의 실행 상태
	 */
	TUK::SystemStatus Routine(TUK::SystemContext& context) override;

	/**
	 * @brief 로딩 화면 렌더링을 해제하고 게임을 종료합니다.
	 * @param[in,out] context 해당 게임의 시스템 컨텍스트
	 */
	void Shutdown(TUK::SystemContext& context) override;

	/**
	 * @brief 지정한 월드로 교체하기 전에 화면을 서서히 가립니다.
	 * @param[in] targetWorld 교체할 등록 월드
	 * @return 교체를 예약했으면 참, 요청이 진행 중이거나 대상이 유효하지 않으면 거짓
	 */
	[[nodiscard]] bool RequestWorldChange(TUK::WorldBase* targetWorld);

private:
	/**
	 * @brief 암전을 마친 뒤 교체할 대상 월드.
	 */
	TUK::WorldBase* pendingWorld = nullptr;

	/**
	 * @brief 월드가 교체되는 동안 화면에 그리는 로딩 화면.
	 */
	WorldTransition worldTransition;

	/**
	 * @brief 로딩 화면 렌더링 리스너 식별자.
	 */
	TUK::Delegate<TUK::SystemContext&>::ListenerId renderTransitionListenerId = 0;
};
