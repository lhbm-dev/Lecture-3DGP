#include "Precompiled.hpp"
#include "Assets.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 게임 리소스를 조회할 때 사용하는 애셋 서브시스템.
	 */
	AssetSubsystem* assetSubsystem = nullptr;
}

namespace Assets
{
	void Initialize(AssetSubsystem* subsystem) noexcept
	{
		assetSubsystem = subsystem;
	}

	void Release() noexcept
	{
		assetSubsystem = nullptr;
	}

	AssetSubsystem* GetSubsystem() noexcept
	{
		return assetSubsystem;
	}

	void UnloadAsset(const std::filesystem::path& path)
	{
		if (assetSubsystem)
		{
			assetSubsystem->UnloadAsset(path);
		}
	}

	void UnloadAllAssets() noexcept
	{
		if (assetSubsystem)
		{
			assetSubsystem->UnloadAllAssets();
		}
	}
}
