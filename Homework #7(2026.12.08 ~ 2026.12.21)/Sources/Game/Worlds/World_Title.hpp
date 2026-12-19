/**
 * @file
 * @brief 타이틀 메뉴와 플레이어 기체 미리보기 인터페이스를 선언합니다.
 */

#pragma once

#include <array>
#include <optional>
#include <string>
#include <string_view>

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/Math.hpp"
#include "Framework/UI.hpp"

class DirectionalLightActor;

/**
 * @class World_Title
 * @brief 타이틀 메뉴와 플레이어 기체 미리보기를 제공합니다.
 */
class World_Title : public TUK::WorldBase
{
public:
	TUK_WORLD;

	/**
	 * @brief 해당 월드에 들어갈 때 호출됩니다.
	 * @param[in,out] context 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnEnter(TUK::SystemContext& context) override;

	/**
	 * @brief 매 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
	 * @param[in,out] context 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnLateUpdate(TUK::SystemContext& context) override;

private:
	/**
	 * @struct MenuEntry
	 * @brief 타이틀 메뉴 항목 하나의 위젯과 배치 정보를 정의합니다.
	 */
	struct MenuEntry final
	{
		/**
		 * @brief 메뉴 텍스트를 표시하는 위젯.
		 */
		TUK::TextWidget* widget = nullptr;

		/**
		 * @brief 활성 상태 글꼴 크기 기준 텍스트 폭(픽셀).
		 */
		TUK::F32 activeTextWidth = 0.0f;

		/**
		 * @brief 화면 중앙 기준 세로 중심 좌표(픽셀).
		 */
		TUK::F32 rowCenter = 0.0f;
	};

	/**
	 * @brief 낮·밤 큐브맵과 구름 레이어를 타이틀 구도에 맞춰 배치합니다.
	 */
	void CreateSkyboxes();

	/**
	 * @brief 화면 크기에 맞춰 타이틀 텍스트와 메뉴를 배치합니다.
	 * @param[in,out] assets 글꼴과 머티리얼을 불러올 서브시스템
	 * @param[in] clientSize 타이틀을 표시할 클라이언트 영역의 크기
	 */
	void CreateMenuLayout(TUK::AssetSubsystem* assets, const TUK::Vector2D<TUK::I32>& clientSize);

	/**
	 * @brief 배치된 메뉴에 미리보기, 레벨 시작과 종료 동작을 연결합니다.
	 */
	void BindMenuEvents();

	/**
	 * @brief 공통 글꼴과 머티리얼을 적용한 타이틀 텍스트 위젯을 생성합니다.
	 * @param[in] fontTexture 글꼴 아틀라스 텍스처
	 * @param[in] font 비트맵 글꼴 에셋
	 * @param[in] textMaterial 텍스트 머티리얼
	 * @param[in] name 액터 이름
	 * @param[in] label 표시할 문자열
	 * @param[in] position 화면 중앙 기준 위치
	 * @param[in] size 픽셀 크기
	 * @param[in] fontSize 글꼴 크기
	 * @param[in] alignment 가로 정렬
	 * @param[in] color 텍스트 색상
	 * @return 생성된 텍스트 위젯 포인터
	 */
	[[nodiscard]] TUK::TextWidget* CreateMenuText(
		const TUK::TextureAsset*        fontTexture,
		const TUK::BitmapFontAsset*     font,
		const TUK::MaterialAsset*       textMaterial,
		std::string_view                name,
		std::string                     label,
		const TUK::Vector2D<TUK::F32>&  position,
		const TUK::Vector2D<TUK::F32>&  size,
		TUK::F32                        fontSize,
		TUK::TextHorizontalAlignment    alignment,
		const TUK::ColorRGBA<TUK::F32>& color = TUK::ColorRGBA<TUK::F32>::GetWhite());

	/**
	 * @brief 우측 정렬된 메뉴 버튼 항목 하나를 생성합니다.
	 * @param[in] fontTexture 글꼴 아틀라스 텍스처
	 * @param[in] font 비트맵 글꼴 에셋
	 * @param[in] textMaterial 텍스트 머티리얼
	 * @param[in] name 액터 이름
	 * @param[in] label 버튼 문구
	 * @param[in] rowCenter 세로 중심 좌표
	 * @return 생성된 메뉴 항목 정보
	 */
	[[nodiscard]] MenuEntry CreateMenuEntry(
		const TUK::TextureAsset*    fontTexture,
		const TUK::BitmapFontAsset* font,
		const TUK::MaterialAsset*   textMaterial,
		std::string_view            name,
		std::string                 label,
		TUK::F32                    rowCenter);

