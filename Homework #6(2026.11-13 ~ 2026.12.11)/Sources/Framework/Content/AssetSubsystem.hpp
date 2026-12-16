/**
 * @file
 * @brief 타입별 에셋 임포터 등록과 경로별 로드 캐시 관리 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/AppSubsystem.hpp"
#include "../Core/Logger.hpp"
#include "../Core/Types.hpp"

#include "Asset.hpp"
#include "AssetImporter.hpp"

namespace TUK
{
	class MaterialAsset;
	class WorldBase;

	/**
	 * @class AssetSubsystem
	 * @brief 타입별 에셋 임포터 등록과 경로별 로드 캐시 관리 기능을 제공합니다.
	 */
	class AssetSubsystem : public AppSubsystem
	{
	public:
		AssetSubsystem() noexcept;

		/**
		 * @brief 지정한 타입의 에셋 임포터를 등록합니다.
		 * @tparam TAssetImporter 등록할 에셋 임포터 타입
		 * @tparam TArgs 임포터 생성자에 전달할 인자 타입 목록
		 * @param[in] args 임포터 생성자에 전달할 인자 목록
		 */
		template <std::derived_from<AssetImporter<>> TAssetImporter, class... TArgs>
		void AddImporter(TArgs&&... args);

		/**
		 * @brief 정규화한 경로로 로드된 에셋을 재사용하거나 타입에 맞는 임포터로 읽습니다.
		 * @tparam TAsset 요청하는 에셋 타입
		 * @param[in] path 캐시에서 찾거나 새로 읽을 에셋의 파일 경로
		 * @return 요청한 경로와 형식의 에셋
		 * @retval nullptr 타입이 일치하지 않거나 로드할 수 없는 경우
		 */
		template <std::derived_from<Asset> TAsset>
		[[nodiscard]] const TAsset* LoadAsset(const std::filesystem::path& path);

		/**
		 * @brief 경로에 대응하는 에셋을 캐시에서 제거합니다.
		 * @param[in] path 해제할 에셋 경로
		 * @warning 캐시에서 반환했던 해당 에셋 포인터는 해제 뒤 사용할 수 없습니다.
		 */
		void UnloadAsset(const std::filesystem::path& path);

		/**
		 * @brief 캐시에 로드된 모든 에셋을 해제합니다.
		 */
		void UnloadAllAsset() noexcept;

		/**
		 * @brief 새 월드에 진입했을 때 호출됩니다.
		 * @param[in] world 새로 진입한 월드
		 */
		void OnWorldEntered(const WorldBase* world);

		/**
		 * @brief 현재 월드에서 퇴장했을 때 호출됩니다.
		 * @param[in] world 진입을 끝내고 벗어난 월드
		 */
		void OnWorldExited(const WorldBase* world);

		/**
		 * @brief 해당 서브시스템을 초기화할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 계속 진행 상태
		 */
		SystemStatus OnStartup([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 앱의 프레임 갱신이 시작될 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnEarlyUpdate([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 고정 시간 간격의 갱신 단계마다 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnFixedUpdate([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnUpdate([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 * @return 해당 실행 단계의 처리가 끝난 뒤의 시스템 실행 상태
		 */
		SystemStatus OnLateUpdate([[maybe_unused]] SystemContext& context) override;

		/**
		 * @brief 해당 서브시스템을 종료할 때 호출됩니다.
		 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
		 */
		void OnShutdown([[maybe_unused]] SystemContext& context) override;

	private:
		/**
		 * @brief 지정한 경로에 이미 로드된 에셋을 조회합니다.
		 * @tparam TAsset 로드하거나 조회할 에셋 타입
		 * @param[in] path 이미 로드된 에셋을 찾을 파일 경로
		 * @return 해당 경로와 형식이 일치하는 에셋
		 * @retval nullptr 요청 조건에 맞는 유효한 결과가 없는 경우
		 */
		template <std::derived_from<Asset> TAsset>
		[[nodiscard]] const TAsset* FindLoadedAssetByPath(const std::filesystem::path& path) const noexcept;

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
		 * @brief 해당 서브시스템에 등록된 에셋 임포터 목록.
		 */
		AssetImporterList assetImporters;

		/**
		 * @brief 에셋 유형별로 등록된 임포터를 찾는 색인.
		 */
		AssetImporterDict assetImportersByType;

		/**
		 * @brief 해당 서브시스템에서 로드한 에셋 목록.
		 */
		AssetList assets;

		/**
		 * @brief 정규화한 경로로 로드된 에셋을 찾는 색인.
		 */
		AssetDict assetByPath;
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
	const TAsset* AssetSubsystem::FindLoadedAssetByPath(const std::filesystem::path& path) const noexcept
	{
		const auto cached = assetByPath.find(path.lexically_normal());
		if (cached == assetByPath.end())
		{
			return nullptr;
		}

		return dynamic_cast<const TAsset*>(cached->second);
	}

	template <std::derived_from<Asset> TAsset>
	const TAsset* AssetSubsystem::LoadAsset(const std::filesystem::path& path)
	{
		const std::filesystem::path normalizedPath = path.lexically_normal();
		if (const auto cached = assetByPath.find(normalizedPath); cached != assetByPath.end())
		{
			return dynamic_cast<const TAsset*>(cached->second);
		}

		const auto assetImporter = assetImportersByType.find(std::type_index(typeid(TAsset)));
		if (assetImporter == assetImportersByType.end())
		{
			return nullptr;
		}

		const auto* importer = static_cast<const AssetImporter<TAsset>*>(assetImporter->second);
		auto        importResult = importer->Import(normalizedPath);
		if (!importResult)
		{
			LOG_ERROR("에셋 로드에 실패했습니다: {}: {}", normalizedPath.generic_string(), importResult.error());
			return nullptr;
		}

		const TAsset* result = importResult->get();
		if (!result)
		{
			return nullptr;
		}

		assets.emplace_back(std::move(*importResult));
		assetByPath.emplace(normalizedPath, result);
		LOG_TRACE("에셋을 로드했습니다: {}", normalizedPath.generic_string());
		return result;
	}
}
