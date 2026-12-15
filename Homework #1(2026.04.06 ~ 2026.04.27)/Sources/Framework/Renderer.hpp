/**
 * @file
 * @brief Win32/GDI 기반 소프트웨어 래스터화 및 텍스트 출력을 담당하는 정적 렌더러 클래스를 선언합니다.
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

#include "ColorRGBA.hpp"
#include "Matrix4x4.hpp"

namespace TUK
{
	class Camera;
	class Mesh;
	class Object;

	/**
	 * @class Renderer
	 * @brief 투영한 기하를 프레임 버퍼에 래스터화하고 화면에 표시합니다.
	 */
	class Renderer final
	{
		STATIC_CLASS(Renderer)
	public:
		/**
		 * @struct Options
		 * @brief 초기화 시 사용할 구성을 정의합니다.
		 */
		struct Options final
		{
			/**
			 * @brief 렌더링 결과를 표시할 Win32 창 핸들.
			 */
			HWND hWnd;

			/**
			 * @brief 너비.
			 */
			int width;

			/**
			 * @brief 높이.
			 */
			int height;

			/**
			 * @brief 렌더 타깃을 초기화할 색상.
			 */
			ColorRGBA clearColor;
		};

		/**
		 * @enum PrimitiveType
		 * @brief 정점을 묶어 그릴 도형의 종류를 정의합니다.
		 */
		enum class PrimitiveType : unsigned int
		{
			/**
			 * @brief 정점을 삼각형으로 묶는 모드를 의미합니다.
			 */
			TRIANGLES,

			/**
			 * @brief 정점을 선분으로 묶는 모드를 의미합니다.
			 */
			LINES,

			/**
			 * @brief 정점 하나를 점으로 처리하는 모드를 의미합니다.
			 */
			POINTS
		};

		/**
		 * @enum PolygonMode
		 * @brief 폴리곤을 선 또는 면으로 그리는 모드를 정의합니다.
		 */
		enum class PolygonMode : unsigned int
		{
			/**
			 * @brief 윤곽선 표시 모드를 의미합니다.
			 */
			WIRE,

			/**
			 * @brief 면을 채우는 표시 모드를 의미합니다.
			 */
			SOLID
		};

		/**
		 * @struct RasterVertex
		 * @brief 화면 공간 래스터화에 사용하는 정점 데이터를 정의합니다.
		 */
		struct RasterVertex final
		{
			/**
			 * @brief X.
			 */
			int x;

			/**
			 * @brief Y.
			 */
			int y;

			/**
			 * @brief Z.
			 */
			float z;

			/**
			 * @brief 색상.
			 */
			ColorRGBA color;
		};

		/**
		 * @struct MeshCommand
		 * @brief 메시를 그리기 위해 대기열에 보관하는 데이터를 정의합니다.
		 */
		struct MeshCommand final
		{
			/**
			 * @brief 메시.
			 */
			Mesh* mesh;

			/**
			 * @brief 카메라.
			 */
			Camera* camera;

			/**
			 * @brief 객체.
			 */
			Object* object;

			/**
			 * @brief 색상.
			 */
			ColorRGBA color;
		};

		/**
		 * @struct TextCommand
		 * @brief 화면에 표시할 문자열과 배치 정보를 정의합니다.
		 */
		struct TextCommand final
		{
			/**
			 * @brief 텍스트.
			 */
			std::wstring text;

			/**
			 * @brief 사각형.
			 */
			RECT rect;

			/**
			 * @brief 텍스트 색상.
			 */
			ColorRGBA textColor;

			/**
			 * @brief 그림자 색상.
			 */
			ColorRGBA shadowColor;

			/**
			 * @brief 그림자 그리기 여부.
			 */
			bool drawShadow;

			/**
			 * @brief 그림자 오프셋.
			 */
			POINT shadowOffset;

			/**
			 * @brief 형식.
			 */
			UINT format;

			/**
			 * @brief 글꼴.
			 */
			HFONT font;
		};

		/**
		 * @brief 너비를 반환합니다.
		 * @return 너비
		 */
		static int GetWidth();

		/**
		 * @brief 너비를 지정합니다.
		 * @param newWidth 너비
		 */
		static void SetWidth(int newWidth);

		/**
		 * @brief 높이를 반환합니다.
		 * @return 높이
		 */
		static int GetHeight();

		/**
		 * @brief 높이를 지정합니다.
		 * @param newHeight 높이
		 */
		static void SetHeight(int newHeight);

