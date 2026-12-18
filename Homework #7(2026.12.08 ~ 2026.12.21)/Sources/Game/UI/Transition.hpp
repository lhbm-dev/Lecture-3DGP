/**
 * @file
 * @brief 경과 시간 기반 화면 전환 진행률 계산과 구간별 이벤트 발행 인터페이스를 선언합니다.
 */

#pragma once

#include <cmath>
#include <utility>

#include "Framework/Content.hpp"
#include "Framework/Core.hpp"

#include "BaseTransition.hpp"

/**
 * @class Transition
 * @brief 경과 시간 기반 화면 전환 진행률 계산과 구간별 이벤트 발행 기능을 제공합니다.
 */
class Transition : public BaseTransition
{
public:
	/**
	 * @brief 화면 전환이 재생 중인 프레임의 갱신 단계에서 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void OnPlayingUpdate(TUK::SystemContext& context) override;

	/**
	 * @brief 재생 상태와 진행률을 초기값으로 되돌립니다.
	 */
	void Reset() noexcept override;

	/**
	 * @brief 닫기 도중 방향을 바꾸는 경우에는 진행률을 유지하고, 그 외에는 0에서 열기를 시작합니다. 열기 시작을 리스너에 알립니다.
	 */
	void Open() override;

	/**
	 * @brief 진행률이 1에 도달했다고 리스너에 알린 뒤 열기 완료 후속 동작을 실행합니다.
	 */
	void OpenComplete() override;

	/**
	 * @brief 대기 상태가 아니면 닫기를 시작합니다. 열기 도중 방향을 바꿀 때는 진행률을 유지하고, 닫기 시작을 리스너에 알립니다.
	 */
	void Close() override;

	/**
	 * @brief 진행률을 0으로 고정해 닫기를 완료하고 리스너에 알립니다.
	 */
	void CloseComplete() override;

	/**
	 * @brief 현재 단계에 맞춰 새로 재생을 시작하거나 이어서 재생하고, 재생 시작을 리스너에 알립니다.
	 */
	void Play() override;

	/**
	 * @brief 진행률과 전환 단계를 유지한 채 갱신을 멈추고, 일시 정지를 리스너에 알립니다.
	 */
	void Pause() override;

	/**
	 * @brief 대기 상태가 아니면 재생을 멈추고 진행률을 초기화한 뒤 정지를 리스너에 알립니다.
	 */
	void Stop() override;

	/**
	 * @brief 진행률을 0에서 1 사이로 제한해 저장하고 실제 값이 바뀌었을 때만 리스너에 알립니다.
	 * @param[in] value 해당 전환에 적용할 진행률
	 */
	void SetProgress(TUK::F32 value) noexcept override;

	/**
	 * @brief 현재 진행률에 활성 커브를 적용한 보간 진행률을 반환합니다.
	 * @return 커브가 설정되지 않았으면 선형 진행률, 설정되었으면 0에서 1 사이로 제한된 커브 평가값
	 */
	[[nodiscard]] TUK::F32 GetEvaluatedProgress() const noexcept;

	/**
	 * @brief 열기 전환에 걸리는 지속 시간을 반환합니다.
	 * @return 열기 전환의 지속 시간(초)
	 */
	[[nodiscard]] TUK::F32 GetOpenDuration() const noexcept;

	/**
	 * @brief 열기 전환에 걸리는 지속 시간을 설정합니다.
	 * @param[in] duration 열기 전환의 지속 시간(초)
	 */
	void SetOpenDuration(TUK::F32 duration) noexcept;

	/**
	 * @brief 닫기 전환에 걸리는 지속 시간을 반환합니다.
	 * @return 닫기 전환의 지속 시간(초)
	 */
	[[nodiscard]] TUK::F32 GetCloseDuration() const noexcept;

	/**
	 * @brief 닫기 전환에 걸리는 지속 시간을 설정합니다.
	 * @param[in] duration 닫기 전환의 지속 시간(초)
	 */
	void SetCloseDuration(TUK::F32 duration) noexcept;

	/**
	 * @brief 열기와 닫기 전환의 지속 시간을 동일하게 설정합니다.
	 * @param[in] duration 열기와 닫기 전환에 공통으로 적용할 지속 시간(초)
	 */
	void SetDuration(TUK::F32 duration) noexcept;