	/**
	 * @brief 선택된 메뉴의 글꼴 크기와 지시자 위치를 갱신합니다.
	 * @param[in] activeIndex 선택된 기체 메뉴 인덱스
	 */
	void ActivateMenuEntry(TUK::USize activeIndex);

	/**
	 * @brief 미리보기 기체와 대응하는 메뉴 항목을 선택합니다.
	 * @param[in] selectAircraft 헬기 미리보기를 선택하려면 참
	 */
	void SelectPreview(bool selectAircraft);

	/**
	 * @brief 양쪽 착륙 스키드의 메시 바닥을 기준으로 헬기의 지면 접촉 높이를 맞춥니다.
	 * @param[in,out] aircraft 전시용 헬기의 루트 액터
	 * @param[in] terrain 착륙 스키드가 닿을 지형
	 */
	void PlaceAircraftOnTerrain(TUK::Actor* aircraft, const TUK::Terrain* terrain) const;

	/**
	 * @brief 전시 모델을 구성하는 액터 계층 전체의 표시 상태를 재귀 설정합니다.
	 * @param[in,out] root 전시 모델 계층의 루트 변환
	 * @param[in] visible 모델을 표시할지 여부
	 */
	void SetDisplayModelVisible(TUK::Transform* root, bool visible) const;

	/**
	 * @brief 전환 진행도에 따라 하늘과 지면 및 조명을 갱신합니다.
	 * @param[in] nightBlend 낮에서 밤으로 진행한 비율
	 */
	void ApplyEnvironment(TUK::F32 nightBlend);

	/**
	 * @brief 지면 가까이에서 기체를 비추는 카메라의 변환.
	 */
	TUK::Transform* cameraTransform = nullptr;

	/**
	 * @brief 낮·밤 하늘 위에 합성할 구름 레이어의 렌더러.
	 */
	TUK::SkyboxRenderer* cloudSkybox = nullptr;

	/**
	 * @brief 전환 중 암석과 초지 텍스처를 교차 블렌딩하는 지면 렌더러.
	 */
	TUK::MeshRenderer* terrainRenderer = nullptr;

	/**
	 * @brief 낮하늘 위에 합성할 밤하늘 렌더러.
	 */
	TUK::SkyboxRenderer* nightSkybox = nullptr;

	/**
	 * @brief 밤 전환 비율을 적용할 달 레이어.
	 */
	TUK::SkyboxRenderer* moonSkybox = nullptr;

	/**
	 * @brief 기체와 지형을 비추는 방향광.
	 */
	DirectionalLightActor* titleLight = nullptr;

	/**
	 * @brief 월드 공간에서 해를 향하는 단위 방향.
	 */
	TUK::Vector3D<TUK::F32> sunDirection;

	/**
	 * @brief 월드 공간에서 달을 향하는 단위 방향.
	 */
	TUK::Vector3D<TUK::F32> moonDirection;

	/**
	 * @brief 전차 전시 모델의 루트 변환.
	 */
	TUK::Transform* tankTransform = nullptr;

	/**
	 * @brief 헬기 전시 모델의 루트 변환.
	 */
	TUK::Transform* aircraftTransform = nullptr;

	/**
	 * @brief 현재 선택된 메뉴 옆에 표시할 지시자 위젯.
	 */
	TUK::TextWidget* indicatorWidget = nullptr;

	/**
	 * @brief 타이틀 메뉴 항목 목록(전차, 헬기, 종료 순).
	 */
	std::array<MenuEntry, 3> menuEntries{};

	/**
	 * @brief 우측 여백을 제외한 메뉴 정렬 기준 X 좌표.
	 */
	TUK::F32 menuRightEdge = 0.0f;

	/**
	 * @brief 클릭으로 선택된 기체 메뉴의 인덱스.
	 */
	std::optional<TUK::USize> selectedMenuIndex;

	/**
	 * @brief 다시 선택한 버튼의 깜빡임이 시작된 뒤 경과한 시간(초).
	 */
	std::optional<TUK::F32> menuConfirmTime;

	/**
	 * @brief 카메라를 한 바퀴 돌리는 전환의 진행 비율.
	 */
	TUK::F32 turnProgress = 1.0f;

	/**
	 * @brief 현재 미리보기 대상으로 헬기를 선택했는지 여부.
	 */
	bool isAircraftSelected = false;

	/**
	 * @brief 전시 위치에 현재 헬기를 표시하는지 여부.
	 */
	bool isAircraftVisible = false;

	/**
	 * @brief 진행 중인 회전이 헬기 전시로 이어지는지 여부.
	 */
	bool isTurnToAircraft = false;
};
