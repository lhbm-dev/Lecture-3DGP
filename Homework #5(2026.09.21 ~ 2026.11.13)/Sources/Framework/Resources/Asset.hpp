#pragma once

#include "../Core/Common.hpp"

namespace TUK
{
	/**
	 * @class Asset
	 * @brief 로드된 에셋의 원본 경로와 이름을 보관합니다.
	 */
	class Asset
	{
	public:
		/**
		 * @brief `Asset` 인스턴스의 상태를 주어진 값으로 초기화합니다.
		 * @param path 경로
		 */
		explicit Asset(std::filesystem::path path) noexcept;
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
		 * @brief 경로를 반환합니다.
		 * @return 경로 참조
		 */
		[[nodiscard]] const std::filesystem::path& GetPath() const noexcept;

	private:
		/**
		 * @brief 해당 에셋의 이름.
		 */
		std::string name;

		/**
		 * @brief 경로.
		 */
		std::filesystem::path path;
	};

	inline Asset::Asset(std::filesystem::path path) noexcept
		: name(path.stem().string())
		, path(std::move(path))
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