	/**
	 * @brief 열기 전환에 적용할 커브를 반환합니다.
	 * @return 열기 전환 커브 참조
	 */
	[[nodiscard]] const TUK::AnimationCurve& GetOpenCurve() const noexcept;

	/**
	 * @brief 열기 전환에 적용할 커브를 설정합니다.
	 * @param[in] curve 0에서 1 구간의 진행률을 평가할 커브
	 */
	void SetOpenCurve(TUK::AnimationCurve curve) noexcept;

	/**
	 * @brief 닫기 전환에 적용할 커브를 반환합니다.
	 * @return 닫기 전환 커브 참조
	 */
	[[nodiscard]] const TUK::AnimationCurve& GetCloseCurve() const noexcept;

	/**
	 * @brief 닫기 전환에 적용할 커브를 설정합니다.
	 * @param[in] curve 0에서 1 구간의 진행률을 평가할 커브
	 */
	void SetCloseCurve(TUK::AnimationCurve curve) noexcept;

	/**
	 * @brief 열기와 닫기 전환에 동일한 커브를 설정합니다.
	 * @param[in] curve 열기와 닫기 전환에 공통으로 적용할 커브
	 */
	void SetCurve(const TUK::AnimationCurve& curve);

	/**
	 * @brief 열기 전환을 시작할 때의 이벤트를 반환합니다.
	 * @return 열기 전환을 시작하는 동작을 구독할 이벤트
	 */
	[[nodiscard]] TUK::Delegate<>& OnOpenBegin() noexcept;

	/**
	 * @brief 열기 전환을 완료할 때의 이벤트를 반환합니다.
	 * @return 열기 전환을 완료하는 동작을 구독할 이벤트
	 */
	[[nodiscard]] TUK::Delegate<>& OnOpenComplete() noexcept;

	/**
	 * @brief 닫기 전환을 시작할 때의 이벤트를 반환합니다.
	 * @return 닫기 전환을 시작하는 동작을 구독할 이벤트
	 */
	[[nodiscard]] TUK::Delegate<>& OnCloseBegin() noexcept;

	/**
	 * @brief 닫기 전환을 완료할 때의 이벤트를 반환합니다.
	 * @return 닫기 전환을 완료하는 동작을 구독할 이벤트
	 */
	[[nodiscard]] TUK::Delegate<>& OnCloseComplete() noexcept;

	/**
	 * @brief 전환 재생을 시작하거나 재개할 때의 이벤트를 반환합니다.
	 * @return 전환 재생을 시작하거나 재개하는 동작을 구독할 이벤트
	 */
	[[nodiscard]] TUK::Delegate<>& OnPlay() noexcept;

	/**
	 * @brief 전환 재생을 일시 정지할 때의 이벤트를 반환합니다.
	 * @return 전환 재생을 일시 정지하는 동작을 구독할 이벤트
	 */
	[[nodiscard]] TUK::Delegate<>& OnPause() noexcept;

	/**
	 * @brief 전환을 중지할 때의 이벤트를 반환합니다.
	 * @return 전환을 중지하는 동작을 구독할 이벤트
	 */
	[[nodiscard]] TUK::Delegate<>& OnStop() noexcept;

	/**
	 * @brief 전환 진행률이 바뀔 때의 이벤트를 반환합니다.
	 * @return 전환 진행률 변화를 구독할 이벤트
	 */
	[[nodiscard]] TUK::Delegate<TUK::F32>& OnProgressChanged() noexcept;

private:
	/**
	 * @brief 한 프레임에 적용할 최대 경과 시간 상한(초).
	 */
	static constexpr TUK::F32 MAX_DELTA_TIME = 1.0f / 30.0f;

	/**
	 * @brief 진행률을 적용하고 값이 바뀌면 구독자에게 알립니다.
	 * @param[in] value 적용할 진행률
	 */
	void ApplyProgress(TUK::F32 value) noexcept;

	/**
	 * @brief 열기와 닫기가 공유하는 0부터 1까지의 재생 상태.
	 */
	TUK::AnimationPlayback playback;

