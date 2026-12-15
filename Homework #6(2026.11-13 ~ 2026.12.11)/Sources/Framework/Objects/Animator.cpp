/**
 * @file
 * @brief 소유 엔티티 계층의 변환 클립과 스칼라 트랙 애니메이션 재생 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "Animator.hpp"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <utility>

#include "../Content/AnimationClip.hpp"
#include "../Content/AnimationSet.hpp"

#include "../Core/Assert.hpp"
#include "../Core/SystemContext.hpp"

#include "../Platform/TimeSubsystem.hpp"

#include "Entity.hpp"
#include "Transform.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 시각 전후의 키를 보간하여 해당 시각의 로컬 변환을 구합니다.
		 * @param[in] keys 시간순 키 범위
		 * @param[in] time 클립 안에서 샘플링할 시각(초)
		 * @return 보간한 로컬 변환
		 * @pre 키 범위에 키가 하나 이상 있어야 합니다.
		 */
		[[nodiscard]] TransformKey SampleTransform(std::span<const TransformKey> keys, F32 time) noexcept
		{
			const auto next = std::ranges::upper_bound(keys, time, {}, &TransformKey::time);
			if (next == keys.begin())
			{
				return keys.front();
			}

			if (next == keys.end())
			{
				return keys.back();
			}

			const TransformKey& previous = *std::prev(next);
			const F32           weight = (time - previous.time) / (next->time - previous.time);
			return { time,
					 Vector3D<F32>::Lerp(previous.position, next->position, weight),
					 Quaternion<F32>::Slerp(previous.rotation, next->rotation, weight),
					 Vector3D<F32>::Lerp(previous.scale, next->scale, weight) };
		}
	}

	void Animator::OnUpdate(SystemContext& context)
	{
		if (!currentClip && !timedTrack)
		{
			return;
		}

		const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
		ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

		UpdateTimedTrack(timeSubsystem->GetDeltaTime(), timeSubsystem->GetUnscaledDeltaTime());

		if (!currentClip || IsDestroyed() || GetOwner()->IsDestroyed() || !IsEnabled())
		{
			return;
		}

		const bool hasFinished = playback.Advance(timeSubsystem->GetDeltaTime(), currentClip->GetDuration(), loopMode);
		ApplyPose(*currentClip);
		if (hasFinished)
		{
			currentClip = nullptr;
		}
	}

	bool Animator::Play(const AnimationClip* clip, EAnimationLoopMode mode) noexcept
	{
		if (!clip || !std::isfinite(clip->GetDuration()) || clip->GetDuration() < 0.0f || clip->GetTracks().empty())
		{
			return false;
		}

		for (const TransformTrack& track : clip->GetTracks())
		{
			if (track.keys.empty() || !FindTargetByPath(track.targetPath))
			{
				return false;
			}
		}

		playback.Reset();
		loopMode = mode;
		ApplyPose(*clip);
		currentClip = clip->GetDuration() > 0.0f ? clip : nullptr;
		return true;
	}

	bool Animator::Play(const AnimationSet& animationSet, std::string_view name, EAnimationLoopMode mode) noexcept
	{
		return Play(animationSet.FindClipByName(name), mode);
	}

	bool Animator::Play(
		const FloatTrack&    track,
		F32                  duration,
		Action<Entity*, F32> apply,
		Action<Entity*>      onComplete,
		EAnimationLoopMode   mode)
	{
		if (!track.HasValidKeys() || !std::isfinite(duration) || duration <= 0.0f || !apply)
		{
			return false;
		}

		auto nextTrack =
			std::make_shared<TimedTrack>(TimedTrack{ { { track.keys.begin(), track.keys.end() }, track.interpolation },
													 duration,
													 0.0f,
													 std::move(apply),
													 std::move(onComplete),
													 {},
													 mode,
													 false });
		timedTrack = nextTrack;
		nextTrack->apply(GetOwner(), track.Sample(0.0f));
		return true;
	}

	void Animator::Stop() noexcept
	{
		currentClip = nullptr;
		timedTrack.reset();
	}

	std::optional<USize> Animator::PlayDrivenLoop(
		std::string_view     targetPath,
		const FloatTrack&    track,
		F32                  duration,
		Action<Entity*, F32> apply)
	{
		Transform* target = FindTargetByPath(targetPath);
		if (!target || !track.HasValidKeys() || !std::isfinite(duration) || duration <= 0.0f || !apply)
		{
			return std::nullopt;
		}

		const USize trackIndex = drivenTracks.size();
		drivenTracks.push_back(
			{ std::string(targetPath),
			  { { track.keys.begin(), track.keys.end() }, track.interpolation },
			  duration,
			  std::move(apply),
			  {} });
		drivenTracks[trackIndex].apply(target->GetOwner(), track.Sample(0.0f));
		return trackIndex;
	}

	void Animator::AdvanceDriven(USize trackIndex, F64 delta)
	{
		if (trackIndex >= drivenTracks.size() || !IsEnabled() || IsDestroyed())
		{
			return;
		}

		DrivenTrack& drivenTrack = drivenTracks[trackIndex];
		Transform*   target = FindTargetByPath(drivenTrack.targetPath);
		if (!target)
		{
			return;
		}

		drivenTrack.playback.Advance(delta, drivenTrack.duration, EAnimationLoopMode::LOOP);
		const FloatTrack track{ drivenTrack.track.keys, drivenTrack.track.interpolation };
		drivenTrack.apply(target->GetOwner(), track.Sample(drivenTrack.playback.GetPosition()));
	}

	bool Animator::PlayUnscaled(
		const FloatTrack&    track,
		F32                  duration,
		F32                  maxDeltaTime,
		Action<Entity*, F32> apply,
		Action<Entity*>      onComplete)
	{
		if (!track.HasValidKeys() || !std::isfinite(duration) || duration <= 0.0f || !std::isfinite(maxDeltaTime) ||
			maxDeltaTime <= 0.0f || !apply)
		{
			return false;
		}

		auto nextTrack =
			std::make_shared<TimedTrack>(TimedTrack{ { { track.keys.begin(), track.keys.end() }, track.interpolation },
													 duration,
													 maxDeltaTime,
													 std::move(apply),
													 std::move(onComplete),
													 {},
													 EAnimationLoopMode::ONCE,
													 true });
		timedTrack = nextTrack;
		nextTrack->apply(GetOwner(), track.Sample(0.0f));
		return true;
	}

	bool Animator::IsPlaying() const noexcept
	{
		return currentClip != nullptr || timedTrack != nullptr;
	}

	F32 Animator::GetPlaybackTime() const noexcept
	{
		return playback.GetPosition();
	}

	void Animator::UpdateTimedTrack(F32 deltaTime, F32 unscaledDeltaTime)
	{
		if (!timedTrack)
		{
			return;
		}

		const F32 rawDelta = timedTrack->isUnscaled ? unscaledDeltaTime : deltaTime;
		if (!std::isfinite(rawDelta) || rawDelta < 0.0f)
		{
			return;
		}

		// 콜백에서 재생을 정지하거나 교체해도 현재 호출이 끝날 때까지 트랙을 유지합니다.
		const auto playingTrack = timedTrack;
		const F32  step = playingTrack->maxDeltaTime > 0.0f ? std::min(rawDelta, playingTrack->maxDeltaTime) : rawDelta;
		const bool hasFinished = playingTrack->playback.Advance(step, playingTrack->duration, playingTrack->loopMode);
		const FloatTrack track{ playingTrack->track.keys, playingTrack->track.interpolation };
		const F32        value = track.Sample(playingTrack->playback.GetPosition());
		if (hasFinished)
		{
			timedTrack.reset();
		}

		playingTrack->apply(GetOwner(), value);
		if (hasFinished && playingTrack->onComplete)
		{
			playingTrack->onComplete(GetOwner());
		}
	}

	Transform* Animator::FindTargetByPath(std::string_view path) noexcept
	{
		Transform* node = GetTransform();
		if (path.ends_with('/'))
		{
			return nullptr;
		}

		while (!path.empty())
		{
			const USize            separator = path.find('/');
			const std::string_view nodeName = path.substr(0, separator);
			if (nodeName.empty())
			{
				return nullptr;
			}

			Transform* match = nullptr;
			for (Transform* child : node->GetChildren())
			{
				const Entity* childOwner = child->GetOwner();
				if (child->IsDestroyed() || childOwner->IsDestroyed() || childOwner->GetName() != nodeName)
				{
					continue;
				}

				if (match)
				{
					return nullptr;
				}

				match = child;
			}

			if (!match)
			{
				return nullptr;
			}

			node = match;
			if (separator == std::string_view::npos)
			{
				break;
			}

			path.remove_prefix(separator + 1);
		}

		return node;
	}

	void Animator::ApplyPose(const AnimationClip& clip) noexcept
	{
		for (const TransformTrack& track : clip.GetTracks())
		{
			// 자식 노드가 삭제될 수 있으므로 재생 중에도 살아 있는 계층에서 대상을 찾습니다.
			Transform* target = FindTargetByPath(track.targetPath);
			if (!target)
			{
				continue;
			}

			const TransformKey pose = SampleTransform(track.keys, playback.GetPosition());
			target->SetLocalPosition(pose.position);
			target->SetLocalRotation(pose.rotation);
			target->SetLocalScale(pose.scale);
		}
	}
}
