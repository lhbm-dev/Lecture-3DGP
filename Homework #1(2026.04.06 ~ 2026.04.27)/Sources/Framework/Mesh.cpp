/**
 * @file
 * @brief 메시 정점·인덱스 데이터 생성과 파일 로드 및 캐시 관리를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Mesh.hpp"

#include <charconv>

#include "Logger.hpp"

namespace TUK
{
	const std::vector<Mesh::Vertex>& Mesh::GetVertices() const
	{
		return vertices;
	}

	const std::vector<std::uint32_t>& Mesh::GetIndices() const
	{
		return indices;
	}

	Mesh* Mesh::CreateFromData(std::vector<Vertex> newVertices, std::vector<std::uint32_t> newIndices)
	{
		auto mesh = std::make_unique<Mesh>();
		mesh->vertices = std::move(newVertices);
		mesh->indices = std::move(newIndices);

		const std::string meshKey = "__generated_mesh_" + std::to_string(generatedMeshId++);
		Mesh*             meshPtr = mesh.get();
		loadedMeshes[meshKey] = std::move(mesh);
		return meshPtr;
	}

	Mesh* Mesh::CreateCube(float size, const ColorRGB& newColor)
	{
		const float halfSize = size * 0.5f;

		std::vector<Vertex> cubeVertices{ { Vector3D(-halfSize, -halfSize, -halfSize), newColor },
										  { Vector3D(halfSize, -halfSize, -halfSize), newColor },
										  { Vector3D(halfSize, halfSize, -halfSize), newColor },
										  { Vector3D(-halfSize, halfSize, -halfSize), newColor },
										  { Vector3D(-halfSize, -halfSize, halfSize), newColor },
										  { Vector3D(halfSize, -halfSize, halfSize), newColor },
										  { Vector3D(halfSize, halfSize, halfSize), newColor },
										  { Vector3D(-halfSize, halfSize, halfSize), newColor } };

		std::vector<std::uint32_t> cubeIndices{ 0, 1, 2, 0, 2, 3, 4, 6, 5, 4, 7, 6, 0, 4, 5, 0, 5, 1,
												3, 2, 6, 3, 6, 7, 1, 5, 6, 1, 6, 2, 0, 3, 7, 0, 7, 4 };

		return CreateFromData(std::move(cubeVertices), std::move(cubeIndices));
	}

	Mesh* Mesh::LoadFromFile(const std::string& filePath)
	{
		const std::filesystem::path resolvedPath(filePath);
		std::ifstream               file(resolvedPath);

		if (!file)
		{
			Logger::Error("Mesh file not found: %s", filePath.c_str());
			return nullptr;
		}

		std::error_code errorCode;
		std::string     cacheKey;
		const auto      canonicalPath = std::filesystem::weakly_canonical(resolvedPath, errorCode);
		if (!errorCode)
		{
			cacheKey = canonicalPath.string();
		}
		else
		{
			errorCode.clear();
			const auto absolutePath = std::filesystem::absolute(resolvedPath, errorCode);
			cacheKey = (!errorCode ? absolutePath : resolvedPath).lexically_normal().string();
		}

		const auto cachedIterator = loadedMeshes.find(cacheKey);
		if (cachedIterator != loadedMeshes.end())
		{
			return cachedIterator->second.get();
		}

		auto mesh = std::make_unique<Mesh>();

		std::string line;
		while (std::getline(file, line))
		{
			if (line.empty() || line[0] == '#')
			{
				continue;
			}

			std::istringstream stream(line);
			std::string        token;
			stream >> token;

			if (token == "v")
			{
				float x = 0.0f;
				float y = 0.0f;
				float z = 0.0f;
				stream >> x >> y >> z;

				float r = 1.0f;
				float g = 1.0f;
				float b = 1.0f;
				if (stream >> r >> g >> b)
				{
					mesh->vertices.push_back(Vertex{ Vector3D(x, y, z), ColorRGB(r, g, b) });
				}
				else
				{
					mesh->vertices.push_back(Vertex{ Vector3D(x, y, z), ColorRGB::GetWhite() });
				}
			}
			else if (token == "f")
			{
				std::vector<std::uint32_t> polygonIndices;
				std::string                indexToken;
				while (stream >> indexToken)
				{
					const std::size_t slashPosition = indexToken.find('/');
					const std::string vertexToken =
						(slashPosition == std::string::npos) ? indexToken : indexToken.substr(0, slashPosition);
					if (vertexToken.empty())
					{
						polygonIndices.clear();
						break;
					}

					int        objIndex = 0;
					const auto parseResult =
						std::from_chars(vertexToken.data(), vertexToken.data() + vertexToken.size(), objIndex);
					if (parseResult.ec != std::errc{} || parseResult.ptr != vertexToken.data() + vertexToken.size())
					{
						polygonIndices.clear();
						break;
					}

					if (objIndex == 0)
					{
						polygonIndices.clear();
						break;
					}

					long long resolvedIndex = 0;
					if (objIndex > 0)
					{
						resolvedIndex = static_cast<long long>(objIndex - 1);
					}
					else
					{
						resolvedIndex =
							static_cast<long long>(mesh->vertices.size()) + static_cast<long long>(objIndex);
					}

					if (resolvedIndex < 0 || resolvedIndex >= static_cast<long long>(mesh->vertices.size()))
					{
						polygonIndices.clear();
						break;
					}

					polygonIndices.push_back(static_cast<std::uint32_t>(resolvedIndex));
				}

				if (polygonIndices.size() < 3)
				{
					continue;
				}

				for (std::size_t index = 1; index + 1 < polygonIndices.size(); ++index)
				{
					mesh->indices.push_back(polygonIndices[0]);
					mesh->indices.push_back(polygonIndices[index]);
					mesh->indices.push_back(polygonIndices[index + 1]);
				}
			}
		}

		if (mesh->vertices.empty())
		{
			Logger::Error("Mesh file has no vertices: %s", resolvedPath.string().c_str());
			return nullptr;
		}

		if (!mesh->indices.empty())
		{
			const std::uint32_t maxIndex = *std::max_element(mesh->indices.begin(), mesh->indices.end());
			if (maxIndex >= mesh->vertices.size())
			{
				Logger::Error("Mesh file has invalid index range: %s", resolvedPath.string().c_str());
				return nullptr;
			}
		}

		Mesh* meshPtr = mesh.get();
		loadedMeshes[cacheKey] = std::move(mesh);
		Logger::Info("Mesh loaded: %s", resolvedPath.string().c_str());
		return meshPtr;
	}

	std::unordered_map<std::string, std::unique_ptr<Mesh>> Mesh::loadedMeshes;
	std::uint64_t                                          Mesh::generatedMeshId = 0;
}
