/**
 * @file
 * @brief 카메라, 오브젝트, 머티리얼 및 조명 등 렌더링에 사용하는 셰이더 상수 레이아웃을 선언합니다.
 */

#pragma once

#include <cstddef>

#include "../Core/Types.hpp"

#include "../Math/ColorRGBA.hpp"
#include "../Math/Matrix4x4.hpp"
#include "../Math/Vector2D.hpp"
#include "../Math/Vector3D.hpp"
#include "../Math/Vector4D.hpp"

namespace TUK
{
	/**
	 * @struct LightConstants
	 * @brief 광원 하나를 셰이더에 전달하는 공통 상수 레이아웃을 정의합니다.
	 */
	struct LightConstants final
	{
		/**
		 * @brief 루트 서명의 광원 배열 바인딩 슬롯 번호.
		 */
		static constexpr U32 ROOT_SLOT = 6;

		/**
		 * @brief 셰이더의 광원 상수 버퍼 레지스터 번호.
		 */
		static constexpr U32 SHADER_REGISTER = 4;

		/**
		 * @brief 상수 버퍼가 담는 최대 광원 수.
		 * @note 첫 슬롯에는 주 방향광을 배치합니다.
		 */
		static constexpr U32 MAX_LIGHT_COUNT = 17;

		/**
		 * @brief 광원의 위치.
		 * @note 점광원은 상수 버퍼에 쓸 때 월드 공간에서 뷰 공간으로 변환합니다.
		 */
		Vector3D<F32> position{};

		/**
		 * @brief 점광원의 유효 범위.
		 */
		F32 range = 0.0f;

		/**
		 * @brief 빛이 진행하는 월드 방향.
		 */
		Vector3D<F32> direction{};

		/**
		 * @brief 광원 색상에 곱하는 밝기 배율.
		 */
		F32 intensity = 1.0f;

		/**
		 * @brief 밝기 배율을 적용하기 전의 광원 색상.
		 */
		ColorRGBA<F32> color = ColorRGBA<F32>::GetWhite();

		/**
		 * @brief 주 방향광과 함께 적용할 주변광 색상.
		 */
		ColorRGBA<F32> ambientColor{};
	};

	/**
	 * @struct CameraConstants
	 * @brief 뷰 행렬과 투영 행렬을 셰이더에 전달하는 상수 레이아웃을 정의합니다.
	 */
	struct CameraConstants final
	{
		/**
		 * @brief 루트 서명의 바인딩 슬롯 번호.
		 */
		static constexpr U32 ROOT_SLOT = 0;

		/**
		 * @brief 월드 좌표를 카메라 공간으로 변환하는 뷰 행렬.
		 */
		Matrix4x4<F32> view{};

		/**
		 * @brief 카메라 공간 좌표를 클립 공간으로 변환하는 투영 행렬.
		 */
		Matrix4x4<F32> projection{};
	};

	/**
	 * @struct ObjectConstants
	 * @brief 개별 객체의 월드 행렬을 셰이더에 전달하는 상수 레이아웃을 정의합니다.
	 */
	struct alignas(16) ObjectConstants final
	{
		/**
		 * @brief 루트 서명의 바인딩 슬롯 번호.
		 */
		static constexpr U32 ROOT_SLOT = 1;

		/**
		 * @brief 오브젝트의 로컬 좌표를 월드 좌표로 변환하는 행렬.
		 */
		Matrix4x4<F32> world{};

		/**
		 * @brief 스크롤을 적용할 두 UV 띠의 V 범위.
		 */
		Vector4D<F32> textureScrollBands{};

		/**
		 * @brief 지정한 UV 띠에 적용할 U 방향 오프셋.
		 */
		F32 textureScrollOffset = 0.0f;

		/**
		 * @brief 테셀레이션 분할 판정에 사용하는 화면 중앙 비율.
		 */
		F32 tessellationFrustumScale = 1.0f;

		/**
		 * @brief 원본 지형의 가로·세로 표본 수, 셀 크기와 높이 배율.
		 */
		alignas(16) Vector4D<F32> terrainGrid{};
	};

	// LitInput.hlsli의 b1 상수 버퍼와 같은 오프셋을 유지합니다.
	static_assert(alignof(ObjectConstants) == 16);
	static_assert(offsetof(ObjectConstants, world) == 0);
	static_assert(offsetof(ObjectConstants, textureScrollBands) == 64);
	static_assert(offsetof(ObjectConstants, textureScrollOffset) == 80);
	static_assert(offsetof(ObjectConstants, tessellationFrustumScale) == 84);
	static_assert(offsetof(ObjectConstants, terrainGrid) == 96);
	static_assert(sizeof(ObjectConstants) == 112);

	/**
	 * @struct MaterialConstants
	 * @brief 표면 색상, 거칠기, 금속도와 텍스처 플래그를 셰이더에 전달하는 상수 레이아웃을 정의합니다.
	 */
	struct alignas(16) MaterialConstants final
	{
		/**
		 * @brief 루트 서명의 바인딩 슬롯 번호.
		 */
		static constexpr U32 ROOT_SLOT = 2;

		/**
		 * @brief 조명을 적용하기 전 표면의 기본 색상.
		 */
		ColorRGBA<F32> baseColor{};

		/**
		 * @brief 표면 스스로 발광하는 색상.
		 */
		ColorRGBA<F32> emissiveColor{};

