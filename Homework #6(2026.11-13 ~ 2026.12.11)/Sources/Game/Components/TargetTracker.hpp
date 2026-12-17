/**
 * @file
 * @brief 탐지 거리와 해제 거리를 기준으로 추적 대상 액터를 유지·갱신하는 인터페이스를 선언합니다.
 */

#pragma once

#include <algorithm>
#include <string>
#include <string_view>
#include <utility>

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"

#ifdef _DEBUG
namespace TUK
{
	class MaterialAsset;
}
#endif

/**
 * @class TargetTracker
 * @brief 탐지 거리와 해제 거리를 기준으로 추적 대상 액터를 유지·갱신하는 기능을 제공합니다.
 */
class TargetTracker final : public TUK::ComponentBase
{
public:
	using ComponentBase::ComponentBase;

	/**
	 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnUpdate([[maybe_unused]] TUK::SystemContext& context) override;

#ifdef _DEBUG
	/**
	 * @brief 적군의 탐지·공격·추적 해제 반경 기즈모를 그리는 단계에서 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnDrawGizmos(TUK::SystemContext& context) override;

	/**
	 * @brief 적군 반경 디버그 기즈모 표시가 활성화되어 있는지 반환합니다.
	 * @return 적군 반경 디버그 기즈모가 켜져 있으면 참
	 */
	[[nodiscard]] static bool IsDebugRangeEnabled() noexcept;

	/**
	 * @brief 적군 반경 디버그 기즈모 표시 여부를 설정합니다.
	 * @param[in] enabled 적군 반경 기즈모를 표시하려면 참
	 */
	static void SetDebugRangeEnabled(bool enabled) noexcept;

	/**
	 * @brief 적군 AI 표적 추적선과 조준선 기즈모 표시가 활성화되어 있는지 반환합니다.
	 * @return AI 추적선 및 조준선 기즈모가 켜져 있으면 참
	 */
	[[nodiscard]] static bool IsDebugAimLineEnabled() noexcept;

	/**
	 * @brief 적군 AI 표적 추적선과 조준선 기즈모 표시 여부를 설정합니다.
	 * @param[in] enabled AI 추적선 및 조준선 기즈모를 표시하려면 참
	 */
	static void SetDebugAimLineEnabled(bool enabled) noexcept;
#endif

	/**
	 * @brief 현재 추적 중인 표적이 월드에서 유효하면 반환합니다.
	 * @return 유효한 표적 액터 포인터
	 * @retval nullptr 추적 중인 표적이 없거나 비활성 상태인 경우
	 */
	[[nodiscard]] TUK::Actor* GetTarget() const noexcept;

	/**
	 * @brief 추적 대상을 직접 지정합니다.
	 * @param[in] value 새로 설정할 표적 액터
	 */
	void SetTarget(TUK::Actor* value) noexcept;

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
	 * @brief 추적할 표적 액터의 태그를 반환합니다.
	 * @return 추적 대상 태그
	 */
	[[nodiscard]] std::string_view GetTargetTag() const noexcept;

	/**
	 * @brief 추적할 표적 액터의 태그를 설정합니다.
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
	 * @brief 유지하거나 새로 포착할 표적 액터의 태그.
	 */
	std::string targetTag = "Player";

	/**
	 * @brief 현재 추적 중인 표적 액터.
	 */
	TUK::Actor* target = nullptr;
#ifdef _DEBUG

	/**
	 * @brief 반경 디버그 선분 렌더링에 사용하는 머티리얼.
	 */
	const TUK::MaterialAsset* debugRangeMaterial = nullptr;

	/**
	 * @brief 적군 반경 디버그 기즈모 표시 여부.
	 */
	static inline bool debugRangeEnabled = false;

	/**
	 * @brief 적군 AI 표적 추적선 및 조준선 디버그 기즈모 표시 여부.
	 */
	static inline bool debugAimLineEnabled = false;
#endif
};

inline void TargetTracker::SetTarget(TUK::Actor* value) noexcept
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

#ifdef _DEBUG
inline bool TargetTracker::IsDebugRangeEnabled() noexcept
{
	return debugRangeEnabled;
}

inline void TargetTracker::SetDebugRangeEnabled(bool enabled) noexcept
{
	debugRangeEnabled = enabled;
}

inline bool TargetTracker::IsDebugAimLineEnabled() noexcept
{
	return debugAimLineEnabled;
}

inline void TargetTracker::SetDebugAimLineEnabled(bool enabled) noexcept
{
	debugAimLineEnabled = enabled;
}
#endif
