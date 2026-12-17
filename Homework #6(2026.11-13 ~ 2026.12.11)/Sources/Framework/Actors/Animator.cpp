/**
 * @file
 * @brief 상태 머신, 변환 클립, 프로퍼티 커브와 이벤트를 구동하는 애니메이터 컴포넌트를 정의합니다.
 */

#include "Precompiled.hpp"
#include "Animator.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include "../Core/Assert.hpp"
#include "../Core/SystemContext.hpp"

#include "../Platform/TimeSubsystem.hpp"

#include "Actor.hpp"
#include "Transform.hpp"

namespace TUK
{
	namespace
	{
		/**
		 * @brief 한 프레임에 연속으로 허용할 최대 상태 전이 횟수.
		 */
		constexpr I32 MAX_TRANSITIONS_PER_FRAME = 4;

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
			const F32           span = next->time - previous.time;
			if (span <= 0.0f)
			{
				return *next;
			}

			const F32 weight = (time - previous.time) / span;
			return { time,
					 Vector3D<F32>::Lerp(previous.position, next->position, weight),
					 Quaternion<F32>::Slerp(previous.rotation, next->rotation, weight),
					 Vector3D<F32>::Lerp(previous.scale, next->scale, weight) };
		}

		/**
		 * @brief 지정한 구간에 속한 이벤트를 결과 목록에 수집합니다.
		 * @param[in] source 검사할 시간순 이벤트 범위
		 * @param[in] minTime 구간 시작 시각(초)
		 * @param[in] maxTime 구간 끝 시각(초)
		 * @param[in] includeMin 시작 시각 포함 여부
		 * @param[in] includeMax 끝 시각 포함 여부
		 * @param[in,out] collected 수집한 이벤트를 추가할 목록
		 */
		void CollectEventsInRange(
			std::span<const AnimationEvent> source,
			F32                             minTime,
			F32                             maxTime,
			bool                            includeMin,
			bool                            includeMax,
			std::vector<AnimationEvent>&    collected)
		{
			for (const AnimationEvent& event : source)
			{
				const bool aboveMin = includeMin ? event.time >= minTime : event.time > minTime;
				const bool belowMax = includeMax ? event.time <= maxTime : event.time < maxTime;
				if (aboveMin && belowMax)
				{
					collected.push_back(event);
				}
			}
		}

