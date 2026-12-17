/**
 * @file
 * @brief 경과 시간 기반 화면 전환 진행률 계산과 구간별 이벤트 발행 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Transition.hpp"

#include "Framework/Core.hpp"
#include "Framework/Platform.hpp"

using namespace TUK;

void Transition::OnPlayingUpdate(SystemContext& context)
{
	BaseTransition::OnPlayingUpdate(context);

	const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
	ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

	const F32 rawDeltaTime = timeSubsystem->GetUnscaledDeltaTime();
	if (!std::isfinite(rawDeltaTime) || rawDeltaTime < 0.0f)
	{
		return;
	}

	const F32 deltaTime = std::min(rawDeltaTime, MAX_DELTA_TIME);
	switch (GetState())
	{
		case TransitionState::OPEN:
		{
			if (openDuration <= 0.0f)
			{
				OpenComplete();
				break;
			}

			playback.Advance(static_cast<F64>(deltaTime) / openDuration, 1.0f, EAnimationLoopMode::ONCE);
			ApplyProgress(playback.GetPosition());

			if (GetProgress() >= 1.0f)
			{
				OpenComplete();
			}
			break;
		}
		case TransitionState::CLOSE:
		{
			if (closeDuration <= 0.0f)
			{
				CloseComplete();
				break;
			}

			playback.Advance(-static_cast<F64>(deltaTime) / closeDuration, 1.0f, EAnimationLoopMode::ONCE);
			ApplyProgress(playback.GetPosition());

			if (GetProgress() <= 0.0f)
			{
				CloseComplete();
			}
			break;
		}
		default:
		{
			break;
		}
	}
}

void Transition::Reset() noexcept
{
	BaseTransition::Reset();
	playback.Reset();
}

void Transition::Open()
{
	if (GetState() != TransitionState::CLOSE)
	{
		SetProgress(0.0f);
	}

	BaseTransition::Open();
	onOpenBegin.Broadcast();
}

void Transition::OpenComplete()
{
	if (GetState() == TransitionState::OPEN_COMPLETE)
	{
		return;
	}

	SetProgress(1.0f);
	onOpenComplete.Broadcast();
	BaseTransition::OpenComplete();
}

void Transition::Close()
{
	if (GetState() == TransitionState::IDLE)
	{
		return;
	}

	if (GetState() != TransitionState::OPEN)
	{
		SetProgress(1.0f);
	}

	BaseTransition::Close();
	onCloseBegin.Broadcast();
}

void Transition::CloseComplete()
{
	if (GetState() == TransitionState::CLOSE_COMPLETE)
	{
		return;
	}

	BaseTransition::CloseComplete();
	onCloseComplete.Broadcast();
}

void Transition::Play()
{
	if (IsPlaying())
	{
		return;
	}

	BaseTransition::Play();
	onPlay.Broadcast();
}

void Transition::Pause()
{
	if (!IsPlaying())
	{
		return;
	}

	BaseTransition::Pause();
	onPause.Broadcast();
}

void Transition::Stop()
{
	if (GetState() == TransitionState::IDLE)
	{
		return;
	}

	BaseTransition::Stop();
	onStop.Broadcast();
}

void Transition::SetProgress(F32 value) noexcept
{
	if (!std::isfinite(value))
	{
		return;
	}

	const F32 clampedProgress = std::clamp(value, 0.0f, 1.0f);
	playback.Reset(clampedProgress);
	ApplyProgress(playback.GetPosition());
}

F32 Transition::GetEvaluatedProgress() const noexcept
{
	const F32            linearProgress = GetProgress();
	const bool           isClosing = GetState() == TransitionState::CLOSE || GetState() == TransitionState::CLOSE_COMPLETE;
	const AnimationCurve& activeCurve = isClosing ? closeCurve : openCurve;
	if (!activeCurve.IsValid())
	{
		return linearProgress;
	}

	return std::clamp(activeCurve.Evaluate(linearProgress), 0.0f, 1.0f);
}

void Transition::ApplyProgress(F32 value) noexcept
{
	const F32 previous = GetProgress();
	BaseTransition::SetProgress(value);
	if (GetProgress() != previous)
	{
		onProgressChanged.Broadcast(GetEvaluatedProgress());
	}
}
