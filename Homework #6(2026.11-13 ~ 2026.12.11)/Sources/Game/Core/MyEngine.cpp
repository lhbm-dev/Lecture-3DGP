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
