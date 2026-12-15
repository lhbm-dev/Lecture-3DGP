/**
 * @file
 * @brief 리소스 요청 경로를 해석하기 위한 도우미 함수를 선언합니다.
 */

#pragma once

namespace TUK
{
	/**
	 * @brief 리소스 파일 경로에서 지정한 분류 디렉터리 바로 위의 루트 디렉터리를 찾습니다.
	 * @param[in] resourcePath 탐색을 시작할 리소스 파일 경로
	 * @param[in] category 상위 루트를 구분할 분류 디렉터리 이름
	 * @return 찾은 리소스 루트 디렉터리 경로, 찾지 못하면 오류 문자열
	 */
	[[nodiscard]] inline std::expected<std::filesystem::path, std::string> FindResourceRootByCategory(
		const std::filesystem::path& resourcePath,
		const std::filesystem::path& category);

	/**
	 * @brief 루트 디렉터리 기준의 상대 리소스 경로를 검증하고 정규화된 전체 경로로 결합합니다.
	 * @param[in] root 리소스 기준 루트 디렉터리 경로
	 * @param[in] relativePath 루트 기준 상대 경로 문자열
	 * @return 정규화된 전체 리소스 경로, 루트를 벗어나거나 유효하지 않으면 오류 문자열
	 */
	[[nodiscard]] inline std::expected<std::filesystem::path, std::string> ResolveResourcePath(
		const std::filesystem::path& root,
		const std::string&           relativePath);

	inline std::expected<std::filesystem::path, std::string> FindResourceRootByCategory(
		const std::filesystem::path& resourcePath,
		const std::filesystem::path& category)
	{
		for (auto directory = resourcePath.parent_path(); !directory.empty(); directory = directory.parent_path())
		{
			if (directory.filename() == category)
			{
				return directory.parent_path();
			}

			if (directory == directory.parent_path())
			{
				break;
			}
		}

		return std::unexpected("리소스 분류 디렉터리를 찾을 수 없습니다: " + resourcePath.generic_string());
	}

	inline std::expected<std::filesystem::path, std::string> ResolveResourcePath(
		const std::filesystem::path& root,
		const std::string&           relativePath)
	{
		if (relativePath.empty() || relativePath.find('\0') != std::string::npos)
		{
			return std::unexpected("리소스 참조 경로가 비어 있거나 유효하지 않습니다.");
		}

		auto path = std::filesystem::path(std::u8string(relativePath.begin(), relativePath.end())).lexically_normal();
		if (root.filename() == "Resources" && !path.empty() && *path.begin() == "Resources")
		{
			path = path.lexically_relative("Resources");
		}

		if (path.empty() || path.has_root_path() || *path.begin() == "..")
		{
			return std::unexpected("리소스 참조 경로는 루트 디렉터리 내부여야 합니다: " + relativePath);
		}

		return (root / path).lexically_normal();
	}
}
