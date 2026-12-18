/**
 * @file
 * @brief 화면 전환의 진행 상태와 열기·닫기 동작을 제어하는 기반 타입을 선언합니다.
 */

#pragma once

#include <algorithm>

#include "Framework/Core.hpp"

/**
 * @enum TransitionState
 * @brief 화면 전환의 열기와 닫기 진행 상태를 정의합니다.
 */
enum class TransitionState : TUK::U8
{
	/**
	 * @brief 전환을 실행하지 않는 대기 상태를 의미합니다.
	 */
	IDLE,

	/**
	 * @brief 열기 전환이 진행 중인 상태를 의미합니다.
	 */
	OPEN,

	/**
	 * @brief 열기 전환을 완료한 상태를 의미합니다.
	 */
	OPEN_COMPLETE,

	/**
	 * @brief 닫기 전환이 진행 중인 상태를 의미합니다.
	 */
	CLOSE,

	/**
	 * @brief 닫기 전환을 완료한 상태를 의미합니다.
	 */
	CLOSE_COMPLETE
};

/**
 * @class BaseTransition
 * @brief 화면 전환의 재생 상태와 진행률을 제어하는 공통 생명주기를 제공합니다.
 */
class BaseTransition
{
public:
	BaseTransition() noexcept = default;
	virtual ~BaseTransition() noexcept = default;

	BaseTransition(const BaseTransition&) = delete;
	BaseTransition& operator=(const BaseTransition&) = delete;

	BaseTransition(BaseTransition&&) = delete;
	BaseTransition& operator=(BaseTransition&&) = delete;

	/**
	 * @brief 재생 중일 때 전환 진행률을 갱신합니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	void Update(TUK::SystemContext& context);

	/**
	 * @brief 화면 전환이 재생 중인 프레임의 갱신 단계에서 호출됩니다.
	 * @param[in,out] context 실행 중인 시스템과 서브시스템에 접근할 컨텍스트
	 */
	virtual void OnPlayingUpdate(TUK::SystemContext& context);

	/**
	 * @brief 재생을 끄고 진행률을 0으로 설정하여 대기 상태로 되돌립니다.
	 */
	virtual void Reset() noexcept;

	/**
	 * @brief 전환을 열기 상태로 바꾸고 재생을 시작합니다.
	 */
	virtual void Open();

	/**
	 * @brief 진행률을 1로 고정한 뒤 자동 닫기가 설정되어 있으면 닫기를 시작하고, 아니면 재생을 멈춥니다.
	 */
	virtual void OpenComplete();

	/**
	 * @brief 대기 상태가 아니면 닫기 상태로 전환하고 재생을 시작합니다.
	 */
	virtual void Close();

	/**
	 * @brief 진행률을 0으로 고정하고 재생을 멈춘 뒤 닫기 완료 상태로 전환합니다.
	 */
	virtual void CloseComplete();

	/**
	 * @brief 대기 또는 닫기 완료 상태에서는 열기를 시작하고, 열기 완료 상태에서는 닫기를 시작합니다. 진행 중인 단계는 이어서 재생합니다.
	 */
	virtual void Play();

	/**
	 * @brief 진행률과 전환 상태는 유지한 채 프레임 갱신을 일시 중지합니다.
	 */
	virtual void Pause();

	/**
	 * @brief 재생을 중지하고 진행률을 0으로 되돌려 다음 열기를 시작할 수 있는 대기 상태로 전환합니다.
	 */
	virtual void Stop();

	/**
	 * @brief 열기를 마쳤을 때 닫기를 자동으로 시작하도록 설정되어 있는지 확인합니다.
	 * @return 열기 완료 후 자동 닫기 설정 여부
	 */
	[[nodiscard]] bool IsCloseAfterOpen() const noexcept;

	/**
	 * @brief 열기 완료 시 닫기를 자동으로 시작할지 설정합니다.
	 * @param[in] value 열기 완료 후 자동으로 닫을지 여부
	 */
	void SetCloseAfterOpen(bool value) noexcept;

	/**
	 * @brief 해당 전환이 프레임마다 갱신되는 재생 상태인지 확인합니다.
	 * @return 현재 재생 중인지 여부
	 */
	[[nodiscard]] bool IsPlaying() const noexcept;

	/**
	 * @brief 해당 전환이 대기·열기·닫기 중 어느 단계에 있는지 반환합니다.
	 * @return 해당 전환의 현재 단계
	 */
	[[nodiscard]] TransitionState GetState() const noexcept;

	/**
	 * @brief 해당 전환에서 화면이 얼마나 열려 있는지 반환합니다.
	 * @return 0이면 완전히 닫힘, 1이면 완전히 열림을 나타내는 진행률
	 */
	[[nodiscard]] TUK::F32 GetProgress() const noexcept;

	/**
	 * @brief 열림 정도를 나타내는 진행률을 0에서 1 사이로 제한해 저장합니다.
	 * @param[in] value 해당 전환에 적용할 진행률
	 */
	virtual void SetProgress(TUK::F32 value) noexcept;

protected:
	/**
	 * @brief 해당 전환의 단계만 설정하며 재생 여부와 진행률은 변경하지 않습니다.
	 * @param[in] value 해당 전환에 적용할 단계
	 */
	void SetState(TransitionState value) noexcept;

private:
	/**
	 * @brief 열기를 끝낸 뒤 닫기를 자동으로 시작할지 여부.
	 */
	bool closeAfterOpen = false;

	/**
	 * @brief 매 프레임 전환 진행률을 갱신할지 여부.
	 */
	bool isPlaying = false;

	/**
	 * @brief 대기·열기·닫기와 각 완료 단계를 구분하는 현재 상태.
	 */
	TransitionState state = TransitionState::IDLE;

	/**
	 * @brief 0에서 1 사이로 표현한 화면의 열림 정도.
	 */
	TUK::F32 progress = 0.0f;
};

inline bool BaseTransition::IsCloseAfterOpen() const noexcept
{
	return closeAfterOpen;
}

inline void BaseTransition::SetCloseAfterOpen(bool value) noexcept
{
	closeAfterOpen = value;
}

inline bool BaseTransition::IsPlaying() const noexcept
{
	return isPlaying;
}

inline TransitionState BaseTransition::GetState() const noexcept
{
	return state;
}

inline TUK::F32 BaseTransition::GetProgress() const noexcept
{
	return progress;
}

inline void BaseTransition::SetProgress(TUK::F32 value) noexcept
{
	progress = std::clamp(value, 0.0f, 1.0f);
}

inline void BaseTransition::SetState(TransitionState value) noexcept
{
	state = value;
}
