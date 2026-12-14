/**
 * @file
 * @brief 에셋 타입별 파일 읽기 계약과 기반 임포터 템플릿을 선언합니다.
 */

#pragma once

#include "../Core/Common.hpp"

#include "Asset.hpp"

namespace TUK
{
	class AssetSubsystem;

	template <std::derived_from<Asset> TAsset = Asset>
	class AssetImporter;

	/**
	 * @class AssetImporter<Asset>
	 * @brief 에셋 타입별 파일 읽기 계약과 소유 서브시스템 접근을 제공합니다.
	 */
	template <>
	class AssetImporter<Asset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템과 연결된 임포터를 초기화합니다.
		 * @param[in,out] owner 임포터를 관리하는 에셋 서브시스템
		 */
		explicit AssetImporter(AssetSubsystem* owner) noexcept;
		virtual ~AssetImporter() noexcept = default;

		AssetImporter(const AssetImporter&) noexcept = delete;
		AssetImporter& operator=(const AssetImporter&) noexcept = delete;

		AssetImporter(AssetImporter&&) noexcept = delete;
		AssetImporter& operator=(AssetImporter&&) noexcept = delete;

		/**
		 * @brief 해당 임포터에 연결된 에셋 서브시스템을 반환합니다.
		 * @return 해당 임포터를 등록한 에셋 서브시스템
		 */
		[[nodiscard]] AssetSubsystem* GetOwner() const noexcept;

	private:
		/**
		 * @brief 해당 임포터의 에셋 읽기 작업을 관리하는 서브시스템.
		 */
		AssetSubsystem* owner = nullptr;
	};

	/**
	 * @class AssetImporter
	 * @brief 에셋 타입별 파일 읽기 계약과 소유 서브시스템 접근을 제공합니다.
	 */
	template <std::derived_from<Asset> TAsset>
	class AssetImporter : public AssetImporter<>
	{
	public:
		using AssetImporter<>::AssetImporter;

		/**
		 * @brief 지정한 경로의 파일을 읽어 에셋을 생성합니다.
		 * @param[in] path 읽어올 에셋 파일 경로
		 * @return 생성된 에셋, 실패 시 오류 문자열
		 */
		[[nodiscard]] virtual std::expected<std::unique_ptr<TAsset>, std::string> Import(
			const std::filesystem::path& path) const = 0;
	};

	inline AssetImporter<Asset>::AssetImporter(AssetSubsystem* owner) noexcept
		: owner(owner)
	{
		ASSERT_FMT(owner, "에셋 임포터 소유자가 nullptr입니다.");
	}

	inline AssetSubsystem* AssetImporter<Asset>::GetOwner() const noexcept
	{
		return owner;
	}
}
