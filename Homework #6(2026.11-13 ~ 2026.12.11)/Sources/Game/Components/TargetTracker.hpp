/**
 * @file
 * @brief 탐지 거리와 해제 거리를 기준으로 추적 대상 엔티티를 유지·갱신하는 인터페이스를 선언합니다.
 */

#pragma once

#include <algorithm>
#include <string>
#include <string_view>
#include <utility>

#include "Framework/Core.hpp"
#include "Framework/Objects.hpp"

/**
 * @class TargetTracker
 * @brief 탐지 거리와 해제 거리를 기준으로 추적 대상 엔티티를 유지·갱신하는 기능을 제공합니다.
 */
class TargetTracker final : public TUK::Component
{
public:
	using Component::Component;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnUpdate([[maybe_unused]] TUK::SystemContext& context) override;

	/**
	 * @brief 현재 추적 중인 표적이 월드에서 유효하면 반환합니다.
	 * @return 유효한 표적 엔티티 포인터
	 * @retval nullptr 추적 중인 표적이 없거나 비활성 상태인 경우
	 */
	[[nodiscard]] TUK::Entity* GetTarget() const noexcept;

	/**
	 * @brief 추적 대상을 직접 지정합니다.
	 * @param[in] value 새로 설정할 표적 엔티티
	 */
	void SetTarget(TUK::Entity* value) noexcept;

	/**
	 * @brief 표적 탐지 거리를 반환합니다.
	 * @return 표적 탐지 거리
	 */
	[[nodiscard]] TUK::F32 GetDetectionRange() const noexcept;

	/**
	 * @brief 표적 탐지 거리를 설정합니다.
	 * @param[in] value 새로 설정할 표적 탐지 거리
	 */
	void SetDetectionRange(TUK::F32 value) noexcept;

	/**
	 * @brief 표적 추적 해제 거리를 반환합니다.
	 * @return 표적 추적 해제 거리
	 */
	[[nodiscard]] TUK::F32 GetReleaseRange() const noexcept;

	/**
	 * @brief 표적 추적 해제 거리를 설정합니다.
	 * @param[in] value 새로 설정할 표적 추적 해제 거리
	 */
	void SetReleaseRange(TUK::F32 value) noexcept;

	/**
	 * @brief 추적할 표적 엔티티의 태그를 반환합니다.
	 * @return 추적 대상 태그
	 */
	[[nodiscard]] std::string_view GetTargetTag() const noexcept;

	/**
	 * @brief 추적할 표적 엔티티의 태그를 설정합니다.
	 * @param[in] value 새로 설정할 추적 대상 태그
	 */
	void SetTargetTag(std::string value) noexcept;

private:
	/**
	 * @brief 새 표적을 포착할 최대 거리.
	 */
	TUK::F32 detectionRange = 0.0f;

	/**
	 * @brief 추적 중인 표적을 유지할 최대 거리.
	 */
	TUK::F32 releaseRange = 0.0f;

	/**
	 * @brief 유지하거나 새로 포착할 표적 엔티티의 태그.
	 */
	std::string targetTag = "Player";

	/**
	 * @brief 현재 추적 중인 표적 엔티티.
	 */
	TUK::Entity* target = nullptr;
};

inline void TargetTracker::SetTarget(TUK::Entity* value) noexcept
{
	target = value;
}

inline TUK::F32 TargetTracker::GetDetectionRange() const noexcept
{
	return detectionRange;
}

inline void TargetTracker::SetDetectionRange(TUK::F32 value) noexcept
{
	detectionRange = std::max(0.0f, value);
}

inline TUK::F32 TargetTracker::GetReleaseRange() const noexcept
{
	return releaseRange;
}

inline void TargetTracker::SetReleaseRange(TUK::F32 value) noexcept
{
	releaseRange = std::max(0.0f, value);
}

inline std::string_view TargetTracker::GetTargetTag() const noexcept
{
	return targetTag;
}

inline void TargetTracker::SetTargetTag(std::string value) noexcept
{
	targetTag = std::move(value);
}
