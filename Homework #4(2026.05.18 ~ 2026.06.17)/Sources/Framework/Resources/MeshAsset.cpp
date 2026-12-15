/**
 * @file
 * @brief `MeshAsset`의 기하 데이터 직렬화 및 역직렬화 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "MeshAsset.hpp"

#include <istream>
#include <limits>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "../Utilities/BinaryUtility.hpp"

namespace TUK
{
	namespace
	{
		using BinaryUtility::FromBin;
		using BinaryUtility::ToBin;

		[[nodiscard]] bool ReadString(std::istream& stream, std::string& value)
		{
			if (!FromBin(stream, value))
			{
				return false;
			}

			return value.find('\0') == std::string::npos;
		}

		[[nodiscard]] bool ReadCount(std::istream& stream, U32& count)
		{
			constexpr U32 MAX_ELEMENT_COUNT = 16 * 1024 * 1024;
			if (!FromBin(stream, count))
			{
				return false;
			}

			return count <= MAX_ELEMENT_COUNT;
		}
	}

	std::string MeshAsset::Serialize() const
	{
		if (positions.empty() || indices.empty())
		{
			return {};
		}

		std::ostringstream stream(std::ios::binary);
		ToBin(stream, std::string_view("<Mesh>:"));
		ToBin(stream, static_cast<U32>(positions.size()));
		ToBin(stream, name.empty() ? std::string_view("Unnamed") : std::string_view(name));

		ToBin(stream, std::string_view("<Bounds>:"));
		ToBin(stream, boundsCenter);
		ToBin(stream, boundsExtents);

		ToBin(stream, std::string_view("<Positions>:"));
		ToBin(stream, static_cast<U32>(positions.size()));
		for (const Vector3D<F32>& position : positions)
		{
			ToBin(stream, position);
		}

		ToBin(stream, std::string_view("<Colors>:"));
		ToBin(stream, static_cast<U32>(colors.size()));
		for (const ColorRGBA<F32>& color : colors)
		{
			ToBin(stream, color);
		}

		ToBin(stream, std::string_view("<Normals>:"));
		ToBin(stream, static_cast<U32>(normals.size()));
		for (const Vector3D<F32>& normal : normals)
		{
			ToBin(stream, normal);
		}

		ToBin(stream, std::string_view("<TextureCoords>:"));
		ToBin(stream, static_cast<U32>(textureCoords.size()));
		for (const Vector2D<F32>& uv : textureCoords)
		{
			ToBin(stream, uv);
		}

		ToBin(stream, std::string_view("<Indices>:"));
		ToBin(stream, static_cast<U32>(indices.size()));
		for (const U32 index : indices)
		{
			ToBin(stream, index);
		}

		ToBin(stream, std::string_view("</Mesh>"));
		if (!stream)
		{
			return {};
		}

		return stream.str();
	}

	bool MeshAsset::Deserialize(std::string_view text)
	{
		std::istringstream file(std::string(text), std::ios::binary);
		if (!file || text.empty())
		{
			return false;
		}

		U32                  sourceVertexCount = 0;
		std::string          parsedName;
		const std::streampos beginPosition = file.tellg();
		std::string          firstTag;
		if (!ReadString(file, firstTag))
		{
			return false;
		}

		if (firstTag == "<Mesh>:" || firstTag == "<SkinnedMesh>:")
		{
			if (!ReadCount(file, sourceVertexCount) || !ReadString(file, parsedName))
			{
				return false;
			}
		}
		else
		{
			file.clear();
			file.seekg(beginPosition);
		}

		Vector3D<F32>                 parsedBoundsCenter{};
		Vector3D<F32>                 parsedBoundsExtents{};
		std::vector<Vector3D<F32>>    parsedPositions;
		std::vector<ColorRGBA<F32>>   parsedColors;
		std::vector<Vector3D<F32>>    parsedNormals;
		std::vector<Vector2D<F32>>    parsedTextureCoords;
		std::vector<std::vector<U32>> parsedSubMeshes;
		std::vector<U32>              parsedIndices;

		while (file.peek() != std::char_traits<char>::eof())
		{
			std::string tag;
			if (!ReadString(file, tag))
			{
				return false;
			}

			if (tag == "</Mesh>")
			{
				break;
			}

			if (tag == "<Bounds>:")
			{
				if (!FromBin(file, parsedBoundsCenter) || !FromBin(file, parsedBoundsExtents))
				{
					return false;
				}
			}
			else if (tag == "<BoundingBox>:")
			{
				Vector3D<F32> boundsMin{};
				Vector3D<F32> boundsMax{};
				if (!FromBin(file, boundsMin) || !FromBin(file, boundsMax))
				{
					return false;
				}

				parsedBoundsCenter = (boundsMin + boundsMax) * 0.5f;
				parsedBoundsExtents = (boundsMax - boundsMin) * 0.5f;
			}
			else if (tag == "<Positions>:")
			{
				U32 count = 0;
				if (!ReadCount(file, count))
				{
					return false;
				}

				parsedPositions.resize(count);
				for (Vector3D<F32>& position : parsedPositions)
				{
					if (!FromBin(file, position))
					{
						return false;
					}
				}
			}
			else if (tag == "<Colors>:")
			{
				U32 count = 0;
				if (!ReadCount(file, count))
				{
					return false;
				}

				parsedColors.resize(count);
				for (ColorRGBA<F32>& color : parsedColors)
				{
					if (!FromBin(file, color))
					{
						return false;
					}
				}
			}
			else if (tag == "<Normals>:")
			{
				U32 count = 0;
				if (!ReadCount(file, count))
				{
					return false;
				}

				parsedNormals.resize(count);
				for (Vector3D<F32>& normal : parsedNormals)
				{
					if (!FromBin(file, normal))
					{
						return false;
					}
				}
			}
			else if (tag == "<TextureCoords>:")
			{
				U32 count = 0;
				if (!ReadCount(file, count))
				{
					return false;
				}

				parsedTextureCoords.resize(count);
				for (Vector2D<F32>& uv : parsedTextureCoords)
				{
					if (!FromBin(file, uv))
					{
						return false;
					}
				}
			}
			else if (tag == "<SubMeshes>:")
			{
				U32 subMeshCount = 0;
				if (!ReadCount(file, subMeshCount))
				{
					return false;
				}

				parsedSubMeshes.clear();
				parsedSubMeshes.resize(subMeshCount);
			}
			else if (tag == "<SubMesh>:")
			{
				U32 subMeshIndex = 0;
				U32 indexCount = 0;
				if (!ReadCount(file, subMeshIndex) || !ReadCount(file, indexCount))
				{
					return false;
				}

				if (parsedSubMeshes.size() <= subMeshIndex)
				{
					parsedSubMeshes.resize(static_cast<USize>(subMeshIndex) + 1);
				}

				std::vector<U32>& subMeshIndices = parsedSubMeshes[subMeshIndex];
				subMeshIndices.resize(indexCount);
				for (U32& index : subMeshIndices)
				{
					if (!FromBin(file, index))
					{
						return false;
					}
				}
			}
			else if (tag == "<Indices>:")
			{
				U32 count = 0;
				if (!ReadCount(file, count))
				{
					return false;
				}

				parsedIndices.resize(count);
				for (U32& index : parsedIndices)
				{
					if (!FromBin(file, index))
					{
						return false;
					}
				}
			}
			else
			{
				return false;
			}
		}

		if (file.bad() || (!file.eof() && file.peek() != std::char_traits<char>::eof()))
		{
			return false;
		}

		if (parsedIndices.empty() && !parsedSubMeshes.empty())
		{
			for (const std::vector<U32>& subMeshIndices : parsedSubMeshes)
			{
				parsedIndices.insert(parsedIndices.end(), subMeshIndices.begin(), subMeshIndices.end());
			}
		}

		const USize vertexCount = parsedPositions.size();
		if (vertexCount == 0 || parsedIndices.empty() || parsedIndices.size() % 3 != 0)
		{
			return false;
		}

		const bool hasValidSourceCount = sourceVertexCount == 0 || sourceVertexCount == vertexCount;
		const bool hasValidColors = parsedColors.empty() || parsedColors.size() == vertexCount;
		const bool hasValidNormals = parsedNormals.empty() || parsedNormals.size() == vertexCount;
		const bool hasValidTextureCoords = parsedTextureCoords.empty() || parsedTextureCoords.size() == vertexCount;
		if (!hasValidSourceCount || !hasValidColors || !hasValidNormals || !hasValidTextureCoords)
		{
			return false;
		}

		for (const U32 index : parsedIndices)
		{
			if (index >= vertexCount)
			{
				return false;
			}
		}

		std::vector<DirectX::VertexPositionNormalColor> builtVertices(vertexCount);
		for (USize i = 0; i < vertexCount; ++i)
		{
			const Vector3D<F32>& pos = parsedPositions[i];
			const Vector3D<F32>  norm = i < parsedNormals.size() ? parsedNormals[i] : Vector3D<F32>{ 0.0f, 0.0f, 1.0f };
			const ColorRGBA<F32> col =
				i < parsedColors.size() ? parsedColors[i] : ColorRGBA<F32>{ 1.0f, 1.0f, 1.0f, 1.0f };

			builtVertices[i] = DirectX::VertexPositionNormalColor{
				DirectX::XMFLOAT3{ pos.GetX(), pos.GetY(), pos.GetZ() },
				DirectX::XMFLOAT3{ norm.GetX(), norm.GetY(), norm.GetZ() },
				DirectX::XMFLOAT4{ col.GetR(), col.GetG(), col.GetB(), col.GetA() }
			};
		}

		name = std::move(parsedName);
		boundsCenter = parsedBoundsCenter;
		boundsExtents = parsedBoundsExtents;
		positions = std::move(parsedPositions);
		colors = std::move(parsedColors);
		normals = std::move(parsedNormals);
		textureCoords = std::move(parsedTextureCoords);
		vertices = std::move(builtVertices);
		indices = std::move(parsedIndices);
		return true;
	}
}
