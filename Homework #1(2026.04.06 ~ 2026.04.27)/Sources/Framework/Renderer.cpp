/**
 * @file
 * @brief Win32/GDI 백 버퍼 관리와 삼각형·선·텍스트 소프트웨어 래스터화를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Renderer.hpp"

#include "Camera.hpp"
#include "Logger.hpp"
#include "Mesh.hpp"
#include "Object.hpp"
#include "Transform.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 삼각형의 세 정점 깊이가 모두 클립 범위 안에 있는지 확인합니다.
		 * @param[in] v0 첫 번째 정점
		 * @param[in] v1 두 번째 정점
		 * @param[in] v2 세 번째 정점
		 * @param[in] nearDepth 허용 최소 깊이
		 * @param[in] farDepth 허용 최대 깊이
		 * @return 세 정점이 모두 [nearDepth, farDepth] 범위 안에 있는지 여부
		 */
		[[nodiscard]] bool IsTriangleWithinClipDepth(
			const Renderer::RasterVertex& v0,
			const Renderer::RasterVertex& v1,
			const Renderer::RasterVertex& v2,
			float                         nearDepth,
			float                         farDepth) noexcept
		{
			const bool isV0Valid = v0.z >= nearDepth && v0.z <= farDepth;
			const bool isV1Valid = v1.z >= nearDepth && v1.z <= farDepth;
			const bool isV2Valid = v2.z >= nearDepth && v2.z <= farDepth;
			return isV0Valid && isV1Valid && isV2Valid;
		}
	}

	int Renderer::GetWidth()
	{
		return options.width;
	}

	void Renderer::SetWidth(int newWidth)
	{
		Resize(newWidth, options.height);
	}

	int Renderer::GetHeight()
	{
		return options.height;
	}

	void Renderer::SetHeight(int newHeight)
	{
		Resize(options.width, newHeight);
	}

	void Renderer::Resize(int newWidth, int newHeight)
	{
		options.width = std::max(newWidth, 1);
		options.height = std::max(newHeight, 1);

		colorBuffer.resize(static_cast<std::size_t>(options.width) * static_cast<std::size_t>(options.height));
		zBuffer.assign(
			static_cast<std::size_t>(options.width) * static_cast<std::size_t>(options.height),
			std::numeric_limits<float>::infinity());

		RecreateBackBuffer();
	}

	void Renderer::SetPolygonMode(PolygonMode newPolygonMode)
	{
		polygonMode = newPolygonMode;
	}

	Renderer::PolygonMode Renderer::GetPolygonMode()
	{
		return polygonMode;
	}

	void Renderer::SetCamera(Camera* newCamera)
	{
		camera = newCamera;
	}

	Camera* Renderer::GetCamera()
	{
		return camera;
	}

	void Renderer::SetObject(Object* newObject)
	{
		object = newObject;
	}

	Object* Renderer::GetObject()
	{
		return object;
	}

	bool Renderer::Initialize(const Options& newOptions)
	{
		options = newOptions;
		options.width = std::max(options.width, 1);
		options.height = std::max(options.height, 1);

		windowDC = GetDC(options.hWnd);
		if (!windowDC)
		{
			Logger::Error("Device Context를 가져오는 데 실패했습니다!");
			return false;
		}

		backBufferDC = CreateCompatibleDC(windowDC);
		if (!backBufferDC)
		{
			Logger::Error("백버퍼 Device Context를 생성하는 데 실패했습니다!");
			ReleaseDC(options.hWnd, windowDC);
			windowDC = nullptr;
			return false;
		}

		Resize(options.width, options.height);
		return backBufferBitmap != nullptr;
	}

	void Renderer::Terminate()
	{
		colorBuffer.clear();
		colorBuffer.shrink_to_fit();

		zBuffer.clear();
		zBuffer.shrink_to_fit();

		meshCommands.clear();
		meshCommands.shrink_to_fit();

		textCommands.clear();
		textCommands.shrink_to_fit();

		if (backBufferDC)
		{
			if (previousBackBufferBitmap)
			{
				SelectObject(backBufferDC, previousBackBufferBitmap);
				previousBackBufferBitmap = nullptr;
			}

			if (backBufferBitmap)
			{
				DeleteObject(backBufferBitmap);
				backBufferBitmap = nullptr;
			}

			DeleteDC(backBufferDC);
			backBufferDC = nullptr;
		}

		if (windowDC)
		{
			ReleaseDC(options.hWnd, windowDC);
			windowDC = nullptr;
		}
	}

	void Renderer::Reset()
	{
		const unsigned int clearColor = ToPackedColor(options.clearColor);
		std::fill(colorBuffer.begin(), colorBuffer.end(), clearColor);
		std::fill(zBuffer.begin(), zBuffer.end(), std::numeric_limits<float>::infinity());
		meshCommands.clear();
		textCommands.clear();
	}

	void Renderer::QueueMesh(Mesh* newMesh, const ColorRGBA& newColor)
	{
		if (!newMesh)
		{
			return;
		}

		MeshCommand meshCommand{};
		meshCommand.mesh = newMesh;
		meshCommand.camera = camera;
		meshCommand.object = object;
		meshCommand.color = newColor;
		meshCommands.push_back(meshCommand);
	}

	void Renderer::QueueText(const TextCommand& newTextCommand)
	{
		textCommands.push_back(newTextCommand);
	}

	unsigned int Renderer::ToPackedColor(const ColorRGBA& newColor)
	{
		const auto r = static_cast<unsigned char>(std::clamp(newColor.x, 0.0f, 1.0f) * 255.0f);
		const auto g = static_cast<unsigned char>(std::clamp(newColor.y, 0.0f, 1.0f) * 255.0f);
		const auto b = static_cast<unsigned char>(std::clamp(newColor.z, 0.0f, 1.0f) * 255.0f);
		const auto a = static_cast<unsigned char>(std::clamp(newColor.w, 0.0f, 1.0f) * 255.0f);

		return (static_cast<unsigned int>(a) << 24) | (static_cast<unsigned int>(r) << 16) |
			   (static_cast<unsigned int>(g) << 8) | (static_cast<unsigned int>(b));
	}

	float Renderer::EdgeFunction(float ax, float ay, float bx, float by, float px, float py)
	{
		return (px - ax) * (by - ay) - (py - ay) * (bx - ax);
	}

	void Renderer::DrawTrianglesByArrays(std::span<const RasterVertex> newVertices)
	{
		for (std::size_t index = 0; index + 2 < newVertices.size(); index += 3)
		{
			const RasterVertex& v0 = newVertices[index + 0];
			const RasterVertex& v1 = newVertices[index + 1];
			const RasterVertex& v2 = newVertices[index + 2];
			if (!IsTriangleWithinClipDepth(v0, v1, v2, CLIP_Z_NEAR, CLIP_Z_FAR))
			{
				continue;
			}

			const ColorRGBA averageColor(
				(v0.color.x + v1.color.x + v2.color.x) / 3.0f,
				(v0.color.y + v1.color.y + v2.color.y) / 3.0f,
				(v0.color.z + v1.color.z + v2.color.z) / 3.0f,
				(v0.color.w + v1.color.w + v2.color.w) / 3.0f);
			const unsigned int packedColor = ToPackedColor(averageColor);

			if (polygonMode == PolygonMode::WIRE)
			{
				DrawLineScreen(v0.x, v0.y, v0.z, v1.x, v1.y, v1.z, packedColor);
				DrawLineScreen(v1.x, v1.y, v1.z, v2.x, v2.y, v2.z, packedColor);
				DrawLineScreen(v2.x, v2.y, v2.z, v0.x, v0.y, v0.z, packedColor);
			}
			else
			{
				DrawTriangleFilledScreen(v0.x, v0.y, v0.z, v1.x, v1.y, v1.z, v2.x, v2.y, v2.z, packedColor);
			}
		}
	}

	void Renderer::DrawTrianglesByElements(
		std::span<const RasterVertex>  newVertices,
		std::span<const std::uint32_t> newIndices)
	{
		for (std::size_t index = 0; index + 2 < newIndices.size(); index += 3)
		{
			const std::uint32_t i0 = newIndices[index + 0];
			const std::uint32_t i1 = newIndices[index + 1];
			const std::uint32_t i2 = newIndices[index + 2];
			if (i0 >= newVertices.size() || i1 >= newVertices.size() || i2 >= newVertices.size())
			{
				continue;
			}

			const RasterVertex& v0 = newVertices[i0];
			const RasterVertex& v1 = newVertices[i1];
			const RasterVertex& v2 = newVertices[i2];
			if (!IsTriangleWithinClipDepth(v0, v1, v2, CLIP_Z_NEAR, CLIP_Z_FAR))
			{
				continue;
			}

			const ColorRGBA averageColor(
				(v0.color.x + v1.color.x + v2.color.x) / 3.0f,
				(v0.color.y + v1.color.y + v2.color.y) / 3.0f,
				(v0.color.z + v1.color.z + v2.color.z) / 3.0f,
				(v0.color.w + v1.color.w + v2.color.w) / 3.0f);
			const unsigned int packedColor = ToPackedColor(averageColor);

			if (polygonMode == PolygonMode::WIRE)
			{
				DrawLineScreen(v0.x, v0.y, v0.z, v1.x, v1.y, v1.z, packedColor);
				DrawLineScreen(v1.x, v1.y, v1.z, v2.x, v2.y, v2.z, packedColor);
				DrawLineScreen(v2.x, v2.y, v2.z, v0.x, v0.y, v0.z, packedColor);
			}
			else
			{
				DrawTriangleFilledScreen(v0.x, v0.y, v0.z, v1.x, v1.y, v1.z, v2.x, v2.y, v2.z, packedColor);
			}
		}
	}

	void Renderer::Present()
	{
		if (!windowDC || !backBufferDC || !backBufferBitmap || colorBuffer.empty())
		{
			meshCommands.clear();
			textCommands.clear();
			return;
		}

		for (const MeshCommand& meshCommand : meshCommands)
		{
			RasterizeMeshCommand(meshCommand);
		}

		BITMAPINFO bitmapInfo{};
		bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
		bitmapInfo.bmiHeader.biWidth = options.width;
		bitmapInfo.bmiHeader.biHeight = -options.height;
		bitmapInfo.bmiHeader.biPlanes = 1;
		bitmapInfo.bmiHeader.biBitCount = 32;
		bitmapInfo.bmiHeader.biCompression = BI_RGB;

		if (SetDIBitsToDevice(
				backBufferDC,
				0,
				0,
				options.width,
				options.height,
				0,
				0,
				0,
				options.height,
				colorBuffer.data(),
				&bitmapInfo,
				DIB_RGB_COLORS) == 0)
		{
			Logger::Error("화면에 비트맵을 출력하는 데 실패했습니다! 오류 코드: %d", GetLastError());
		}

		for (const TextCommand& textCommand : textCommands)
		{
			HGDIOBJ   previousFont = textCommand.font ? SelectObject(backBufferDC, textCommand.font) : nullptr;
			const int previousBkMode = SetBkMode(backBufferDC, TRANSPARENT);

			if (textCommand.drawShadow)
			{
				RECT shadowRect = textCommand.rect;
				OffsetRect(&shadowRect, textCommand.shadowOffset.x, textCommand.shadowOffset.y);
				SetTextColor(backBufferDC, static_cast<COLORREF>(textCommand.shadowColor));
				DrawTextW(backBufferDC, textCommand.text.c_str(), -1, &shadowRect, textCommand.format);
			}

			RECT drawRect = textCommand.rect;
			SetTextColor(backBufferDC, static_cast<COLORREF>(textCommand.textColor));
			DrawTextW(backBufferDC, textCommand.text.c_str(), -1, &drawRect, textCommand.format);

			SetBkMode(backBufferDC, previousBkMode);
			if (previousFont)
			{
				SelectObject(backBufferDC, previousFont);
			}
		}

		if (!BitBlt(windowDC, 0, 0, options.width, options.height, backBufferDC, 0, 0, SRCCOPY))
		{
			Logger::Error("백버퍼를 화면에 출력하는 데 실패했습니다! 오류 코드: %d", GetLastError());
		}

		meshCommands.clear();
		textCommands.clear();
	}

	bool Renderer::RecreateBackBuffer()
	{
		if (!backBufferDC || !windowDC)
		{
			return false;
		}

		if (previousBackBufferBitmap)
		{
			SelectObject(backBufferDC, previousBackBufferBitmap);
			previousBackBufferBitmap = nullptr;
		}

		if (backBufferBitmap)
		{
			DeleteObject(backBufferBitmap);
			backBufferBitmap = nullptr;
		}

		backBufferBitmap = CreateCompatibleBitmap(windowDC, options.width, options.height);
		if (!backBufferBitmap)
		{
			Logger::Error("백버퍼 비트맵을 생성하는 데 실패했습니다! 오류 코드: %d", GetLastError());
			return false;
		}

		previousBackBufferBitmap = SelectObject(backBufferDC, backBufferBitmap);
		return previousBackBufferBitmap != nullptr;
	}

	void Renderer::RasterizeMeshCommand(const MeshCommand& newMeshCommand)
	{
		if (!newMeshCommand.mesh || !newMeshCommand.camera || !newMeshCommand.object)
		{
			return;
		}

		const Transform* transform = newMeshCommand.object->GetTransform();
		if (!transform)
		{
			return;
		}

		const auto& vertices = newMeshCommand.mesh->GetVertices();
		if (vertices.empty())
		{
			return;
		}

		const int       screenWidth = std::max(options.width, 1);
		const int       screenHeight = std::max(options.height, 1);
		const float     aspectRatio = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
		const Matrix4x4 worldMatrix = transform->GetWorldMatrix();
		const Matrix4x4 viewProjectionMatrix = newMeshCommand.camera->GetViewProjectionMatrix(aspectRatio);

		std::vector<RasterVertex> rasterVertices;
		rasterVertices.reserve(vertices.size());

		for (const Mesh::Vertex& vertex : vertices)
		{
			const Vector3D worldPosition = worldMatrix.MultiplyPoint(vertex.position);
			const Vector3D clipPosition = viewProjectionMatrix.MultiplyPoint(worldPosition);

			RasterVertex rasterVertex{};
			rasterVertex.color = ColorRGBA(
				vertex.color.x * newMeshCommand.color.x,
				vertex.color.y * newMeshCommand.color.y,
				vertex.color.z * newMeshCommand.color.z,
				newMeshCommand.color.w);

			const bool isClipValid = std::isfinite(clipPosition.x) && std::isfinite(clipPosition.y) &&
									 std::isfinite(clipPosition.z) && std::abs(clipPosition.x) <= 10000.0f &&
									 std::abs(clipPosition.y) <= 10000.0f && clipPosition.z >= CLIP_Z_NEAR &&
									 clipPosition.z <= CLIP_Z_FAR;

			if (!isClipValid)
			{
				rasterVertex.x = 0;
				rasterVertex.y = 0;
				rasterVertex.z = CLIP_Z_FAR + 1.0f;
			}
			else
			{
				rasterVertex.x = static_cast<int>((clipPosition.x * 0.5f + 0.5f) * static_cast<float>(screenWidth - 1));
				rasterVertex.y =
					static_cast<int>((1.0f - (clipPosition.y * 0.5f + 0.5f)) * static_cast<float>(screenHeight - 1));
				rasterVertex.z = clipPosition.z;
			}

			rasterVertices.push_back(rasterVertex);
		}

		const auto& indices = newMeshCommand.mesh->GetIndices();
		if (!indices.empty())
		{
			DrawTrianglesByElements(rasterVertices, indices);
		}
		else
		{
			DrawTrianglesByArrays(rasterVertices);
		}
	}

	void Renderer::DrawLineScreen(int x0, int y0, float z0, int x1, int y1, float z1, unsigned int newColor)
	{
		const int deltaX = x1 - x0;
		const int deltaY = y1 - y0;
		const int steps = std::max(std::abs(deltaX), std::abs(deltaY));

		if (steps <= 0)
		{
			DrawPixelScreen(x0, y0, z0, newColor);
			return;
		}

		for (int index = 0; index <= steps; ++index)
		{
			const float t = static_cast<float>(index) / static_cast<float>(steps);
			const int   x = static_cast<int>(std::round(static_cast<float>(x0) + static_cast<float>(deltaX) * t));
			const int   y = static_cast<int>(std::round(static_cast<float>(y0) + static_cast<float>(deltaY) * t));
			const float z = z0 + (z1 - z0) * t;

			DrawPixelScreen(x, y, z, newColor);
		}
	}

	void Renderer::DrawTriangleFilledScreen(
		int          x0,
		int          y0,
		float        z0,
		int          x1,
		int          y1,
		float        z1,
		int          x2,
		int          y2,
		float        z2,
		unsigned int newColor)
	{
		const int minX = std::max(0, std::min({ x0, x1, x2 }));
		const int maxX = std::min(options.width - 1, std::max({ x0, x1, x2 }));
		const int minY = std::max(0, std::min({ y0, y1, y2 }));
		const int maxY = std::min(options.height - 1, std::max({ y0, y1, y2 }));

		const float area = EdgeFunction(
			static_cast<float>(x0),
			static_cast<float>(y0),
			static_cast<float>(x1),
			static_cast<float>(y1),
			static_cast<float>(x2),
			static_cast<float>(y2));
		if (std::abs(area) <= Mathf::EPSILON)
		{
			return;
		}

		for (int y = minY; y <= maxY; ++y)
		{
			for (int x = minX; x <= maxX; ++x)
			{
				const float sampleX = static_cast<float>(x) + 0.5f;
				const float sampleY = static_cast<float>(y) + 0.5f;

				const float w0 = EdgeFunction(
					static_cast<float>(x1),
					static_cast<float>(y1),
					static_cast<float>(x2),
					static_cast<float>(y2),
					sampleX,
					sampleY);
				const float w1 = EdgeFunction(
					static_cast<float>(x2),
					static_cast<float>(y2),
					static_cast<float>(x0),
					static_cast<float>(y0),
					sampleX,
					sampleY);
				const float w2 = EdgeFunction(
					static_cast<float>(x0),
					static_cast<float>(y0),
					static_cast<float>(x1),
					static_cast<float>(y1),
					sampleX,
					sampleY);

				const bool isInsideCCW = (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f);
				const bool isInsideCW = (w0 <= 0.0f && w1 <= 0.0f && w2 <= 0.0f);
				if (!isInsideCCW && !isInsideCW)
				{
					continue;
				}

				const float invArea = 1.0f / area;
				const float b0 = w0 * invArea;
				const float b1 = w1 * invArea;
				const float b2 = w2 * invArea;
				const float depth = b0 * z0 + b1 * z1 + b2 * z2;

				DrawPixelScreen(x, y, depth, newColor);
			}
		}
	}

	void Renderer::DrawPixelScreen(int newX, int newY, float newZ, unsigned int newColor)
	{
		if (newX < 0 || newX >= options.width || newY < 0 || newY >= options.height)
		{
			return;
		}

		if (newZ < CLIP_Z_NEAR || newZ > CLIP_Z_FAR)
		{
			return;
		}

		const std::size_t index =
			static_cast<std::size_t>(newY) * static_cast<std::size_t>(options.width) + static_cast<std::size_t>(newX);
		if (index >= zBuffer.size() || index >= colorBuffer.size())
		{
			return;
		}

		if (newZ >= zBuffer[index])
		{
			return;
		}

		zBuffer[index] = newZ;
		colorBuffer[index] = newColor;
	}

	Renderer::Options Renderer::options{};

	Renderer::PolygonMode Renderer::polygonMode{ PolygonMode::WIRE };

	Camera* Renderer::camera{ nullptr };
	Object* Renderer::object{ nullptr };

	HDC     Renderer::windowDC{ nullptr };
	HDC     Renderer::backBufferDC{ nullptr };
	HBITMAP Renderer::backBufferBitmap{ nullptr };
	HGDIOBJ Renderer::previousBackBufferBitmap{ nullptr };

	std::vector<unsigned int>          Renderer::colorBuffer{};
	std::vector<float>                 Renderer::zBuffer{};
	std::vector<Renderer::MeshCommand> Renderer::meshCommands{};
	std::vector<Renderer::TextCommand> Renderer::textCommands{};
}
