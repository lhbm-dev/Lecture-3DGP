/**
 * @file
 * @brief 형식별 에셋 로더 등록과 에셋 생성·로드를 관리하는 `AssetSubsystem` 클래스를 선언합니다.
 */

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
	 * @brief 에셋 형식별 로더를 등록하고 로드·생성된 에셋을 소유·관리합니다.
	 */
	class AssetSubsystem : public AppSubsystem
	{
		friend class System;

	public:
		AssetSubsystem() noexcept;

		/**
		 * @brief 지정한 에셋 로더를 생성해 등록합니다.
		 * @tparam TAssetLoader 등록할 에셋 로더 형식
		 * @tparam TArgs 로더 생성자에 전달할 인자 형식 목록
		 * @param[in,out] args 로더 생성자에 전달할 인자 목록
		 */
		template <std::derived_from<AssetLoader> TAssetLoader, class... TArgs>
		void AddLoader(TArgs&&... args);

		/**
		 * @brief 등록된 로더를 사용해 지정한 파일 경로에서 에셋을 읽습니다.
		 * @tparam TAsset 읽어들일 에셋 형식
		 * @param[in] path 읽을 에셋 파일 경로
		 * @return 서브시스템이 소유하는 에셋의 비소유 포인터
		 * @retval nullptr 등록된 로더가 없거나 에셋 읽기 또는 형 변환에 실패한 경우
		 */
		template <std::derived_from<Asset> TAsset>
		TAsset* LoadAsset(const std::filesystem::path& path);

		/**
		 * @brief 지정한 형식의 에셋 인스턴스를 직접 생성해 등록합니다.
		 * @tparam TAsset 생성할 에셋 형식
		 * @tparam TArgs 에셋 생성자에 전달할 인자 형식 목록
		 * @param[in,out] args 에셋 생성자에 전달할 인자 목록
		 * @return 서브시스템이 소유하는 새 에셋의 비소유 포인터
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
		 * @brief 등록된 에셋 로더 목록.
		 */
		AssetLoaderList assetLoaders;

		/**
		 * @brief 에셋 형식별로 로더를 찾기 위한 매핑 테이블.
		 */
		AssetLoaderDict assetLoadersByType;

		/**
		 * @brief 서브시스템이 소유하는 에셋 목록.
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
