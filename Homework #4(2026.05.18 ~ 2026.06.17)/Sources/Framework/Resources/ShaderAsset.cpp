/**
 * @file
 * @brief `ShaderAsset`의 직렬화 및 역직렬화 인터페이스를 정의합니다.
 */

#include "Precompiled.hpp"
#include "ShaderAsset.hpp"

namespace TUK
{
	std::string ShaderAsset::Serialize() const
	{
		return {};
	}

	bool ShaderAsset::Deserialize(std::string_view)
	{
		return false;
	}
}