		/**
		 * @brief 두 수치 값에 지정한 비교 연산자를 적용합니다.
		 * @tparam TValue 비교할 수치 타입
		 * @param[in] lhs 좌변 값
		 * @param[in] rhs 우변 기준값
		 * @param[in] compareOp 적용할 비교 연산자
		 * @return 비교 결과
		 */
		template <class TValue>
		[[nodiscard]] bool CompareValues(TValue lhs, TValue rhs, EAnimatorCompareOp compareOp) noexcept
		{
			switch (compareOp)
			{
				case EAnimatorCompareOp::EQUALS:
				{
					return lhs == rhs;
				}
				case EAnimatorCompareOp::NOT_EQUALS:
				{
					return lhs != rhs;
				}
				case EAnimatorCompareOp::GREATER:
				{
					return lhs > rhs;
				}
				case EAnimatorCompareOp::LESS:
				{
					return lhs < rhs;
				}
				case EAnimatorCompareOp::GREATER_OR_EQUAL:
				{
					return lhs >= rhs;
				}
				case EAnimatorCompareOp::LESS_OR_EQUAL:
				{
					return lhs <= rhs;
				}
				default:
				{
					return false;
				}
			}
		}
	}

	bool Animator::PropertyBindingKey::operator<(const PropertyBindingKey& other) const noexcept
	{
		if (targetPath != other.targetPath)
		{
			return targetPath < other.targetPath;
		}

		return propertyName < other.propertyName;
	}

	void Animator::OnUpdate(SystemContext& context)
	{
		if (!isPlaying && !controller)
		{
			return;
		}

		const TimeSubsystem* timeSubsystem = context.GetEngineSubsystem<TimeSubsystem>();
		ASSERT_FMT(timeSubsystem, "TimeSubsystem을 찾을 수 없습니다.");

		F32 rawDelta = updateMode == EAnimatorUpdateMode::UNSCALED
						   ? timeSubsystem->GetUnscaledDeltaTime()
						   : timeSubsystem->GetDeltaTime();
		if (!std::isfinite(rawDelta) || rawDelta < 0.0f)
		{
			return;
		}

		if (maxDeltaTime > 0.0f)
		{
			rawDelta = std::min(rawDelta, maxDeltaTime);
		}

		if (controller && currentState)
		{
			EvaluateTransitions();
			if (IsDestroyed() || GetOwner()->IsDestroyed() || !IsEnabled())
			{
				return;
			}
		}

		if (!isPlaying)
		{
			return;
		}

		if (blendDuration > 0.0f)
		{
			blendElapsed += rawDelta;
			if (blendElapsed >= blendDuration)
			{
				blendDuration = 0.0f;
				blendElapsed = 0.0f;
				blendSources.clear();
			}
		}

		const F32 effectiveSpeed = ComputeEffectiveSpeed();
		const U64 expectedGeneration = playGeneration;
		AdvanceInternal(static_cast<F64>(rawDelta) * static_cast<F64>(effectiveSpeed));

		if (IsDestroyed() || GetOwner()->IsDestroyed() || !IsEnabled())
		{
			return;
		}

		if (controller && currentState && playGeneration == expectedGeneration)
		{
			EvaluateTransitions();
		}
	}

	bool Animator::SetController(const AnimatorController* newController)
	{
		Stop();
		controller = newController;
		parameterValues.clear();
		if (!controller)
		{
			return true;
		}

		for (const AnimatorParameter& parameter : controller->GetParameters())
		{
			parameterValues.try_emplace(parameter.name, parameter.defaultValue);
		}

		const std::string_view defaultStateName = controller->GetDefaultStateName();
		if (defaultStateName.empty())
		{
			return true;
		}

		const AnimatorState* defaultState = controller->FindStateByName(defaultStateName);
		return defaultState && EnterState(defaultState, 0.0f, 0.0f);
	}

	const AnimatorController* Animator::GetController() const noexcept
	{
		return controller;
	}

	bool Animator::Play(std::string_view stateName, F32 normalizedTime)
	{
		if (!controller)
		{
			return false;
		}

		const AnimatorState* nextState = controller->FindStateByName(stateName);
		if (!nextState)
		{
			return false;
		}

		return EnterState(nextState, normalizedTime, 0.0f);
	}

	bool Animator::Play(const AnimationClip* clip, EAnimationLoopMode mode)
	{
		if (!clip || !std::isfinite(clip->GetDuration()) || clip->GetDuration() < 0.0f || !clip->HasContent())
		{
			return false;
		}

		for (const TransformTrack& track : clip->GetTracks())
		{
			if (track.keys.empty())
			{
				return false;
			}
		}

		controller = nullptr;
		currentState = nullptr;
		currentClip = clip;
		loopMode = mode;
		playback.Reset(0.0f);
		stateElapsedTime = 0.0;
		blendElapsed = 0.0f;
		blendDuration = 0.0f;
		blendSources.clear();
		targetCache.clear();
		isPlaying = true;
		hasPendingInitialEvents = true;
		++playGeneration;

		ApplyPose();
		ApplyCurveTracks();
		return true;
	}

	void Animator::Stop() noexcept
	{
		currentState = nullptr;
		currentClip = nullptr;
		isPlaying = false;
		hasPendingInitialEvents = false;
		stateElapsedTime = 0.0;
		blendElapsed = 0.0f;
		blendDuration = 0.0f;
		blendSources.clear();
		targetCache.clear();
		++playGeneration;
	}

	void Animator::Advance(F64 deltaTime)
	{
		if (!isPlaying || !IsEnabled() || IsDestroyed() || GetOwner()->IsDestroyed())
		{
			return;
		}

		if (!std::isfinite(deltaTime))
		{
			return;
		}

		AdvanceInternal(deltaTime);
	}

	EAnimatorUpdateMode Animator::GetUpdateMode() const noexcept
	{
		return updateMode;
	}

	void Animator::SetUpdateMode(EAnimatorUpdateMode mode) noexcept
	{
		updateMode = mode;
	}

	F32 Animator::GetMaxDeltaTime() const noexcept
	{
		return maxDeltaTime;
	}

	void Animator::SetMaxDeltaTime(F32 value) noexcept
	{
		maxDeltaTime = std::isfinite(value) && value > 0.0f ? value : 0.0f;
	}

	F32 Animator::GetSpeed() const noexcept
	{
		return speed;
	}

	void Animator::SetSpeed(F32 value) noexcept
	{
		if (std::isfinite(value))
		{
			speed = value;
		}
	}

	bool Animator::IsPlaying() const noexcept
	{
		return isPlaying;
	}

	std::string_view Animator::GetCurrentStateName() const noexcept
	{
		return currentState ? std::string_view(currentState->name) : std::string_view{};
	}

	const AnimationClip* Animator::GetCurrentClip() const noexcept
	{
		return currentClip;
	}

	F32 Animator::GetPlaybackTime() const noexcept
	{
		return playback.GetPosition();
	}

	F32 Animator::GetNormalizedTime() const noexcept
	{
		const F32 duration = GetActiveDuration();
		if (duration <= 0.0f)
		{
			return isPlaying ? 0.0f : 1.0f;
		}

		return static_cast<F32>(stateElapsedTime / static_cast<F64>(duration));
	}

	bool Animator::SetInt(std::string_view name, I32 value) noexcept
	{
		const auto it = parameterValues.find(name);
		if (it == parameterValues.end() || it->second.type != EAnimatorParameterType::INT)
		{
			return false;
		}

		it->second.value = value;
		return true;
	}

	I32 Animator::GetInt(std::string_view name, I32 fallback) const noexcept
	{
		const auto it = parameterValues.find(name);
		if (it == parameterValues.end() || it->second.type != EAnimatorParameterType::INT)
		{
			return fallback;
		}

		return std::get<I32>(it->second.value);
	}

	bool Animator::SetFloat(std::string_view name, F32 value) noexcept
	{
		if (!std::isfinite(value))
		{
			return false;
		}

		const auto it = parameterValues.find(name);
		if (it == parameterValues.end() || it->second.type != EAnimatorParameterType::FLOAT)
		{
			return false;
		}

		it->second.value = value;
		return true;
	}

	F32 Animator::GetFloat(std::string_view name, F32 fallback) const noexcept
	{
		const auto it = parameterValues.find(name);
		if (it == parameterValues.end() || it->second.type != EAnimatorParameterType::FLOAT)
		{
			return fallback;
		}

		return std::get<F32>(it->second.value);
	}

	bool Animator::SetBool(std::string_view name, bool value) noexcept
	{
		const auto it = parameterValues.find(name);
		if (it == parameterValues.end() || it->second.type != EAnimatorParameterType::BOOL)
		{
			return false;
		}

		it->second.value = value;
		return true;
	}

	bool Animator::GetBool(std::string_view name, bool fallback) const noexcept
	{
		const auto it = parameterValues.find(name);
		if (it == parameterValues.end() || it->second.type != EAnimatorParameterType::BOOL)
		{
			return fallback;
		}

		return std::get<bool>(it->second.value);
	}

	bool Animator::SetTrigger(std::string_view name) noexcept
	{
		const auto it = parameterValues.find(name);
		if (it == parameterValues.end() || it->second.type != EAnimatorParameterType::TRIGGER)
		{
			return false;
		}

		it->second.value = true;
		return true;
	}

	bool Animator::ResetTrigger(std::string_view name) noexcept
	{
		const auto it = parameterValues.find(name);
		if (it == parameterValues.end() || it->second.type != EAnimatorParameterType::TRIGGER)
		{
			return false;
		}

		it->second.value = false;
		return true;
	}

	void Animator::BindProperty(std::string propertyName, PropertySetter setter)
	{
		if (propertyName.empty())
		{
			return;
		}

		if (!setter)
		{
			propertySetters.erase(propertyName);
			return;
		}

		propertySetters.insert_or_assign(std::move(propertyName), std::move(setter));
	}

	void Animator::BindProperty(std::string targetPath, std::string propertyName, PropertySetter setter)
	{
		if (propertyName.empty())
		{
			return;
		}

		PropertyBindingKey key{ std::move(targetPath), std::move(propertyName) };
		if (!setter)
		{
			scopedPropertySetters.erase(key);
			return;
		}

		scopedPropertySetters.insert_or_assign(std::move(key), std::move(setter));
	}

	void Animator::UnbindProperty(std::string_view propertyName) noexcept
	{
		const auto it = propertySetters.find(propertyName);
		if (it != propertySetters.end())
		{
			propertySetters.erase(it);
		}
	}

	void Animator::UnbindProperty(std::string_view targetPath, std::string_view propertyName) noexcept
	{
		const PropertyBindingKey key{ std::string(targetPath), std::string(propertyName) };
		scopedPropertySetters.erase(key);
	}

	Animator::EventListenerId Animator::BindEvent(std::string eventName, EventCallback callback)
	{
		if (eventName.empty() || !callback)
		{
			return 0;
		}

		return eventListeners[std::move(eventName)].AddListener(std::move(callback));
	}

	void Animator::UnbindEvent(std::string_view eventName, EventListenerId id) noexcept
	{
		const auto it = eventListeners.find(eventName);
		if (it != eventListeners.end())
		{
			it->second.RemoveListener(id);
		}
	}

	Delegate<const AnimationEvent&>& Animator::OnAnimationEvent() noexcept
	{
		return onAnimationEvent;
	}

	Delegate<const AnimatorStateChange&>& Animator::OnStateChanged() noexcept
	{
		return onStateChanged;
	}

	bool Animator::EnterState(const AnimatorState* nextState, F32 normalizedTime, F32 transitionDuration)
	{
		if (!nextState)
		{
			return false;
		}

		if (nextState->clip)
		{
			if (!std::isfinite(nextState->clip->GetDuration()) || nextState->clip->GetDuration() < 0.0f)
			{
				return false;
			}

			for (const TransformTrack& track : nextState->clip->GetTracks())
			{
				if (track.keys.empty())
				{
					return false;
				}
			}
		}

		const std::string previousStateName = currentState ? currentState->name : std::string{};

		blendSources.clear();
		blendElapsed = 0.0f;
		blendDuration = 0.0f;
		if (transitionDuration > 0.0f && nextState->clip)
		{
			blendDuration = transitionDuration;
			for (const TransformTrack& track : nextState->clip->GetTracks())
			{
				if (Transform* target = ResolveTargetByPath(track.targetPath))
				{
					blendSources.push_back(BlendSourcePose{
						track.targetPath,
						target->GetLocalPosition(),
						target->GetLocalRotation(),
						target->GetLocalScale() });
				}
			}
		}

		currentState = nextState;
		currentClip = nextState->clip;
		loopMode = nextState->loopMode;
		targetCache.clear();

		const F32 clampedNormalized = std::isfinite(normalizedTime) ? std::clamp(normalizedTime, 0.0f, 1.0f) : 0.0f;
		const F32 duration = GetActiveDuration();
		const F32 startTime = duration * clampedNormalized;
		playback.Reset(startTime);
		stateElapsedTime = static_cast<F64>(startTime);
		isPlaying = true;
		hasPendingInitialEvents = true;
		++playGeneration;

		ApplyPose();
		ApplyCurveTracks();
		onStateChanged.Broadcast(AnimatorStateChange{ previousStateName, currentState->name });
		return true;
	}

	void Animator::EvaluateTransitions()
	{
		for (I32 step = 0; step < MAX_TRANSITIONS_PER_FRAME; ++step)
		{
			if (!controller || !currentState || IsDestroyed() || GetOwner()->IsDestroyed() || !IsEnabled())
			{
				return;
			}

			const AnimatorTransition* matchedTransition = nullptr;
			for (const AnimatorTransition& transition : controller->GetAnyStateTransitions())
			{
				if (!transition.canTransitionToSelf && transition.targetState == currentState->name)
				{
					continue;
				}

				if (IsTransitionSatisfied(transition))
				{
					matchedTransition = &transition;
					break;
				}
			}

			if (!matchedTransition)
			{
				for (const AnimatorTransition& transition : currentState->transitions)
				{
					if (IsTransitionSatisfied(transition))
					{
						matchedTransition = &transition;
						break;
					}
				}
			}

			if (!matchedTransition)
			{
				return;
			}

			const AnimatorState* nextState = controller->FindStateByName(matchedTransition->targetState);
			if (!nextState)
			{
				return;
			}

			ConsumeTransitionTriggers(*matchedTransition);
			if (!EnterState(nextState, 0.0f, matchedTransition->transitionDuration))
			{
				return;
			}
		}
	}

	bool Animator::IsTransitionSatisfied(const AnimatorTransition& transition) const noexcept
	{
		if (!transition.hasExitTime && transition.conditions.empty())
		{
			return false;
		}

		if (transition.hasExitTime && GetNormalizedTime() < transition.exitTime)
		{
			return false;
		}

		for (const AnimatorCondition& condition : transition.conditions)
		{
			if (!IsConditionSatisfied(condition))
			{
				return false;
			}
		}

		return true;
	}

	bool Animator::IsConditionSatisfied(const AnimatorCondition& condition) const noexcept
	{
		const auto it = parameterValues.find(condition.parameterName);
		if (it == parameterValues.end() || it->second.type != condition.threshold.type)
		{
			return false;
		}

		switch (it->second.type)
		{
			case EAnimatorParameterType::INT:
			{
				return CompareValues(
					std::get<I32>(it->second.value),
					std::get<I32>(condition.threshold.value),
					condition.compareOp);
			}
			case EAnimatorParameterType::FLOAT:
			{
				return CompareValues(
					std::get<F32>(it->second.value),
					std::get<F32>(condition.threshold.value),
					condition.compareOp);
			}
			case EAnimatorParameterType::BOOL:
			{
				const bool current = std::get<bool>(it->second.value);
				const bool expected = std::get<bool>(condition.threshold.value);
				return condition.compareOp == EAnimatorCompareOp::NOT_EQUALS ? current != expected
																			 : current == expected;
			}
			case EAnimatorParameterType::TRIGGER:
			{
				return std::get<bool>(it->second.value);
			}
			default:
			{
				return false;
			}
		}
	}

	void Animator::ConsumeTransitionTriggers(const AnimatorTransition& transition) noexcept
	{
		for (const AnimatorCondition& condition : transition.conditions)
		{
			const auto it = parameterValues.find(condition.parameterName);
			if (it != parameterValues.end() && it->second.type == EAnimatorParameterType::TRIGGER)
			{
				it->second.value = false;
			}
		}
	}

	void Animator::AdvanceInternal(F64 effectiveDelta)
	{
		const F32  duration = GetActiveDuration();
		const F32  previousTime = playback.GetPosition();
		const bool includeStart = hasPendingInitialEvents;
		const bool hasFinished = playback.Advance(effectiveDelta, duration, loopMode);
		const F32  currentTime = playback.GetPosition();

		if (duration > 0.0f)
		{
			if (loopMode == EAnimationLoopMode::LOOP)
			{
				stateElapsedTime += std::abs(effectiveDelta);
			}
			else
			{
				stateElapsedTime = std::clamp(
					stateElapsedTime + std::abs(effectiveDelta),
					0.0,
					static_cast<F64>(duration));
			}
		}

		hasPendingInitialEvents = false;

		const U64 expectedGeneration = playGeneration;
		ApplyPose();
		ApplyCurveTracks();
		if (IsDestroyed() || GetOwner()->IsDestroyed() || !IsEnabled() || playGeneration != expectedGeneration)
		{
			return;
		}

		DispatchCrossedEvents(previousTime, currentTime, effectiveDelta, duration, includeStart);
		if (IsDestroyed() || GetOwner()->IsDestroyed() || !IsEnabled() || playGeneration != expectedGeneration)
		{
			return;
		}

		// 단발 클립은 마지막 자세와 이벤트를 적용한 뒤 컨트롤러가 없을 때만 재생을 마칩니다.
		if (hasFinished && !controller)
		{
			isPlaying = false;
		}
	}

	F32 Animator::ComputeEffectiveSpeed() const noexcept
	{
		F32 effectiveSpeed = speed;
		if (!currentState)
		{
			return effectiveSpeed;
		}

		effectiveSpeed *= currentState->speed;
		if (!currentState->speedParameter.empty())
		{
			const auto it = parameterValues.find(currentState->speedParameter);
			if (it != parameterValues.end() && it->second.type == EAnimatorParameterType::FLOAT)
			{
				effectiveSpeed *= std::get<F32>(it->second.value);
			}
		}

		return effectiveSpeed;
	}

	F32 Animator::GetActiveDuration() const noexcept
	{
		F32 duration = currentClip ? currentClip->GetDuration() : 0.0f;
		if (currentState)
		{
			for (const CurveTrack& track : currentState->curveTracks)
			{
				duration = std::max(duration, track.curve.GetDuration());
			}
		}

		return duration;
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
				const Actor* childOwner = child->GetOwner();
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

	Transform* Animator::ResolveTargetByPath(std::string_view path)
	{
		const auto it = targetCache.find(path);
		if (it != targetCache.end())
		{
			Transform* cached = it->second;
			if (cached && !cached->IsDestroyed() && !cached->GetOwner()->IsDestroyed())
			{
				return cached;
			}

			targetCache.erase(it);
		}

		Transform* resolved = FindTargetByPath(path);
		if (resolved)
		{
			targetCache.emplace(std::string(path), resolved);
		}

		return resolved;
	}

	void Animator::ApplyPose()
	{
		if (!currentClip)
		{
			return;
		}

		const F32  sampleTime = playback.GetPosition();
		const bool isBlending = blendDuration > 0.0f && !blendSources.empty();
		const F32  blendWeight = isBlending ? std::clamp(blendElapsed / blendDuration, 0.0f, 1.0f) : 1.0f;

		for (const TransformTrack& track : currentClip->GetTracks())
		{
			Transform* target = ResolveTargetByPath(track.targetPath);
			if (!target)
			{
				continue;
			}

			TransformKey pose = SampleTransform(track.keys, sampleTime);
			if (isBlending)
			{
				const auto source = std::ranges::find(blendSources, track.targetPath, &BlendSourcePose::targetPath);
				if (source != blendSources.end())
				{
					pose.position = Vector3D<F32>::Lerp(source->position, pose.position, blendWeight);
					pose.rotation = Quaternion<F32>::Slerp(source->rotation, pose.rotation, blendWeight);
					pose.scale = Vector3D<F32>::Lerp(source->scale, pose.scale, blendWeight);
				}
			}

			target->SetLocalPosition(pose.position);
			target->SetLocalRotation(pose.rotation);
			target->SetLocalScale(pose.scale);
		}
	}

	void Animator::ApplyCurveTracks()
	{
		const F32 sampleTime = playback.GetPosition();
		if (currentClip)
		{
			ApplyCurveTrackList(currentClip->GetCurveTracks(), sampleTime);
		}

		if (IsDestroyed() || GetOwner()->IsDestroyed() || !IsEnabled())
		{
			return;
		}

		if (currentState)
		{
			ApplyCurveTrackList(currentState->curveTracks, sampleTime);
		}
	}

	void Animator::ApplyCurveTrackList(std::span<const CurveTrack> tracks, F32 sampleTime)
	{
		const U64 expectedGeneration = playGeneration;
		for (const CurveTrack& track : tracks)
		{
			if (IsDestroyed() || GetOwner()->IsDestroyed() || !IsEnabled() || playGeneration != expectedGeneration)
			{
				return;
			}

			Transform* target = ResolveTargetByPath(track.targetPath);
			if (!target)
			{
				continue;
			}

			const F32              value = track.curve.Evaluate(sampleTime);
			const PropertyBindingKey scopedKey{ track.targetPath, track.propertyName };
			if (const auto scopedIt = scopedPropertySetters.find(scopedKey); scopedIt != scopedPropertySetters.end())
			{
				scopedIt->second(target->GetOwner(), value);
				continue;
			}

			if (const auto commonIt = propertySetters.find(track.propertyName); commonIt != propertySetters.end())
			{
				commonIt->second(target->GetOwner(), value);
			}
		}
	}

	void Animator::DispatchCrossedEvents(
		F32  previousTime,
		F32  currentTime,
		F64  effectiveDelta,
		F32  duration,
		bool includeStart)
	{
		std::vector<AnimationEvent> firedEvents;
		const auto                  collectSegment =
			[&](F32 minTime, F32 maxTime, bool includeMin, bool includeMax, bool descending)
		{
			const USize segmentStart = firedEvents.size();
			if (currentClip)
			{
				CollectEventsInRange(currentClip->GetEvents(), minTime, maxTime, includeMin, includeMax, firedEvents);
			}

			if (currentState)
			{
				CollectEventsInRange(currentState->events, minTime, maxTime, includeMin, includeMax, firedEvents);
			}

			if (firedEvents.size() - segmentStart <= 1)
			{
				return;
			}

			const auto beginIt = firedEvents.begin() + static_cast<std::ptrdiff_t>(segmentStart);
			if (descending)
			{
				std::stable_sort(
					beginIt,
					firedEvents.end(),
					[](const AnimationEvent& lhs, const AnimationEvent& rhs)
					{
						return lhs.time > rhs.time;
					});
			}
			else
			{
				std::stable_sort(
					beginIt,
					firedEvents.end(),
					[](const AnimationEvent& lhs, const AnimationEvent& rhs)
					{
						return lhs.time < rhs.time;
					});
			}
		};

		if (duration <= 0.0f)
		{
			if (includeStart)
			{
				collectSegment(0.0f, 0.0f, true, true, false);
			}
		}
		else if (effectiveDelta == 0.0)
		{
			if (includeStart)
			{
				collectSegment(previousTime, previousTime, true, true, false);
			}
		}
		else if (effectiveDelta > 0.0)
		{
			const F64 rawNext = static_cast<F64>(previousTime) + effectiveDelta;
			if (loopMode == EAnimationLoopMode::LOOP && rawNext >= static_cast<F64>(duration))
			{
				collectSegment(previousTime, duration, includeStart, true, false);
				collectSegment(0.0f, currentTime, true, true, false);
			}
			else
			{
				collectSegment(previousTime, currentTime, includeStart, true, false);
			}
		}
		else
		{
			const F64 rawNext = static_cast<F64>(previousTime) + effectiveDelta;
			if (loopMode == EAnimationLoopMode::LOOP && rawNext < 0.0)
			{
				collectSegment(0.0f, previousTime, true, includeStart, true);
				collectSegment(currentTime, duration, true, true, true);
			}
			else
			{
				collectSegment(currentTime, previousTime, true, includeStart, true);
			}
		}

		if (firedEvents.empty())
		{
			return;
		}

		const U64 expectedGeneration = playGeneration;
		for (const AnimationEvent& event : firedEvents)
		{
			if (IsDestroyed() || GetOwner()->IsDestroyed() || !IsEnabled() || playGeneration != expectedGeneration)
			{
				return;
			}

			if (const auto it = eventListeners.find(event.name); it != eventListeners.end())
			{
				it->second.Broadcast(event);
			}

			if (IsDestroyed() || GetOwner()->IsDestroyed() || !IsEnabled() || playGeneration != expectedGeneration)
			{
				return;
			}

			onAnimationEvent.Broadcast(event);
		}
	}
}
