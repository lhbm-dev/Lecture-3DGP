/**
 * @file
 * @brief 과제 게임의 서브시스템 초기화와 장면 등록을 담당하는 앱 클래스를 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Objects.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Resources.hpp"

/**
 * @class MyGame
 * @brief 프로그램 시작 시 게임 시스템과 첫 화면을 구성합니다.
 */
class MyGame : public TUK::App
{
public:
	using App::App;

	/**
	 * @brief 해당 게임을 초기화합니다.
	 * @return 게임 실행에 필요한 구성을 마쳤는지 나타내는 시작 상태
	 */
	TUK::SystemStatus Startup() override;

	/**
	 * @brief 매 프레임 게임 루프의 주 실행 단계를 처리합니다.
	 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
	 */
	TUK::SystemStatus Routine() override;

	/**
	 * @brief 해당 게임을 종료합니다.
	 */
	void Shutdown() override;

private:
	/**
	 * @brief 입력 서브시스템 추가를 알리는 이벤트에 대응합니다.
	 * @param[in,out] subsystem 추가된 입력 서브시스템
	 */
	void OnInputSubsystemAdded(TUK::InputSubsystem* subsystem);

	/**
	 * @brief 입력 서브시스템 제거를 알리는 이벤트에 대응합니다.
	 * @param[in,out] subsystem 제거된 입력 서브시스템
	 */
	void OnInputSubsystemRemoved(TUK::InputSubsystem* subsystem);

	/**
	 * @brief 장면 서브시스템 추가를 알리는 이벤트에 대응합니다.
	 * @param[in,out] subsystem 추가된 장면 서브시스템
	 */
	void OnSceneSubsystemAdded(TUK::SceneSubsystem* subsystem);

	/**
	 * @brief 장면 서브시스템 제거를 알리는 이벤트에 대응합니다.
	 * @param[in,out] subsystem 제거된 장면 서브시스템
	 */
	void OnSceneSubsystemRemoved(TUK::SceneSubsystem* subsystem);

	/**
	 * @brief 에셋 서브시스템 추가를 알리는 이벤트에 대응합니다.
	 * @param[in,out] subsystem 추가된 에셋 서브시스템
	 */
	void OnAssetSubsystemAdded(TUK::AssetSubsystem* subsystem);

	/**
	 * @brief 에셋 서브시스템 제거를 알리는 이벤트에 대응합니다.
	 * @param[in,out] subsystem 제거된 에셋 서브시스템
	 */
	void OnAssetSubsystemRemoved(TUK::AssetSubsystem* subsystem);

	/**
	 * @brief 이벤트 서브시스템.
	 */
	TUK::EventSubsystem* eventSubsystem = nullptr;

	/**
	 * @brief 디스플레이 서브시스템.
	 */
	TUK::DisplaySubsystem* displaySubsystem = nullptr;

	/**
	 * @brief 렌더링 서브시스템.
	 */
	TUK::RenderSubsystem* renderSubsystem = nullptr;

	/**
	 * @brief 장면 서브시스템.
	 */
	TUK::SceneSubsystem* sceneSubsystem = nullptr;

	/**
	 * @brief 입력 서브시스템.
	 */
	TUK::InputSubsystem* inputSubsystem = nullptr;

	/**
	 * @brief 에셋 서브시스템.
	 */
	TUK::AssetSubsystem* assetSubsystem = nullptr;
};
