/**
 * @file
 * @brief 미니맵 카메라와 좌표 표시를 관리하는 컴포넌트를 선언합니다.
 */

#pragma once

#include <array>
#include <string_view>

#include "Framework/Actors.hpp"
#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"
#include "Framework/UI.hpp"

/**
 * @class MinimapCameraController
 * @brief 플레이어를 따라가는 미니맵 카메라와 좌표 표시를 제공합니다.
 */
class MinimapCameraController final : public TUK::ComponentBase
{
public:
	using TUK::ComponentBase::ComponentBase;

	/**
	 * @brief 미니맵 카메라와 좌표 라벨을 구성합니다.
	 * @param[in] context 디스플레이를 조회할 시스템 컨텍스트
	 * @param[in,out] assets 좌표 글꼴과 머티리얼을 불러올 서브시스템
	 */
	void Initialize(const TUK::SystemContext& context, TUK::AssetSubsystem* assets);

	/**
	 * @brief 플레이어 위치에서 미니맵 카메라와 좌표 라벨을 갱신합니다.
	 * @param[in] context 디스플레이를 조회할 시스템 컨텍스트
	 */
	void Refresh(const TUK::SystemContext& context);

	/**
	 * @brief 기본 크기와 확대 크기를 전환하고 즉시 적용합니다.
	 * @param[in] context 디스플레이를 조회할 시스템 컨텍스트
	 */
	void ToggleExpanded(const TUK::SystemContext& context);

	/**
	 * @brief 미니맵을 그리는 카메라를 반환합니다.
	 * @return 초기화된 미니맵 카메라
	 */
	[[nodiscard]] const TUK::Camera* GetCamera() const noexcept;

private:
	/**
	 * @brief 미니맵에 표시하는 좌표 축의 순서와 이름.
	 */
	static constexpr std::array<std::string_view, 3> MINIMAP_AXIS_LABELS{ "X:", "Y:", "Z:" };

	/**
	 * @brief 미니맵 카메라의 월드 높이.
	 */
	static constexpr TUK::F32 CAMERA_HEIGHT = 450.0f;

	/**
	 * @brief 기본 크기에서 카메라가 표시하는 월드 범위.
	 */
	static constexpr TUK::F32 MINIMAP_ORTHO_SIZE = 240.0f;

	/**
	 * @brief 미니맵을 그리는 직교 카메라.
	 */
	TUK::Camera* minimapCamera = nullptr;

	/**
	 * @brief 미니맵 좌표의 축 이름.
	 */
	std::array<TUK::TextView*, MINIMAP_AXIS_LABELS.size()> minimapCoordinateLabels{};

	/**
	 * @brief 미니맵 좌표의 수치.
	 */
	std::array<TUK::TextView*, MINIMAP_AXIS_LABELS.size()> minimapCoordinateValues{};

	/**
	 * @brief 미니맵을 확대했는지 나타내는 상태.
	 */
	bool isMinimapExpanded = false;
};
