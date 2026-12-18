/**
 * @file
 * @brief HUD 게이지 액터를 선언합니다.
 */

#pragma once

#include <string>
#include <string_view>

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/UI.hpp"

#include "Transition.hpp"

/**
 * @class HudGaugeActor
 * @brief 채움 비율과 표시 전환을 관리하는 HUD 게이지를 제공합니다.
 */
class HudGaugeActor final : public TUK::Actor
{
public:
	using TUK::Actor::Actor;

	/**
	 * @brief 지정한 화면 행에 게이지 배경·채움·테두리와 선택적 라벨을 준비합니다.
	 * @param[in,out] assets 게이지 에셋을 불러올 서브시스템
	 * @param[in] row 화면 중앙 기준 게이지 행
	 * @param[in] fillColor 채움 레이어의 초기 색상
	 * @param[in] labelText 표시할 라벨, 비어 있으면 라벨을 생략
	 * @param[in] extraOffsetY 행 위치에 추가할 세로 오프셋
	 * @return 필수 게이지 에셋을 모두 불러왔으면 참
	 */
	[[nodiscard]] bool Initialize(
		TUK::AssetSubsystem* assets,
		TUK::USize row,
		const TUK::ColorRGBA<TUK::F32>& fillColor,
		std::string_view labelText,
		TUK::F32 extraOffsetY);

	/**
	 * @brief 남은 대기 시간에 맞춰 채움 비율과 표시 상태를 갱신합니다.
	 * @param[in] remainingSeconds 남은 대기 시간
	 * @param[in] totalDuration 전체 대기 시간
	 */
	void Update(TUK::F32 remainingSeconds, TUK::F32 totalDuration);

	/**
	 * @brief 채움 폭을 갱신하고 게이지를 표시합니다.
	 * @param[in] ratio 0과 1 사이의 채움 비율
	 */
	void UpdateRatio(TUK::F32 ratio) const noexcept;

	/**
	 * @brief 표시 전환의 진행에 맞춰 레이어 불투명도를 갱신합니다.
	 * @param[in,out] context 전환 시간을 조회할 시스템 컨텍스트
	 */
	void UpdateTransition(TUK::SystemContext& context);

	/**
	 * @brief 표시 전환의 현재 상태를 반환합니다.
	 * @return 게이지의 표시 전환 상태
	 */
	[[nodiscard]] TransitionState GetTransitionState() const noexcept;

	/**
	 * @brief 표시하거나 숨기는 전환을 시작합니다.
	 * @param[in] active 표시하려면 참
	 */
	void SetActive(bool active) noexcept;

	/**
	 * @brief 게이지 라벨의 문구를 설정합니다.
	 * @param[in] text 표시할 문구
	 */
	void SetLabel(std::string_view text);

	/**
	 * @brief 채움 레이어의 색상을 설정합니다.
	 * @param[in] color 새 채움 색상
	 */
	void SetFillColor(const TUK::ColorRGBA<TUK::F32>& color) noexcept;

private:
	/**
	 * @brief 채움 텍스처에서 불투명 영역이 시작하는 가로 비율.
	 */
	static constexpr TUK::F32 INNER_LEFT_RATIO = 9.0f / 512.0f;

	/**
	 * @brief 게이지의 가로 크기(픽셀).
	 */
	static constexpr TUK::F32 GAUGE_WIDTH = 256.0f;

	/**
	 * @brief 게이지의 세로 크기(픽셀).
	 */
	static constexpr TUK::F32 GAUGE_HEIGHT = 32.0f;

	/**
	 * @brief 게이지 배경의 기본 불투명도.
	 */
	static constexpr TUK::F32 GAUGE_BACKGROUND_OPACITY = 0.78f;

	/**
	 * @brief 지정한 텍스처와 색상으로 게이지 이미지 레이어를 생성합니다.
	 * @param[in] suffix 레이어 이름 접미사
	 * @param[in] texture 레이어에 사용할 텍스처
	 * @param[in] material 이미지를 그릴 머티리얼
	 * @param[in] color 레이어에 적용할 색상
	 * @return 생성한 이미지 위젯
	 */
	[[nodiscard]] TUK::ImageWidget* CreateLayer(
		std::string_view suffix,
		const TUK::TextureAsset* texture,
		const TUK::MaterialAsset* material,
		const TUK::ColorRGBA<TUK::F32>& color);

	/**
	 * @brief 모든 게이지 레이어의 표시 상태를 설정합니다.
	 * @param[in] visible 표시하려면 참
	 */
	void SetVisible(bool visible) const noexcept;

	/**
	 * @brief 게이지 배경 레이어.
	 */
	TUK::ImageWidget* background = nullptr;

	/**
	 * @brief 진행률에 따라 폭이 변하는 채움 레이어.
	 */
	TUK::ImageWidget* fill = nullptr;

	/**
	 * @brief 게이지의 외곽 테두리.
	 */
	TUK::ImageWidget* frame = nullptr;

	/**
	 * @brief 게이지 상단에 배치하는 선택적 라벨.
	 */
	TUK::TextWidget* label = nullptr;

	/**
	 * @brief 마지막으로 지정한 라벨 문구.
	 */
	std::string labelText;

	/**
	 * @brief 화면 좌표에서 게이지의 왼쪽 끝.
	 */
	TUK::F32 left = -GAUGE_WIDTH * 0.5f;

	/**
	 * @brief 화면 좌표에서 게이지의 세로 중심.
	 */
	TUK::F32 centerY = 0.0f;

	/**
	 * @brief 채움 레이어의 기본 불투명도.
	 */
	TUK::F32 fillOpacity = 1.0f;

	/**
	 * @brief 게이지의 표시 전환.
	 */
	Transition transition;
};
