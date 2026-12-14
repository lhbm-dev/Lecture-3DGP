/**
 * @file
 * @brief 임포터가 소유 에셋 서브시스템에 접근할 수 있는 공통 기반 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Assert.hpp"
#include "../Core/Types.hpp"

#include "Asset.hpp"

namespace TUK
{
	class AssetSubsystem;

	template <std::derived_from<Asset> TAsset = Asset>
	class AssetImporter;

	/**
	 * @class AssetImporter<Asset>
	 * @brief 임포터가 소유 에셋 서브시스템에 접근할 수 있는 공통 기반 기능을 제공합니다.
	 */
	template <>
	class AssetImporter<Asset>
	{
	public:
		/**
		 * @brief 지정한 에셋 서브시스템과 연결된 임포터를 생성합니다.
		 * @param[in] subsystem 에셋을 가져오는 작업을 관리할 서브시스템
		 */
		explicit AssetImporter(AssetSubsystem* subsystem) noexcept;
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
		 * @brief 지정한 경로의 파일에서 에셋을 읽어 구성합니다.
		 * @param[in] path 불러올 에셋 파일 경로
		 * @return 지정한 파일에서 읽어 구성한 에셋, 실패하면 오류 메시지
		 */
		[[nodiscard]] virtual std::expected<std::unique_ptr<TAsset>, std::string> Import(
			const std::filesystem::path& path) const = 0;
	};

	inline AssetImporter<Asset>::AssetImporter(AssetSubsystem* subsystem) noexcept
		: owner(subsystem)
	{
		ASSERT_FMT(subsystem, "에셋 임포터 소유자가 nullptr입니다.");
	}

	inline AssetSubsystem* AssetImporter<Asset>::GetOwner() const noexcept
	{
		ASSERT_FMT(owner, "에셋 임포터 소유자가 nullptr입니다.");
		return owner;
	}
}