		/**
		 * @brief 머티리얼 표면의 금속성.
		 */
		F32 metallic = 0.0f;

		/**
		 * @brief 반사광이 퍼지는 정도.
		 */
		F32 roughness = 0.0f;

		/**
		 * @brief 바인딩된 머티리얼 텍스처 슬롯을 나타내는 비트 마스크.
		 */
		U32 textureMask = 0;

		/**
		 * @brief 16바이트 상수 버퍼 정렬을 맞추기 위한 패딩.
		 */
		F32 padding = 0.0f;

		/**
		 * @brief 비금속 표면의 정반사 색상.
		 */
		ColorRGBA<F32> specularColor{};
	};

	/**
	 * @struct SkyboxConstants
	 * @brief 스카이박스의 색상과 큐브맵 방향을 정의합니다.
	 */
	struct alignas(16) SkyboxConstants final
	{
		/**
		 * @brief 루트 서명의 바인딩 슬롯 번호.
		 */
		static constexpr U32 ROOT_SLOT = 2;

		/**
		 * @brief 스카이박스 큐브맵 샘플에 곱할 색상.
		 */
		ColorRGBA<F32> color{ 1.0f, 1.0f, 1.0f, 1.0f };

		/**
		 * @brief 월드 공간 시선 방향을 스카이박스의 로컬 공간으로 바꾸는 단위 쿼터니언.
		 */
		Vector4D<F32> worldToSkyRotation{ 0.0f, 0.0f, 0.0f, 1.0f };
	};

	/**
	 * @struct ImageUIConstants
	 * @brief 뷰포트 크기와 사용자 인터페이스 이미지의 색상 값을 정의합니다.
	 */
	struct alignas(16) ImageUIConstants final
	{
		/**
		 * @brief 루트 서명의 바인딩 슬롯 번호.
		 */
		static constexpr U32 ROOT_SLOT = 2;

		/**
		 * @brief 픽셀 좌표를 정규화 장치 좌표로 변환하기 위한 뷰포트 너비와 높이.
		 */
		Vector2D<F32> viewportSize{};

		/**
		 * @brief 16바이트 상수 버퍼 정렬을 맞추기 위한 패딩.
		 */
		Vector2D<F32> padding{};

		/**
		 * @brief UI 이미지 텍스처에 곱할 색상.
		 */
		ColorRGBA<F32> color{ 1.0f, 1.0f, 1.0f, 1.0f };
	};

	/**
	 * @struct TextUIConstants
	 * @brief 텍스트 글리프의 화면 좌표, 아틀라스 좌표와 색상 값을 정의합니다.
	 */
	struct alignas(16) TextUIConstants final
	{
		/**
		 * @brief 루트 서명의 바인딩 슬롯 번호.
		 */
		static constexpr U32 ROOT_SLOT = 2;

		/**
		 * @brief 픽셀 좌표를 정규화 장치 좌표로 변환하기 위한 뷰포트 너비와 높이.
		 */
		Vector2D<F32> viewportSize{};

		/**
		 * @brief 16바이트 상수 버퍼 정렬을 맞추기 위한 패딩.
		 */
		Vector2D<F32> padding{};

		/**
		 * @brief 화면 공간에서 글리프가 배치될 사각형 좌표와 크기.
		 */
		Vector4D<F32> glyphRect{};

		/**
		 * @brief 글꼴 아틀라스에서 글리프를 샘플링할 UV 사각형 범위.
		 */
		Vector4D<F32> glyphUV{};

		/**
		 * @brief 글리프 렌더링에 적용할 텍스트 색상.
		 */
		ColorRGBA<F32> textColor{};
	};

	/**
	 * @struct TerrainConstants
	 * @brief 지형 셰이더가 사용하는 루트 상수 슬롯을 정의합니다.
	 */
	struct alignas(16) TerrainConstants final
	{
		/**
		 * @brief 루트 서명의 바인딩 슬롯 번호.
		 */
		static constexpr U32 ROOT_SLOT = 2;
	};

	/**
	 * @struct BillboardConstants
	 * @brief 빌보드 크기와 스프라이트 시트의 프레임 선택 정보를 정의합니다.
	 */
	struct alignas(16) BillboardConstants final
	{
		/**
		 * @brief 루트 서명의 바인딩 슬롯 번호.
		 */
		static constexpr U32 ROOT_SLOT = 2;

		/**
		 * @brief 월드 공간 기준 빌보드 사각형의 가로·세로 크기.
		 */
		Vector2D<F32> size{ 1.0f, 1.0f };

		/**
		 * @brief 스프라이트 시트에서 표시할 프레임의 0 기반 인덱스.
		 */
		U32 frameIndex = 0;

		/**
		 * @brief 스프라이트 시트의 가로 프레임 칸 수.
		 */
		U32 columns = 1;

		/**
		 * @brief 스프라이트 시트의 세로 프레임 칸 수.
		 */
		U32 rows = 1;

		/**
		 * @brief 16바이트 상수 버퍼 정렬을 맞추기 위한 패딩.
		 */
		Vector3D<F32> padding{};

		/**
		 * @brief 빌보드 텍스처에 곱할 색상.
		 */
		ColorRGBA<F32> color{ 1.0f, 1.0f, 1.0f, 1.0f };
	};
}
