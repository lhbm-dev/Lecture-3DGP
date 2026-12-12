#pragma once

#include <concepts>
#include <expected>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../Core/AppSubsystem.hpp"

#include "Asset.hpp"
#include "AssetLoader.hpp"

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class AssetSubsystem
	 * @brief 타입별 임포터와 경로별 로드 캐시를 관리합니다.
	 */
	class AssetSubsystem : public AppSubsystem
	{
		friend class System;

	public:
		AssetSubsystem() noexcept;

		/**
		 * @brief `Loader`를 추가합니다.
		 * @tparam TAssetLoader 에셋 로더에 사용할 타입
		 * @tparam TArgs 호출에 전달할 인자의 타입 목록
		 * @param args 호출 대상에 전달할 인자 목록
		 */
		template <std::derived_from<AssetLoader> TAssetLoader, class... TArgs>
		void AddLoader(TArgs&&... args);

		/**
		 * @brief 등록된 로더로 요청 타입의 에셋을 읽습니다.
		 * @tparam TAsset 로드하거나 조회할 에셋 타입
		 * @param[in] path 경로
		 * @return 에셋 서브시스템이 관리하는 에셋을 가리키는 비소유 포인터
		 * @retval 널 포인터 등록된 처리기가 없거나 요청한 에셋을 로드할 수 없는 경우
		 */
		template <std::derived_from<Asset> TAsset>
		TAsset* LoadAsset(const std::filesystem::path& path);

		/**
		 * @brief 에셋을 생성합니다.
		 * @tparam TAsset 로드하거나 조회할 에셋 타입
		 * @tparam TArgs 호출에 전달할 인자의 타입 목록
		 * @param args 호출 대상에 전달할 인자 목록
		 * @return 처리 결과가 가리키는 대상의 포인터
		 */
		template <std::derived_from<Asset> TAsset, class... TArgs>
		TAsset* CreateAsset(TArgs&&... args);

	protected:
		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @return 계속 진행 상태
		 */
		SystemStatus OnStartup() override;

		/**
		 * @brief 앱의 프레임 갱신이 시작될 때 호출됩니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnEarlyUpdate() override;

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnFixedUpdate() override;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnUpdate() override;

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnLateUpdate() override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 */
		void OnShutdown() override;

	private:
		/**
		 * @brief 소유 중인 에셋 로더 목록 타입을 정의합니다.
		 */
		using AssetLoaderList = std::vector<std::unique_ptr<AssetLoader>>;

		/**
		 * @brief 에셋 타입별 로더 조회 맵 타입을 정의합니다.
		 */
		using AssetLoaderDict = std::unordered_map<std::type_index, AssetLoader*>;

		/**
		 * @brief 소유 중인 에셋 목록 타입을 정의합니다.
		 */
		using AssetList = std::vector<std::unique_ptr<Asset>>;

		/**
		 * @brief 경로별 에셋 조회 맵 타입을 정의합니다.
		 */
		using AssetDict = std::unordered_map<std::filesystem::path, AssetList>;

		/**
		 * @brief 에셋 로더.
		 */
		AssetLoaderList assetLoaders;

		/**
		 * @brief 에셋 로더 by 유형.
		 */
		AssetLoaderDict assetLoadersByType;

		/**
		 * @brief 에셋 목록.
		 */
		AssetList assets;
	};

	inline AssetSubsystem::AssetSubsystem() noexcept
		: AppSubsystem(10) // 할 일: 이거 적당한 값 찾기
	{
	}

	template <std::derived_from<AssetLoader> TAssetLoader, class... TArgs>
	void AssetSubsystem::AddLoader(TArgs&&... args)
	{
		/**
		 * @brief 로더가 다루는 대상 에셋 타입을 정의합니다.
		 */
		using TAsset = typename TAssetLoader::AssetType;
		static_assert(std::derived_from<TAsset, Asset>);

		const std::type_index assetType(typeid(TAsset));
		if (assetLoadersByType.contains(assetType))
		{
			return;
		}

		auto         loader = std::make_unique<TAssetLoader>(std::forward<TArgs>(args)...);
		AssetLoader* pointer = loader.get();
		assetLoaders.emplace_back(std::move(loader));
		assetLoadersByType.emplace(assetType, pointer);
	}

	template <std::derived_from<Asset> TAsset>
	TAsset* AssetSubsystem::LoadAsset(const std::filesystem::path& path)
	{
		const auto assetLoader = assetLoadersByType.find(std::type_index(typeid(TAsset)));
		if (assetLoader == assetLoadersByType.end())
		{
			return nullptr;
		}

		auto asset = assetLoader->second->Load(path);
		if (!asset)
		{
			std::cerr << "Asset load failed: " << path.generic_string() << ": " << asset.error() << std::endl;
			return nullptr;
		}

		auto* result = dynamic_cast<TAsset*>(asset->get());
		if (!result)
		{
			return nullptr;
		}

		assets.emplace_back(std::move(*asset));
		return result;
	}
	template <std::derived_from<Asset> TAsset, class... TArgs>
	TAsset* AssetSubsystem::CreateAsset(TArgs&&... args)
	{
		auto    asset = std::make_unique<TAsset>(std::forward<TArgs>(args)...);
		TAsset* result = asset.get();
		assets.emplace_back(std::move(asset));
		return result;
	}
}
