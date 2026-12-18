/**
 * @file
 * @brief 월드 교체 중 암전과 로딩 문구를 표시하는 인터페이스를 선언합니다.
 */

#pragma once

#include <filesystem>
#include <optional>

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"
#include "Framework/Graphics.hpp"

#include "Transition.hpp"

namespace TUK
{
	class AssetSubsystem;
}

/**
 * @class WorldTransition
 * @brief 월드 교체 중 암전과 로딩 문구 표시 기능을 제공합니다.
 */
class WorldTransition : public Transition
{
public:
	WorldTransition();

	/**
	 * @brief 암전과 로딩 문구의 재생 상태를 초기화합니다.
	 */
	void Reset() noexcept override;

	/**
	 * @brief 새 월드의 자원 준비가 끝났음을 기록합니다.
	 * @note 로딩 문구를 표시했다면 최소 표시 시간이 지난 뒤 암전을 해제합니다.
	 */
	void EnterComplete();

	/**
	 * @brief 월드 퇴장이 시작되면 화면을 서서히 어둡게 합니다.
	 */
	void Exit();

	/**
	 * @brief 이전 월드의 퇴장이 끝나면 암전을 유지합니다.
	 */
	void ExitComplete();

	/**
	 * @brief 화면과 로딩 문구의 페이드 및 최소 표시 시간을 갱신합니다.
	 * @param[in,out] context 해당 프레임의 시스템 컨텍스트
	 */
	void UpdateOverlay(TUK::SystemContext& context);

	/**
	 * @brief 로딩 문구의 등장 애니메이션이 끝났는지 확인합니다.
	 * @return 완전히 암전된 상태에서 문구가 최대 불투명도에 도달했으면 참
	 */
	[[nodiscard]] bool IsLoadingLogoFullyVisible() const noexcept;

	/**
	 * @brief 월드 렌더링 뒤 활성 렌더 타깃에 암전과 로딩 문구를 그립니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void Render(TUK::SystemContext& context) const;

	/**
	 * @brief 화면 전환 페이드가 현재 진행 중인지 확인합니다.
	 * @return 해당 전환의 진행 여부
	 */
	[[nodiscard]] bool IsActive() const noexcept;

	/**
	 * @brief 월드 전환 중 화면을 가리는 페이드 색상을 반환합니다.
	 * @return 페이드 색상 참조
	 */
	[[nodiscard]] const TUK::ColorRGBA<TUK::F32>& GetFadeColor() const noexcept;

	/**
	 * @brief 지정한 색으로 월드 전환 중 화면을 가릴 색을 설정합니다.
	 * @param[in] value 월드 전환 중 화면을 덮을 색
	 */
	void SetFadeColor(const TUK::ColorRGBA<TUK::F32>& value) noexcept;

private:
	/**
	 * @brief 로딩 문구의 재생과 표시 시간 및 새 월드의 준비 상태를 초기화합니다.
	 */
	void ResetLoadingLogo() noexcept;

	/**
	 * @brief 활성 렌더 타깃을 가리거나 지정한 불투명도로 페이드를 합성합니다.
	 * @param[in,out] assets 현재 프레임에서 사용하는 에셋 서브시스템
	 * @param[in,out] commandBuffer 페이드를 그리는 명령 버퍼
	 * @param[in] bounds 활성 렌더 타깃의 전체 영역
	 * @param[in] opacity 현재 페이드의 진행률
	 */
	void RenderBlackout(
		TUK::AssetSubsystem* assets,
		TUK::GPUCommandBuffer& commandBuffer,
		const D3D12_RECT& bounds,
		TUK::F32 opacity) const;

	/**
	 * @brief 암전 위에 로딩 문구를 중앙 정렬하여 그립니다.
	 * @param[in,out] assets 현재 프레임에서 사용하는 에셋 서브시스템
	 * @param[in,out] commandBuffer 페이드와 로딩 문구를 그리는 명령 버퍼
	 * @param[in] viewportSize 활성 렌더 타깃 크기
	 * @param[in] opacity 로딩 문구의 불투명도
	 */
	void RenderLoadingLogo(
		TUK::AssetSubsystem* assets,
		TUK::GPUCommandBuffer& commandBuffer,
		const TUK::Vector2D<TUK::F32>& viewportSize,
		TUK::F32 opacity) const;

	/**
	 * @brief 화면 전환 페이드 렌더링에 사용할 머티리얼 파일 경로.
	 */
	std::filesystem::path materialPath = "Content/Materials/WorldTransition.tukmat";

	/**
	 * @brief 월드 전환 중 화면을 가릴 색상.
	 */
	TUK::ColorRGBA<TUK::F32> fadeColor{ 0.0f, 0.0f, 0.0f, 1.0f };

	/**
	 * @brief 로딩 문구가 서서히 나타나는 애니메이션.
	 */
	Transition loadingLogo;

	/**
	 * @brief 로딩 문구의 점(`...` → `.` → `..`) 반복 애니메이션 재생 상태.
	 */
	TUK::AnimationPlayback loadingDotPlayback;

	/**
	 * @brief 로딩 문구가 완전히 표시된 뒤 경과한 시간(초).
	 * @note 값이 없으면 문구가 처음 완전히 표시된 프레임 이후의 갱신을 기다립니다.
	 */
	std::optional<TUK::F32> loadingLogoVisibleTime;

	/**
	 * @brief 새 월드의 자원 준비 완료 여부.
	 */
	bool isWorldReady = false;
};

inline bool WorldTransition::IsActive() const noexcept
{
	return GetProgress() > 0.0f || GetState() == TransitionState::OPEN;
}

inline const TUK::ColorRGBA<TUK::F32>& WorldTransition::GetFadeColor() const noexcept
{
	return fadeColor;
}

inline void WorldTransition::SetFadeColor(const TUK::ColorRGBA<TUK::F32>& value) noexcept
{
	fadeColor = value;
}
