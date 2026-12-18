/**
 * @file
 * @brief 타입별 에셋 임포터 등록과 경로별 로드 캐시 관리 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "AssetSubsystem.hpp"

#include "../Core/Logger.hpp"

namespace TUK
{
	void AssetSubsystem::UnloadAsset(const std::filesystem::path& path)
	{
		const std::filesystem::path normalizedPath = path.lexically_normal();
		const auto                  cached = assetByPath.find(normalizedPath);
		if (cached == assetByPath.end())
		{
			return;
		}

		const Asset* target = cached->second;
		assetByPath.erase(cached);
		std::erase_if(
			assets,
			[target](const std::unique_ptr<Asset>& asset)
			{
				return asset.get() == target;
			});

		LOG_TRACE("에셋을 해제했습니다: {}", normalizedPath.generic_string());
	}

	void AssetSubsystem::UnloadAllAsset() noexcept
	{
		for (const auto& [path, asset] : assetByPath)
		{
			LOG_TRACE("에셋을 해제했습니다: {}", path.generic_string());
		}

		assetByPath.clear();
		assets.clear();
	}

	void AssetSubsystem::OnWorldEntered([[maybe_unused]] const WorldBase* world)
	{
	}

	void AssetSubsystem::OnWorldExited([[maybe_unused]] const WorldBase* world)
	{
		UnloadAllAsset();
	}

	SystemStatus AssetSubsystem::OnStartup([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus AssetSubsystem::OnEarlyUpdate([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus AssetSubsystem::OnFixedUpdate([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus AssetSubsystem::OnUpdate([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	SystemStatus AssetSubsystem::OnLateUpdate([[maybe_unused]] SystemContext& context)
	{
		return SystemStatus::CONTINUE;
	}

	void AssetSubsystem::OnShutdown([[maybe_unused]] SystemContext& context)
	{
		UnloadAllAsset();
		assetImportersByType.clear();
		assetImporters.clear();
	}
}
