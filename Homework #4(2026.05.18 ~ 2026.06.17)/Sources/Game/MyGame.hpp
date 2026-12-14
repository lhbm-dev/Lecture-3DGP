/**
 * @file
 * @brief 과제 게임 앱 서브시스템과 스테이지를 구성하는 `MyGame` 클래스를 선언합니다.
 */

#pragma once

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"
#include "Framework/Entities.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Resources.hpp"

/**
 * @class MyGame
 * @brief 프로그램 시작 시 게임 시스템과 첫 화면을 구성합니다.
 */
class MyGame : public TUK::App
{
	using App::App;

public:
	/**
	 * @brief 해당 게임을 초기화합니다.
	 * @return 게임 실행에 필요한 구성을 마쳤는지 나타내는 시작 상태
	 */
	TUK::SystemStatus Startup() override;

private:
	/**
	 * @brief 디스플레이 서브시스템.
	 */
	TUK::DisplaySubsystem* displaySubsystem{ nullptr };

	/**
	 * @brief 렌더링 서브시스템.
	 */
	TUK::RenderSubsystem* renderSubsystem{ nullptr };

	/**
	 * @brief 월드 서브시스템.
	 */
	TUK::WorldSubsystem* worldSubsystem{ nullptr };

	/**
	 * @brief 입력 서브시스템.
	 */
	TUK::InputSubsystem* inputSubsystem{ nullptr };

	/**
	 * @brief 에셋 서브시스템.
	 */
	TUK::AssetSubsystem* assetSubsystem{ nullptr };
};
