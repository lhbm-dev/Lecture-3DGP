/**
 * @file
 * @brief 리소스 베이스 클래스의 경로 접근과 파일 스트림 파싱 도우미를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Resource.hpp"

namespace TUK
{
	const std::wstring& Resource::GetPath() const noexcept
	{
		return path;
	}

	void Resource::SetPath(std::wstring_view newPath)
	{
		path = newPath;
	}

	const std::wstring& Resource::GetName() const noexcept
	{
		return name;
	}

	void Resource::SetName(std::wstring_view newName)
	{
		name = newName;
	}

	bool Resource::HasTag(std::ifstream& file, std::string_view expectedTag) const
	{
		return ReadTag(file) == expectedTag;
	}

	std::string Resource::ReadTag(std::ifstream& file) const
	{
		uint8_t tagLength{ 0 };
		if (static_cast<bool>(file.read(reinterpret_cast<char*>(&tagLength), sizeof(uint8_t))) == false)
		{
			return "";
		}

		std::string tag(tagLength, '\0');
		if (static_cast<bool>(file.read(&tag[0], tagLength)) == false)
		{
			return "";
		}

		return tag;
	}

	std::wstring Resource::ReadString(std::ifstream& file) const
	{
		uint8_t strLength{ 0 };
		if (static_cast<bool>(file.read(reinterpret_cast<char*>(&strLength), sizeof(uint8_t))) == false)
		{
			return L"";
		}

		std::string str(strLength, '\0');
		if (static_cast<bool>(file.read(&str[0], strLength)) == false)
		{
			return L"";
		}

		return std::wstring(str.begin(), str.end());
	}

	std::wstring Resource::ReadRemainingString(std::ifstream& file) const
	{
		const std::streampos currentPosition{ file.tellg() };
		if (currentPosition == std::streampos(-1))
		{
			return L"";
		}

		file.seekg(0, std::ios::end);
		const std::streampos endPosition{ file.tellg() };
		if (endPosition == std::streampos(-1) || endPosition < currentPosition)
		{
			return L"";
		}

		const std::streamsize remainingSize{ endPosition - currentPosition };
		file.seekg(currentPosition, std::ios::beg);
		if (remainingSize <= 0)
		{
			return L"";
		}

		std::string str(static_cast<std::size_t>(remainingSize), '\0');
		if (static_cast<bool>(file.read(str.data(), remainingSize)) == false)
		{
			return L"";
		}

		if (!str.empty() && str.front() == '!')
		{
			str.erase(str.begin());
		}

		return std::wstring(str.begin(), str.end());
	}
}
