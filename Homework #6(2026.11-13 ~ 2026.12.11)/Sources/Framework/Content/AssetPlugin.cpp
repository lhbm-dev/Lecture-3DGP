/**
 * @file
 * @brief 에셋 서브시스템과 표준 임포터 등록 및 월드 생명주기 이벤트 연결 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "AssetPlugin.hpp"

#include "../Core/App.hpp"
#include "../Core/Logger.hpp"
#include "../Core/SystemContext.hpp"

#include "../Graphics/RenderSubsystem.hpp"

#include "../Actors/WorldSubsystem.hpp"

#include "AnimationClipImporter.hpp"
#include "AssetSubsystem.hpp"
#include "BitmapFontAssetImporter.hpp"
#include "CubemapAssetImporter.hpp"
#include "MaterialAssetImporter.hpp"
#include "MeshAssetImporter.hpp"
#include "ModelAssetImporter.hpp"
#include "ShaderAssetImporter.hpp"
#include "TerrainAssetImporter.hpp"
#include "TextureAssetImporter.hpp"

namespace TUK
{
	SystemStatus AssetPlugin::OnInstall(SystemContext& context)
	{
		AssetSubsystem* assetSubsystem = context.GetApp().AddSubsystem<AssetSubsystem>();
		if (!assetSubsystem)
		{
			LOG_ERROR("에셋 서브시스템을 추가하지 못했습니다.");
			return SystemStatus::FAILURE;
		}

		assetSubsystem->AddImporter<ModelAssetImporter>();
		assetSubsystem->AddImporter<ShaderAssetImporter>();
		assetSubsystem->AddImporter<BitmapFontAssetImporter>();
		assetSubsystem->AddImporter<AnimationClipImporter>();

		if (RenderSubsystem* renderSubsystem = context.GetEngineSubsystem<RenderSubsystem>())
		{
			const GPUDevice& device = renderSubsystem->GetGPUDevice();
			assetSubsystem->AddImporter<MaterialAssetImporter>(device);
			assetSubsystem->AddImporter<MeshAssetImporter>(device);
			assetSubsystem->AddImporter<TextureAssetImporter>(device);
			assetSubsystem->AddImporter<CubemapAssetImporter>(device);
			assetSubsystem->AddImporter<TerrainAssetImporter>(device);
		}

		if (WorldSubsystem* worldSubsystem = context.FindAppSubsystemByType<WorldSubsystem>())
		{
			enterWorldListenerId = worldSubsystem->OnWorldEnterCompleted().AddListener(
				std::bind_front(&AssetSubsystem::OnWorldEntered, assetSubsystem));
			exitWorldListenerId = worldSubsystem->OnWorldExitCompleted().AddListener(
				[worldSubsystem, assetSubsystem](const WorldBase* world)
				{
					// 유지된 컴포넌트는 다음 월드에서도 이전에 로드한 에셋을 참조합니다.
					if (!worldSubsystem->IsTransferringPersistentActors())
					{
						assetSubsystem->OnWorldExited(world);
					}
				});
		}

		return SystemStatus::CONTINUE;
	}

	void AssetPlugin::OnUninstall(SystemContext& context)
	{
		if (WorldSubsystem* worldSubsystem = context.FindAppSubsystemByType<WorldSubsystem>())
		{
			if (enterWorldListenerId != 0)
			{
				worldSubsystem->OnWorldEnterCompleted().RemoveListener(enterWorldListenerId);
			}

			if (exitWorldListenerId != 0)
			{
				worldSubsystem->OnWorldExitCompleted().RemoveListener(exitWorldListenerId);
			}
		}

		enterWorldListenerId = 0;
		exitWorldListenerId = 0;
	}
}
