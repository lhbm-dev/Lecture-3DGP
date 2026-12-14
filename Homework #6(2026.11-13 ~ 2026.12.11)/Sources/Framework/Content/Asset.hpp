/**
 * @file
 * @brief 로드된 에셋의 원본 경로와 이름 보관 및 조회 인터페이스를 선언합니다.
 */

#pragma once

#include "../Core/Types.hpp"

namespace TUK
{
	/**
	 * @class Asset
	 * @brief 로드된 에셋의 원본 경로와 이름 보관 및 조회 기능을 제공합니다.
	 */
	class Asset
	{
	public:
		/**
		 * @brief 지정한 원본 파일 경로로 해당 에셋을 생성합니다.
		 * @param[in] sourcePath 에셋의 원본 파일 경로
		 */
		explicit Asset(std::filesystem::path sourcePath) noexcept;
		virtual ~Asset() noexcept = default;

		Asset(const Asset&) = delete;
		Asset& operator=(const Asset&) = delete;

		Asset(Asset&&) = delete;
		Asset& operator=(Asset&&) = delete;

		/**
		 * @brief 해당 에셋의 이름을 반환합니다.
		 * @return 해당 에셋의 이름을 가리키는 문자열 뷰
		 */
		[[nodiscard]] std::string_view GetName() const noexcept;

		/**
		 * @brief 해당 에셋의 원본 파일 경로를 반환합니다.
		 * @return 해당 에셋의 원본 파일 경로
		 */
		[[nodiscard]] const std::filesystem::path& GetPath() const noexcept;

	private:
		/**
		 * @brief 해당 에셋의 이름.
		 */
		std::string name;

		/**
		 * @brief 해당 에셋의 원본 파일 경로.
		 */
		std::filesystem::path path;
	};

	inline Asset::Asset(std::filesystem::path sourcePath) noexcept
		: name(sourcePath.stem().string())
		, path(std::move(sourcePath))
	{
	}

	inline std::string_view Asset::GetName() const noexcept
	{
		return name;
	}

	inline const std::filesystem::path& Asset::GetPath() const noexcept
	{
		return path;
	}
}