		/**
		 * @brief 변경된 창 크기에 맞춰 색상 버퍼, 깊이 버퍼 및 백 버퍼를 재할당합니다.
		 * @param newWidth 변경할 너비
		 * @param newHeight 변경할 높이
		 */
		static void Resize(int newWidth, int newHeight);

		/**
		 * @brief 다각형 모드를 지정합니다.
		 * @param newPolygonMode 다각형 모드
		 */
		static void SetPolygonMode(PolygonMode newPolygonMode);

		/**
		 * @brief 다각형 모드를 반환합니다.
		 * @return 다각형 모드
		 */
		[[nodiscard]] static PolygonMode GetPolygonMode();

		/**
		 * @brief 카메라를 지정합니다.
		 * @param[in] newCamera 렌더링 시점으로 사용할 카메라
		 */
		static void SetCamera(Camera* newCamera);

		/**
		 * @brief 카메라를 반환합니다.
		 * @return 카메라 포인터
		 */
		[[nodiscard]] static Camera* GetCamera();

		/**
		 * @brief 객체를 지정합니다.
		 * @param[in] newObject 변환 행렬 기준으로 사용할 객체
		 */
		static void SetObject(Object* newObject);

		/**
		 * @brief 객체를 반환합니다.
		 * @return 객체 포인터
		 */
		[[nodiscard]] static Object* GetObject();

		/**
		 * @brief 렌더링에 필요한 자원을 초기화합니다.
		 * @param[in] newOptions 옵션
		 * @return 후면 버퍼를 포함한 초기화 성공 여부
		 */
		static bool Initialize(const Options& newOptions);

		/**
		 * @brief 창에 연결한 렌더링 자원을 해제합니다.
		 */
		static void Terminate();

		/**
		 * @brief 대기 중인 그리기 명령을 비우고 색상·깊이 버퍼를 초기 상태로 되돌립니다.
		 */
		static void Reset();

		/**
		 * @brief 메시 그리기 명령을 렌더링 대기열에 추가합니다.
		 * @param[in] newMesh 그릴 메시
		 * @param[in] newColor 적용할 색상
		 */
		static void QueueMesh(Mesh* newMesh, const ColorRGBA& newColor);

		/**
		 * @brief 텍스트 출력 명령을 렌더링 대기열에 추가합니다.
		 * @param[in] newTextCommand 추가할 텍스트 명령
		 */
		static void QueueText(const TextCommand& newTextCommand);

		/**
		 * @brief 대기열의 메시·텍스트 명령을 래스터화해 백 버퍼를 화면에 표시합니다.
		 */
		static void Present();

	private:
		/**
		 * @brief 색상 버퍼의 픽셀 하나를 저장하는 데 필요한 바이트 수.
		 */
		static constexpr std::size_t BYTES_PER_PIXEL = 4;

		/**
		 * @brief 색상 버퍼의 픽셀 하나를 저장하는 데 필요한 비트 수.
		 */
		static constexpr std::size_t BITS_PER_PIXEL = BYTES_PER_PIXEL * 8;

		/**
		 * @brief 클립 공간에서 표시할 최소 깊이.
		 */
		static constexpr float CLIP_Z_NEAR = 0.0f;

		/**
		 * @brief 클립 공간에서 표시할 최대 깊이.
		 */
		static constexpr float CLIP_Z_FAR = 1.0f;

		/**
		 * @brief 옵션.
		 */
		static Options options;

		/**
		 * @brief 다각형 모드.
		 */
		static PolygonMode polygonMode;

		/**
		 * @brief 카메라.
		 */
		static Camera* camera;

		/**
		 * @brief 객체.
		 */
		static Object* object;

		/**
		 * @brief 창 장치 컨텍스트.
		 */
		static HDC windowDC;

		/**
		 * @brief 백 버퍼 장치 컨텍스트.
		 */
		static HDC backBufferDC;

		/**
		 * @brief 백 버퍼 비트맵.
		 */
		static HBITMAP backBufferBitmap;

		/**
		 * @brief 이전 백 버퍼 비트맵.
		 */
		static HGDIOBJ previousBackBufferBitmap;

		/**
		 * @brief 색상 버퍼 목록.
		 */
		static std::vector<unsigned int> colorBuffer;

		/**
		 * @brief 깊이 버퍼 목록.
		 */
		static std::vector<float> zBuffer;

