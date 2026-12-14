/**
 * @file
 * @brief 게임 코드용 공용 에셋 서브시스템 접근 래퍼 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Assets.hpp"

using namespace TUK;

namespace
{
	/**
	 * @brief 게임 리소스를 조회할 때 사용하는 에셋 서브시스템.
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
