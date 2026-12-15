/**
 * @file
 * @brief 에셋 임포터 등록과 경로별 로드 캐시를 관리하는 서브시스템을 선언합니다.
 */

#pragma once

#include "../Core/AppSubsystem.hpp"
#include "../Core/Common.hpp"

#include "Asset.hpp"
#include "AssetImporter.hpp"

namespace TUK
{
	class MaterialAsset;
	class Scene;

	/**
	 * @class AssetSubsystem
	 * @brief 타입별 임포터와 경로별 로드 캐시를 관리합니다.
	 */
	class AssetSubsystem : public AppSubsystem
	{
	public:
		AssetSubsystem() noexcept;

		/**
		 * @brief 지정한 타입의 에셋 임포터를 생성해 등록합니다.
		 * @tparam TAssetImporter 등록할 에셋 임포터 타입
		 * @tparam TArgs 임포터 생성자에 전달할 추가 인자 타입 목록
		 * @param[in] args 임포터 생성자에 전달할 추가 인자 목록
		 */
		template <std::derived_from<AssetImporter<>> TAssetImporter, class... TArgs>
		void AddImporter(TArgs&&... args);

		/**
		 * @brief 정규화한 경로의 캐시를 재사용하거나 타입에 맞는 임포터로 에셋을 읽습니다.
		 * @tparam TAsset 로드하거나 조회할 에셋 타입
		 * @param[in] path 로드하거나 조회할 에셋 파일 경로
		 * @return 에셋 서브시스템이 관리하는 에셋을 가리키는 비소유 포인터
		 * @retval nullptr 등록된 처리기가 없거나 요청한 에셋을 로드할 수 없는 경우
		 */
		template <std::derived_from<Asset> TAsset>
		[[nodiscard]] const TAsset* LoadAsset(const std::filesystem::path& path);

		/**
		 * @brief 지정한 경로의 에셋을 캐시에서 찾아 언로드합니다.
		 * @param[in] path 언로드할 에셋 파일 경로
		 */
		void UnloadAsset(const std::filesystem::path& path);

		/**
		 * @brief 모든 에셋을 언로드합니다.
		 */
		void UnloadAllAssets() noexcept;

		/**
		 * @brief 장면에 진입할 때 호출되는 이벤트에 대응합니다.
		 * @param[in] scene 진입한 장면
		 */
		void OnSceneEntered(const Scene* scene);

		/**
		 * @brief 장면 퇴장을 알리는 이벤트에 대응합니다.
		 * @param[in] scene 퇴장한 장면
		 */
		void OnSceneExited(const Scene* scene);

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
		 * @brief 로드된 에셋을 반환합니다.
		 * @tparam TAsset 로드하거나 조회할 에셋 타입
		 * @param[in] path 조회할 에셋 파일 경로
		 * @return 로드된 에셋 포인터
		 * @retval nullptr 요청한 경로에 일치하는 로드된 에셋이 없는 경우
		 */
		template <std::derived_from<Asset> TAsset>
		[[nodiscard]] const TAsset* GetLoadedAsset(const std::filesystem::path& path) const noexcept;

		/**
		 * @brief 소유 중인 에셋 임포터 목록 타입을 정의합니다.
		 */
		using AssetImporterList = std::vector<std::unique_ptr<AssetImporter<>>>;

		/**
		 * @brief 에셋 타입별 임포터 조회 맵 타입을 정의합니다.
		 */
		using AssetImporterDict = std::unordered_map<std::type_index, AssetImporter<>*>;

		/**
		 * @brief 소유 중인 에셋 목록 타입을 정의합니다.
		 */
		using AssetList = std::vector<std::unique_ptr<Asset>>;

		/**
		 * @brief 경로별 에셋 조회 맵 타입을 정의합니다.
		 */
		using AssetDict = std::unordered_map<std::filesystem::path, const Asset*>;

		/**
		 * @brief 소유 중인 에셋 임포터 목록.
		 */
		AssetImporterList assetImporters;

		/**
		 * @brief 에셋 타입을 키로 임포터를 찾는 매핑 테이블.
		 */
		AssetImporterDict assetImportersByType;

		/**
		 * @brief 소유 중인 에셋 목록.
		 */
		AssetList assets;

		/**
		 * @brief 정규화된 경로를 키로 로드된 에셋을 찾는 매핑 테이블.
		 */
		AssetDict assetsByPath;
	};

	inline AssetSubsystem::AssetSubsystem() noexcept
		: AppSubsystem(10)
	{
	}

	template <std::derived_from<AssetImporter<>> TAssetImporter, class... TArgs>
	void AssetSubsystem::AddImporter(TArgs&&... args)
	{
		const auto getAssetType = []<class TImporter, std::derived_from<Asset> TAsset>(
									  std::expected<std::unique_ptr<TAsset>, std::string> (TImporter::*)(
										  const std::filesystem::path&) const) noexcept
		{
			return std::type_index(typeid(TAsset));
		};

		const std::type_index assetType = getAssetType(&TAssetImporter::Import);
		if (assetImportersByType.contains(assetType))
		{
			return;
		}

		auto             importer = std::make_unique<TAssetImporter>(this, std::forward<TArgs>(args)...);
		AssetImporter<>* pointer = importer.get();
		assetImporters.emplace_back(std::move(importer));
		assetImportersByType.emplace(assetType, pointer);
	}

	template <std::derived_from<Asset> TAsset>
	const TAsset* AssetSubsystem::GetLoadedAsset(const std::filesystem::path& path) const noexcept
	{
		const auto cached = assetsByPath.find(path.lexically_normal());
		if (cached == assetsByPath.end())
		{
			return nullptr;
		}

		return dynamic_cast<const TAsset*>(cached->second);
	}

	template <std::derived_from<Asset> TAsset>
	const TAsset* AssetSubsystem::LoadAsset(const std::filesystem::path& path)
	{
		const std::filesystem::path normalizedPath = path.lexically_normal();
		if (const auto cached = assetsByPath.find(normalizedPath); cached != assetsByPath.end())
		{
			return dynamic_cast<const TAsset*>(cached->second);
		}

		const auto assetImporter = assetImportersByType.find(std::type_index(typeid(TAsset)));
		if (assetImporter == assetImportersByType.end())
		{
			return nullptr;
		}

		const auto* importer = static_cast<const AssetImporter<TAsset>*>(assetImporter->second);
		auto        asset = importer->Import(normalizedPath);
		if (!asset)
		{
			LOG_ERROR("에셋 로드에 실패했습니다: {}: {}", normalizedPath.generic_string(), asset.error());
			return nullptr;
		}

		const TAsset* result = asset->get();
		if (!result)
		{
			return nullptr;
		}

		assets.emplace_back(std::move(*asset));
		assetsByPath.emplace(normalizedPath, result);
		LOG_TRACE("에셋을 로드했습니다: {}", normalizedPath.generic_string());
		return result;
	}
}
