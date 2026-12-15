/**
 * @file
 * @brief 리소스 베이스 클래스의 경로와 이름 접근 기능을 정의합니다.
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
}