		/**
		 * @brief 메시 명령 목록.
		 */
		static std::vector<MeshCommand> meshCommands;

		/**
		 * @brief 텍스트 명령 목록.
		 */
		static std::vector<TextCommand> textCommands;

		/**
		 * @brief 지정한 색상 성분을 8비트 값으로 변환해 정수 하나에 묶습니다.
		 * @param[in] newColor 픽셀 색상으로 변환할 적색·녹색·청색·불투명도 성분
		 * @return 불투명도·적색·녹색·청색을 상위 비트부터 저장한 32비트 색상
		 */
		static unsigned int ToPackedColor(const ColorRGBA& newColor);

		/**
		 * @brief 지정한 모서리에 대해 검사점의 상대 위치를 나타내는 부호 있는 값을 구합니다.
		 * @param ax 모서리 시작점의 가로 좌표
		 * @param ay 모서리 시작점의 세로 좌표
		 * @param bx 모서리 끝점의 가로 좌표
		 * @param by 모서리 끝점의 세로 좌표
		 * @param px 모서리 기준으로 검사할 점의 가로 좌표
		 * @param py 모서리 기준으로 검사할 점의 세로 좌표
		 * @return 모서리와 검사점이 만드는 부호 있는 넓이의 두 배
		 */
		static float EdgeFunction(float ax, float ay, float bx, float by, float px, float py);

		/**
		 * @brief 현재 창 크기에 맞춰 뒷면 버퍼를 다시 준비합니다.
		 * @return 후면 버퍼의 재생성 성공 여부
		 */
		static bool RecreateBackBuffer();

		/**
		 * @brief 메시 그리기 명령의 정점을 변환·투영해 프레임 버퍼에 래스터화합니다.
		 * @param[in] newMeshCommand 처리할 메시 명령
		 */
		static void RasterizeMeshCommand(const MeshCommand& newMeshCommand);

		/**
		 * @brief 정점 배열의 삼각형을 순차적으로 그립니다.
		 * @param[in] newVertices 정점 목록
		 */
		static void DrawTrianglesByArrays(std::span<const RasterVertex> newVertices);

		/**
		 * @brief 인덱스 목록으로 정점을 참조해 삼각형을 그립니다.
		 * @param[in] newVertices 정점 목록
		 * @param[in] newIndices 정점을 연결하는 인덱스 목록
		 */
		static void DrawTrianglesByElements(
			std::span<const RasterVertex>  newVertices,
			std::span<const std::uint32_t> newIndices);

		/**
		 * @brief 화면 좌표계의 두 점 사이에 깊이 테스트를 적용해 직선을 그립니다.
		 * @param x0 시작점 X 좌표
		 * @param y0 시작점 Y 좌표
		 * @param z0 시작점 깊이 값
		 * @param x1 끝점 X 좌표
		 * @param y1 끝점 Y 좌표
		 * @param z1 끝점 깊이 값
		 * @param newColor 적용할 32비트 패킹 색상
		 */
		static void DrawLineScreen(int x0, int y0, float z0, int x1, int y1, float z1, unsigned int newColor);

		/**
		 * @brief 화면 좌표계의 세 정점이 이루는 채워진 삼각형을 래스터화합니다.
		 * @param x0 첫 번째 정점 X 좌표
		 * @param y0 첫 번째 정점 Y 좌표
		 * @param z0 첫 번째 정점 깊이 값
		 * @param x1 두 번째 정점 X 좌표
		 * @param y1 두 번째 정점 Y 좌표
		 * @param z1 두 번째 정점 깊이 값
		 * @param x2 세 번째 정점 X 좌표
		 * @param y2 세 번째 정점 Y 좌표
		 * @param z2 세 번째 정점 깊이 값
		 * @param newColor 적용할 32비트 패킹 색상
		 */
		static void DrawTriangleFilledScreen(
			int          x0,
			int          y0,
			float        z0,
			int          x1,
			int          y1,
			float        z1,
			int          x2,
			int          y2,
			float        z2,
			unsigned int newColor);

		/**
		 * @brief 깊이 테스트를 거쳐 화면 좌표에 단일 픽셀을 그립니다.
		 * @param newX 픽셀 X 좌표
		 * @param newY 픽셀 Y 좌표
		 * @param newZ 픽셀 깊이 값
		 * @param newColor 적용할 32비트 패킹 색상
		 */
		static void DrawPixelScreen(int newX, int newY, float newZ, unsigned int newColor);
	};
}
