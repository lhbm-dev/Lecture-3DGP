/**
 * @file
 * @brief `AssetSubsystem`의 생명주기 콜백과 등록 에셋 정리 기능을 정의합니다.
 */

#include "Precompiled.hpp"

#include "AssetSubsystem.hpp"

namespace TUK
{
	SystemStatus AssetSubsystem::OnStartup()
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus AssetSubsystem::OnEarlyUpdate()
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus AssetSubsystem::OnFixedUpdate()
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus AssetSubsystem::OnUpdate()
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus AssetSubsystem::OnLateUpdate()
	{
		return SystemStatus::CONTINUE;
	}

	void AssetSubsystem::OnShutdown()
	{
		assets.clear();
		assetLoadersByType.clear();
		assetLoaders.clear();
	}
}
