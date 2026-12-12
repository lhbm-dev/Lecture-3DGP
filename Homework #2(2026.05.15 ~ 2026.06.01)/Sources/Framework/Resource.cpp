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
