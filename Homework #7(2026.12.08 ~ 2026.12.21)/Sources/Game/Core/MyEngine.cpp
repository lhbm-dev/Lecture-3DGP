/**
 * @file
 * @brief 6차 과제 실행에 필요한 플랫폼 및 렌더링 플러그인 구성 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "MyEngine.hpp"

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

SystemStatus MyEngine::Startup(SystemContext& context)
{
	if (!AddPlugin<PlatformPlugin>(context))
	{
		return SystemStatus::FAILURE;
	}

	if (!AddPlugin<RenderPlugin>(context))
	{
		return SystemStatus::FAILURE;
	}

	return Engine::Startup(context);
}
