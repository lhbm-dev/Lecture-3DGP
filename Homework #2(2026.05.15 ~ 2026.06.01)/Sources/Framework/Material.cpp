/**
 * @file
 * @brief 머티리얼 리소스 파일 파싱과 셰이더·색상 속성 관리를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Material.hpp"

#include "ResourceSystem.hpp"
#include "Shader.hpp"

namespace TUK
{
	bool Material::Load()
	{
		if (path.empty())
		{
			return false;
		}

		std::ifstream file{ path, std::ios::binary };
		if (file.is_open() == false)
		{
			return false;
		}

		if (ReadTag(file, "<Material>:") == false)
		{
			return false;
		}

		if (ReadTag(file, "<BaseColor>:"))
		{
			file.read(reinterpret_cast<char*>(&color), sizeof(ColorRGBA));
		}

		if (ReadTag(file, "<Shader>:"))
		{
			const std::wstring shaderPath{ ReadString(file) };
			shader = ResourceSystem::GetInstance().GetResource<Shader>(shaderPath);
		}

		return true;
	}

	void Material::Unload()
	{
		shader = nullptr;
	}

	Shader* Material::GetShader() const
	{
		return shader;
	}

	void Material::SetShader(Shader* newShader)
	{
		shader = newShader;
	}

	const ColorRGBA& Material::GetColor() const
	{
		return color;
	}

	void Material::SetColor(const ColorRGBA& newColor)
	{
		color = newColor;
	}

	bool Material::ReadTag(std::ifstream& newFile, const std::string& expectedTag)
	{
		uint8_t tagLength{ 0 };
		if (static_cast<bool>(newFile.read(reinterpret_cast<char*>(&tagLength), sizeof(uint8_t))) == false)
		{
			return false;
		}

		std::string tag(tagLength, '\0');
		if (static_cast<bool>(newFile.read(&tag[0], tagLength)) == false)
		{
			return false;
		}

		return tag == expectedTag;
	}

	std::wstring Material::ReadString(std::ifstream& newFile)
	{
		uint8_t strLength{ 0 };
		if (static_cast<bool>(newFile.read(reinterpret_cast<char*>(&strLength), sizeof(uint8_t))) == false)
		{
			return L"";
		}

		std::string str(strLength, '\0');
		if (static_cast<bool>(newFile.read(&str[0], strLength)) == false)
		{
			return L"";
		}

		return std::wstring(str.begin(), str.end());
	}
}
