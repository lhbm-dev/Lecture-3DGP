/**
 * @file
 * @brief 애니메이션 상태 머신의 조건 생성과 컨트롤러 구성 기능을 정의합니다.
 */

#include "Precompiled.hpp"
#include "AnimatorController.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace TUK
{
	AnimatorCondition AnimatorCondition::IntEquals(std::string parameterName, I32 value)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::EQUALS,
			AnimatorParameterValue::FromInt(value)
		};
	}

	AnimatorCondition AnimatorCondition::IntNotEquals(std::string parameterName, I32 value)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::NOT_EQUALS,
			AnimatorParameterValue::FromInt(value)
		};
	}

	AnimatorCondition AnimatorCondition::IntGreater(std::string parameterName, I32 value)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::GREATER,
			AnimatorParameterValue::FromInt(value)
		};
	}

	AnimatorCondition AnimatorCondition::IntLess(std::string parameterName, I32 value)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::LESS,
			AnimatorParameterValue::FromInt(value)
		};
	}

	AnimatorCondition AnimatorCondition::IntGreaterOrEqual(std::string parameterName, I32 value)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::GREATER_OR_EQUAL,
			AnimatorParameterValue::FromInt(value)
		};
	}

	AnimatorCondition AnimatorCondition::IntLessOrEqual(std::string parameterName, I32 value)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::LESS_OR_EQUAL,
			AnimatorParameterValue::FromInt(value)
		};
	}

	AnimatorCondition AnimatorCondition::FloatGreater(std::string parameterName, F32 value)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::GREATER,
			AnimatorParameterValue::FromFloat(value)
		};
	}

	AnimatorCondition AnimatorCondition::FloatLess(std::string parameterName, F32 value)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::LESS,
			AnimatorParameterValue::FromFloat(value)
		};
	}

	AnimatorCondition AnimatorCondition::FloatGreaterOrEqual(std::string parameterName, F32 value)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::GREATER_OR_EQUAL,
			AnimatorParameterValue::FromFloat(value)
		};
	}

	AnimatorCondition AnimatorCondition::FloatLessOrEqual(std::string parameterName, F32 value)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::LESS_OR_EQUAL,
			AnimatorParameterValue::FromFloat(value)
		};
	}

	AnimatorCondition AnimatorCondition::BoolTrue(std::string parameterName)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::EQUALS,
			AnimatorParameterValue::FromBool(true)
		};
	}

	AnimatorCondition AnimatorCondition::BoolFalse(std::string parameterName)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::EQUALS,
			AnimatorParameterValue::FromBool(false)
		};
	}

	AnimatorCondition AnimatorCondition::Trigger(std::string parameterName)
	{
		return AnimatorCondition{
			std::move(parameterName),
			EAnimatorCompareOp::TRIGGERED,
			AnimatorParameterValue::Trigger(true)
		};
	}

	bool AnimatorController::AddIntParameter(std::string name, I32 defaultValue)
	{
		return AddParameter(std::move(name), AnimatorParameterValue::FromInt(defaultValue));
	}

	bool AnimatorController::AddFloatParameter(std::string name, F32 defaultValue)
	{
		if (!std::isfinite(defaultValue))
		{
			return false;
		}

		return AddParameter(std::move(name), AnimatorParameterValue::FromFloat(defaultValue));
	}

	bool AnimatorController::AddBoolParameter(std::string name, bool defaultValue)
	{
		return AddParameter(std::move(name), AnimatorParameterValue::FromBool(defaultValue));
	}

	bool AnimatorController::AddTriggerParameter(std::string name)
	{
		return AddParameter(std::move(name), AnimatorParameterValue::Trigger(false));
	}

	AnimatorState* AnimatorController::AddState(
		std::string          name,
		const AnimationClip* clip,
		EAnimationLoopMode   loopMode,
		F32                  speed)
	{
		if (name.empty() || !std::isfinite(speed) || FindStateByName(name))
		{
			return nullptr;
		}

		states.push_back(AnimatorState{ std::move(name), clip, loopMode, speed, {}, {}, {}, {} });
		AnimatorState& addedState = states.back();
		if (defaultState.empty())
		{
			defaultState = addedState.name;
		}

		return &addedState;
	}

	bool AnimatorController::SetDefaultState(std::string_view stateName) noexcept
	{
		const AnimatorState* state = FindStateByName(stateName);
		if (!state)
		{
			return false;
		}

		defaultState = state->name;
		return true;
	}

	bool AnimatorController::AddTransition(std::string_view fromState, AnimatorTransition transition)
	{
		AnimatorState* source = FindStateByName(fromState);
		if (!source || !FindStateByName(transition.targetState))
		{
			return false;
		}

		if (!std::isfinite(transition.exitTime) || !std::isfinite(transition.transitionDuration) ||
			transition.transitionDuration < 0.0f)
		{
			return false;
		}

		transition.exitTime = std::clamp(transition.exitTime, 0.0f, 1.0f);
		source->transitions.push_back(std::move(transition));
		return true;
	}

	bool AnimatorController::AddAnyStateTransition(AnimatorTransition transition)
	{
		if (!FindStateByName(transition.targetState))
		{
			return false;
		}

		if (!std::isfinite(transition.exitTime) || !std::isfinite(transition.transitionDuration) ||
			transition.transitionDuration < 0.0f)
		{
			return false;
		}

		transition.exitTime = std::clamp(transition.exitTime, 0.0f, 1.0f);
		anyStateTransitions.push_back(std::move(transition));
		return true;
	}

	bool AnimatorController::AddStateCurveTrack(
		std::string_view stateName,
		std::string      targetPath,
		std::string      propertyName,
		AnimationCurve   curve)
	{
		AnimatorState* state = FindStateByName(stateName);
		if (!state || propertyName.empty() || !curve.IsValid())
		{
			return false;
		}

		state->curveTracks.push_back(CurveTrack{ std::move(targetPath), std::move(propertyName), std::move(curve) });
		return true;
	}

	bool AnimatorController::AddStateEventAtTime(
		std::string_view stateName,
		F32              time,
		std::string      eventName,
		I32              intValue,
		F32              floatValue,
		std::string      stringValue)
	{
		AnimatorState* state = FindStateByName(stateName);
		if (!state || eventName.empty() || !std::isfinite(time) || time < 0.0f)
		{
			return false;
		}

		F32 eventTime = time;
		if (state->clip && std::isfinite(state->clip->GetDuration()) && state->clip->GetDuration() >= 0.0f)
		{
			eventTime = std::clamp(eventTime, 0.0f, state->clip->GetDuration());
		}

		AnimationEvent event{ eventTime, std::move(eventName), intValue, floatValue, std::move(stringValue) };
		const auto     position = std::ranges::upper_bound(state->events, event.time, {}, &AnimationEvent::time);
		state->events.insert(position, std::move(event));
		return true;
	}

	bool AnimatorController::AddStateEventAtFrame(
		std::string_view stateName,
		I32              frame,
		std::string      eventName,
		I32              intValue,
		F32              floatValue,
		std::string      stringValue)
	{
		const AnimatorState* state = FindStateByName(stateName);
		if (!state || !state->clip || frame < 0)
		{
			return false;
		}

		const F32 sampleRate = state->clip->GetSampleRate();
		if (!std::isfinite(sampleRate) || sampleRate <= 0.0f)
		{
			return false;
		}

		return AddStateEventAtTime(
			stateName,
			static_cast<F32>(frame) / sampleRate,
			std::move(eventName),
			intValue,
			floatValue,
			std::move(stringValue));
	}

	const AnimatorParameter* AnimatorController::FindParameterByName(std::string_view name) const noexcept
	{
		const auto it = std::ranges::find(parameters, name, &AnimatorParameter::name);
		return it == parameters.end() ? nullptr : &(*it);
	}

	const AnimatorState* AnimatorController::FindStateByName(std::string_view name) const noexcept
	{
		const auto it = std::ranges::find(states, name, &AnimatorState::name);
		return it == states.end() ? nullptr : &(*it);
	}

	AnimatorState* AnimatorController::FindStateByName(std::string_view name) noexcept
	{
		const auto it = std::ranges::find(states, name, &AnimatorState::name);
		return it == states.end() ? nullptr : &(*it);
	}

	bool AnimatorController::AddParameter(std::string name, AnimatorParameterValue defaultValue)
	{
		if (name.empty() || FindParameterByName(name))
		{
			return false;
		}

		parameters.push_back(AnimatorParameter{ std::move(name), defaultValue });
		return true;
	}
}