	/**
	 * @brief 열기 전환의 지속 시간(초).
	 */
	TUK::F32 openDuration = 0.35f;

	/**
	 * @brief 닫기 전환의 지속 시간(초).
	 */
	TUK::F32 closeDuration = 0.35f;

	/**
	 * @brief 열기 전환의 진행률에 적용할 커브. 비어 있으면 선형 진행률을 사용합니다.
	 */
	TUK::AnimationCurve openCurve;

	/**
	 * @brief 닫기 전환의 진행률에 적용할 커브. 비어 있으면 선형 진행률을 사용합니다.
	 */
	TUK::AnimationCurve closeCurve;

	/**
	 * @brief 열기 전환을 시작할 때 알리는 이벤트.
	 */
	TUK::Delegate<> onOpenBegin;

	/**
	 * @brief 열기 전환을 완료했을 때 알리는 이벤트.
	 */
	TUK::Delegate<> onOpenComplete;

	/**
	 * @brief 닫기 전환을 시작할 때 알리는 이벤트.
	 */
	TUK::Delegate<> onCloseBegin;

	/**
	 * @brief 닫기 전환을 완료했을 때 알리는 이벤트.
	 */
	TUK::Delegate<> onCloseComplete;

	/**
	 * @brief 전환 재생을 시작하거나 재개한 직후 발행하는 이벤트.
	 */
	TUK::Delegate<> onPlay;

	/**
	 * @brief 재생 중인 전환을 일시 정지한 직후 발행하는 이벤트.
	 */
	TUK::Delegate<> onPause;

	/**
	 * @brief 전환을 중지한 직후 발행하는 이벤트.
	 */
	TUK::Delegate<> onStop;

	/**
	 * @brief 전환 진행률이 바뀔 때 새 진행률을 알리는 이벤트.
	 */
	TUK::Delegate<TUK::F32> onProgressChanged;
};

inline TUK::F32 Transition::GetOpenDuration() const noexcept
{
	return openDuration;
}

inline void Transition::SetOpenDuration(TUK::F32 duration) noexcept
{
	if (std::isfinite(duration) && duration >= 0.0f)
	{
		openDuration = duration;
	}
}

inline TUK::F32 Transition::GetCloseDuration() const noexcept
{
	return closeDuration;
}

inline void Transition::SetCloseDuration(TUK::F32 duration) noexcept
{
	if (std::isfinite(duration) && duration >= 0.0f)
	{
		closeDuration = duration;
	}
}

inline void Transition::SetDuration(TUK::F32 duration) noexcept
{
	SetOpenDuration(duration);
	SetCloseDuration(duration);
}

inline const TUK::AnimationCurve& Transition::GetOpenCurve() const noexcept
{
	return openCurve;
}

inline void Transition::SetOpenCurve(TUK::AnimationCurve curve) noexcept
{
	openCurve = std::move(curve);
}

inline const TUK::AnimationCurve& Transition::GetCloseCurve() const noexcept
{
	return closeCurve;
}

inline void Transition::SetCloseCurve(TUK::AnimationCurve curve) noexcept
{
	closeCurve = std::move(curve);
}

inline void Transition::SetCurve(const TUK::AnimationCurve& curve)
{
	openCurve = curve;
	closeCurve = curve;
}

inline TUK::Delegate<>& Transition::OnOpenBegin() noexcept
{
	return onOpenBegin;
}

inline TUK::Delegate<>& Transition::OnOpenComplete() noexcept
{
	return onOpenComplete;
}

inline TUK::Delegate<>& Transition::OnCloseBegin() noexcept
{
	return onCloseBegin;
}

inline TUK::Delegate<>& Transition::OnCloseComplete() noexcept
{
	return onCloseComplete;
}

inline TUK::Delegate<>& Transition::OnPlay() noexcept
{
	return onPlay;
}

inline TUK::Delegate<>& Transition::OnPause() noexcept
{
	return onPause;
}

inline TUK::Delegate<>& Transition::OnStop() noexcept
{
	return onStop;
}

inline TUK::Delegate<TUK::F32>& Transition::OnProgressChanged() noexcept
{
	return onProgressChanged;
}
