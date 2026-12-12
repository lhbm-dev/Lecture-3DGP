#pragma once

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"

/**
 * @class MyEngine
 * @brief 프로그램의 엔진 초기화와 실행 제어를 구성합니다.
 */
class MyEngine : public TUK::Engine
{
public:
	using Engine::Engine;

	/**
	 * @brief 해당 엔진을 초기화합니다.
	 * @return 엔진 구성을 완료했으면 계속 진행, 준비에 실패했으면 실패
	 */
	TUK::SystemStatus Startup() override;

private:
	/**
	 * @brief 렌더링 서브시스템 추가를 알리는 이벤트에 대응합니다.
	 * @param subsystem 서브시스템
	 */
	void OnRenderSubsystemAdded(TUK::RenderSubsystem* subsystem);

	/**
	 * @brief 디스플레이 서브시스템.
	 */
	TUK::DisplaySubsystem* displaySubsystem = nullptr;

	/**
	 * @brief 렌더링 서브시스템.
	 */
	TUK::RenderSubsystem* renderSubsystem = nullptr;

	/**
	 * @brief 이벤트 서브시스템.
	 */
	TUK::EventSubsystem* eventSubsystem = nullptr;
};
