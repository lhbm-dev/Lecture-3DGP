#include "Precompiled.hpp"
#include "MyEngine.hpp"

#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

SystemStatus MyEngine::Startup(SystemContext& systemContext)
{
	if (!AddPlugin<PlatformPlugin>(systemContext))
	{
		return SystemStatus::FAILURE;
	}

	if (!AddPlugin<RenderPlugin>(systemContext))
	{
		return SystemStatus::FAILURE;
	}

	return Engine::Startup(systemContext);
}
