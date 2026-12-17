/**
 * @file
 * @brief 애니메이션 상태 머신의 파라미터, 조건, 전이와 컨트롤러 인터페이스를 선언합니다.
 */

#pragma once

#include <span>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include "../Core/Types.hpp"

#include "AnimationClip.hpp"
#include "AnimationPlayback.hpp"

namespace TUK
{
	/**
	 * @enum EAnimatorParameterType
	 * @brief 애니메이터 상태 전이 조건에서 사용하는 파라미터의 자료형을 정의합니다.
	 */
	enum class EAnimatorParameterType
	{
		/**
		 * @brief 32비트 부호 있는 정수 파라미터를 의미합니다.
		 */
		INT,

		/**
		 * @brief 32비트 부동소수점 실수 파라미터를 의미합니다.
		 */
		FLOAT,

		/**
		 * @brief 참·거짓 불리언 파라미터를 의미합니다.
		 */
		BOOL,

		/**
		 * @brief 전이가 성립하면 자동으로 해제되는 일회성 신호 파라미터를 의미합니다.
		 */
		TRIGGER
	};

	/**
	 * @enum EAnimatorCompareOp
	 * @brief 상태 전이 조건에서 파라미터 값을 비교하는 연산자를 정의합니다.
	 */
	enum class EAnimatorCompareOp
	{
		/**
		 * @brief 두 값이 같을 때 참이 되는 비교를 의미합니다.
		 */
		EQUALS,

		/**
		 * @brief 두 값이 다를 때 참이 되는 비교를 의미합니다.
		 */
		NOT_EQUALS,

		/**
		 * @brief 파라미터 값이 기준값보다 클 때 참이 되는 비교를 의미합니다.
		 */
		GREATER,

		/**
		 * @brief 파라미터 값이 기준값보다 작을 때 참이 되는 비교를 의미합니다.
		 */
		LESS,

		/**
		 * @brief 파라미터 값이 기준값 이상일 때 참이 되는 비교를 의미합니다.
		 */
		GREATER_OR_EQUAL,

		/**
		 * @brief 파라미터 값이 기준값 이하일 때 참이 되는 비교를 의미합니다.
		 */
		LESS_OR_EQUAL,

		/**
		 * @brief 트리거 파라미터가 활성화되었을 때 참이 되는 비교를 의미합니다.
		 */
		TRIGGERED
	};

	/**
	 * @struct AnimatorParameterValue
	 * @brief 애니메이터 파라미터의 타입과 값을 함께 보관하는 형식을 정의합니다.
	 */
	struct AnimatorParameterValue final
	{
		/**
		 * @brief 정수 파라미터 값을 생성합니다.
		 * @param[in] value 저장할 정수 값
		 * @return 정수 타입의 파라미터 값
		 */
		[[nodiscard]] static AnimatorParameterValue FromInt(I32 value) noexcept;

		/**
		 * @brief 실수 파라미터 값을 생성합니다.
		 * @param[in] value 저장할 실수 값
		 * @return 실수 타입의 파라미터 값
		 */
		[[nodiscard]] static AnimatorParameterValue FromFloat(F32 value) noexcept;

		/**
		 * @brief 불리언 파라미터 값을 생성합니다.
		 * @param[in] value 저장할 불리언 값
		 * @return 불리언 타입의 파라미터 값
		 */
		[[nodiscard]] static AnimatorParameterValue FromBool(bool value) noexcept;

		/**
		 * @brief 트리거 파라미터 값을 생성합니다.
		 * @param[in] isSet 초기 활성화 여부
		 * @return 트리거 타입의 파라미터 값
		 */
		[[nodiscard]] static AnimatorParameterValue Trigger(bool isSet = false) noexcept;

		/**
		 * @brief 해당 값이 나타내는 파라미터의 자료형.
		 */
		EAnimatorParameterType type = EAnimatorParameterType::BOOL;

		/**
		 * @brief 실제 저장된 파라미터 값.
		 */
		std::variant<I32, F32, bool> value = false;
	};

	/**
	 * @struct AnimatorParameter
	 * @brief 컨트롤러에 등록된 파라미터의 이름과 기본값을 정의합니다.
	 */
	struct AnimatorParameter final
	{
		/**
		 * @brief 파라미터를 조회하고 갱신할 때 사용하는 이름.
		 */
		std::string name;

		/**
		 * @brief 애니메이터 초기화 시 적용할 기본 타입과 값.
		 */
		AnimatorParameterValue defaultValue;
	};

	/**
	 * @struct AnimatorCondition
	 * @brief 상태 전이가 발생하기 위해 충족해야 하는 단일 파라미터 조건을 정의합니다.
	 */
	struct AnimatorCondition final
	{
		/**
		 * @brief 정수 파라미터가 지정한 값과 같은 조건을 생성합니다.
		 * @param[in] parameterName 검사할 정수 파라미터 이름
		 * @param[in] value 비교할 기준 정수 값
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition IntEquals(std::string parameterName, I32 value);

		/**
		 * @brief 정수 파라미터가 지정한 값과 다른 조건을 생성합니다.
		 * @param[in] parameterName 검사할 정수 파라미터 이름
		 * @param[in] value 비교할 기준 정수 값
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition IntNotEquals(std::string parameterName, I32 value);

		/**
		 * @brief 정수 파라미터가 지정한 값보다 큰 조건을 생성합니다.
		 * @param[in] parameterName 검사할 정수 파라미터 이름
		 * @param[in] value 비교할 기준 정수 값
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition IntGreater(std::string parameterName, I32 value);

		/**
		 * @brief 정수 파라미터가 지정한 값보다 작은 조건을 생성합니다.
		 * @param[in] parameterName 검사할 정수 파라미터 이름
		 * @param[in] value 비교할 기준 정수 값
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition IntLess(std::string parameterName, I32 value);

		/**
		 * @brief 정수 파라미터가 지정한 값 이상인 조건을 생성합니다.
		 * @param[in] parameterName 검사할 정수 파라미터 이름
		 * @param[in] value 비교할 기준 정수 값
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition IntGreaterOrEqual(std::string parameterName, I32 value);

		/**
		 * @brief 정수 파라미터가 지정한 값 이하인 조건을 생성합니다.
		 * @param[in] parameterName 검사할 정수 파라미터 이름
		 * @param[in] value 비교할 기준 정수 값
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition IntLessOrEqual(std::string parameterName, I32 value);

		/**
		 * @brief 실수 파라미터가 지정한 값보다 큰 조건을 생성합니다.
		 * @param[in] parameterName 검사할 실수 파라미터 이름
		 * @param[in] value 비교할 기준 실수 값
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition FloatGreater(std::string parameterName, F32 value);

		/**
		 * @brief 실수 파라미터가 지정한 값보다 작은 조건을 생성합니다.
		 * @param[in] parameterName 검사할 실수 파라미터 이름
		 * @param[in] value 비교할 기준 실수 값
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition FloatLess(std::string parameterName, F32 value);

		/**
		 * @brief 실수 파라미터가 지정한 값 이상인 조건을 생성합니다.
		 * @param[in] parameterName 검사할 실수 파라미터 이름
		 * @param[in] value 비교할 기준 실수 값
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition FloatGreaterOrEqual(std::string parameterName, F32 value);

		/**
		 * @brief 실수 파라미터가 지정한 값 이하인 조건을 생성합니다.
		 * @param[in] parameterName 검사할 실수 파라미터 이름
		 * @param[in] value 비교할 기준 실수 값
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition FloatLessOrEqual(std::string parameterName, F32 value);

		/**
		 * @brief 불리언 파라미터가 참인 조건을 생성합니다.
		 * @param[in] parameterName 검사할 불리언 파라미터 이름
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition BoolTrue(std::string parameterName);

		/**
		 * @brief 불리언 파라미터가 거짓인 조건을 생성합니다.
		 * @param[in] parameterName 검사할 불리언 파라미터 이름
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition BoolFalse(std::string parameterName);

		/**
		 * @brief 트리거 파라미터가 활성화된 조건을 생성합니다.
		 * @param[in] parameterName 검사할 트리거 파라미터 이름
		 * @return 생성한 전이 조건
		 */
		[[nodiscard]] static AnimatorCondition Trigger(std::string parameterName);

		/**
		 * @brief 조건 판정에 사용할 파라미터 이름.
		 */
		std::string parameterName;

		/**
		 * @brief 파라미터 값에 적용할 비교 연산자.
		 */
		EAnimatorCompareOp compareOp = EAnimatorCompareOp::EQUALS;

		/**
		 * @brief 비교 기준으로 사용할 값.
		 */
		AnimatorParameterValue threshold;
	};

	/**
	 * @struct AnimatorTransition
	 * @brief 한 상태에서 다른 상태로 전환할 조건과 보간 설정을 정의합니다.
	 */
	struct AnimatorTransition final
	{
		/**
		 * @brief 전환할 대상 상태의 이름.
		 */
		std::string targetState;

		/**
		 * @brief 전이 성립을 위해 모두 참이어야 하는 조건 목록.
		 */
		std::vector<AnimatorCondition> conditions;

		/**
		 * @brief 정규화 재생 시각 기준의 종료 시점을 사용할지 여부.
		 */
		bool hasExitTime = false;

		/**
		 * @brief 전이를 허용할 정규화 재생 시각(0 이상 1 이하).
		 */
		F32 exitTime = 1.0f;

		/**
		 * @brief 이전 자세에서 다음 상태로 보간할 초 단위 전환 시간. 0 이하면 즉시 전환합니다.
		 */
		F32 transitionDuration = 0.0f;

		/**
		 * @brief Any State 전이에서 현재 상태 자신으로 다시 진입할 수 있는지 여부.
		 */
		bool canTransitionToSelf = false;
	};

	/**
	 * @struct AnimatorState
	 * @brief 상태 머신의 단일 애니메이션 상태와 클립, 배속, 추가 커브·이벤트 및 전이 목록을 정의합니다.
	 */
	struct AnimatorState final
	{
		/**
		 * @brief 상태를 식별하는 고유 이름.
		 */
		std::string name;

		/**
		 * @brief 해당 상태에서 재생할 비소유 클립 포인터.
		 */
		const AnimationClip* clip = nullptr;

		/**
		 * @brief 해당 상태 클립의 반복 재생 방식.
		 */
		EAnimationLoopMode loopMode = EAnimationLoopMode::LOOP;

		/**
		 * @brief 상태 자체의 기본 재생 배속.
		 */
		F32 speed = 1.0f;

		/**
		 * @brief 기본 배속에 곱할 실수 파라미터 이름. 비어 있으면 기본 배속만 사용합니다.
		 */
		std::string speedParameter;

		/**
		 * @brief 공유 클립을 수정하지 않고 해당 상태에서만 추가로 평가할 프로퍼티 커브 목록.
		 */
		std::vector<CurveTrack> curveTracks;

		/**
		 * @brief 공유 클립을 수정하지 않고 해당 상태에서만 추가로 발행할 시간순 이벤트 목록.
		 */
		std::vector<AnimationEvent> events;

		/**
		 * @brief 해당 상태에서 다른 상태로 나가는 전이 규칙 목록.
		 */
		std::vector<AnimatorTransition> transitions;
	};

	/**
	 * @class AnimatorController
	 * @brief 여러 애니메이터 인스턴스가 공유할 수 있는 상태 머신 정의 기능을 제공합니다.
	 * @note 등록된 클립의 수명은 해당 컨트롤러를 사용하는 동안 호출자가 보장해야 합니다.
	 */
	class AnimatorController final
	{
	public:
		/**
		 * @brief 정수 파라미터를 기본값과 함께 등록합니다.
		 * @param[in] name 파라미터 이름
		 * @param[in] defaultValue 초기 정수 값
		 * @return 등록 성공 여부
		 * @retval false 이름이 비었거나 같은 이름의 파라미터가 이미 있는 경우
		 */
		bool AddIntParameter(std::string name, I32 defaultValue = 0);

		/**
		 * @brief 실수 파라미터를 기본값과 함께 등록합니다.
		 * @param[in] name 파라미터 이름
		 * @param[in] defaultValue 초기 실수 값
		 * @return 등록 성공 여부
		 * @retval false 이름이 비었거나 중복되었거나 기본값이 비유한인 경우
		 */
		bool AddFloatParameter(std::string name, F32 defaultValue = 0.0f);

		/**
		 * @brief 불리언 파라미터를 기본값과 함께 등록합니다.
		 * @param[in] name 파라미터 이름
		 * @param[in] defaultValue 초기 불리언 값
		 * @return 등록 성공 여부
		 * @retval false 이름이 비었거나 중복된 경우
		 */
		bool AddBoolParameter(std::string name, bool defaultValue = false);

		/**
		 * @brief 전이 시 자동 해제되는 트리거 파라미터를 등록합니다.
		 * @param[in] name 파라미터 이름
		 * @return 등록 성공 여부
		 * @retval false 이름이 비었거나 중복된 경우
		 */
		bool AddTriggerParameter(std::string name);

		/**
		 * @brief 새 애니메이션 상태를 등록합니다. 첫 번째로 등록한 상태는 기본 진입 상태가 됩니다.
		 * @param[in] name 상태 이름
		 * @param[in] clip 해당 상태에서 재생할 비소유 클립 포인터
		 * @param[in] loopMode 반복 재생 방식
		 * @param[in] speed 상태 기본 재생 배속
		 * @return 추가된 상태의 포인터
		 * @retval nullptr 이름이 비었거나 중복되었거나 배속이 비유한인 경우
		 */
		AnimatorState* AddState(
			std::string          name,
			const AnimationClip* clip,
			EAnimationLoopMode   loopMode = EAnimationLoopMode::LOOP,
			F32                  speed = 1.0f);

		/**
		 * @brief 컨트롤러 연결 시 자동으로 진입할 기본 상태를 지정합니다.
		 * @param[in] stateName 기본으로 설정할 상태 이름
		 * @return 대상 상태를 찾아 설정했는지 여부
		 */
		bool SetDefaultState(std::string_view stateName) noexcept;

		/**
		 * @brief 지정한 상태에서 나가는 전이 규칙을 추가합니다.
		 * @param[in] fromState 출발 상태 이름
		 * @param[in] transition 추가할 전이 규칙
		 * @return 출발 상태와 대상 상태가 유효해 추가되었는지 여부
		 */
		bool AddTransition(std::string_view fromState, AnimatorTransition transition);

		/**
		 * @brief 현재 상태와 무관하게 검사하는 Any State 전이 규칙을 추가합니다.
		 * @param[in] transition 추가할 전이 규칙
		 * @return 대상 상태가 유효해 추가되었는지 여부
		 */
		bool AddAnyStateTransition(AnimatorTransition transition);

		/**
		 * @brief 지정한 상태에 프로퍼티 커브 트랙을 추가합니다.
		 * @param[in] stateName 커브를 추가할 상태 이름
		 * @param[in] targetPath 대상 노드의 상대 경로, 빈 경로는 루트 액터
		 * @param[in] propertyName 애니메이터에서 바인딩할 프로퍼티 이름
		 * @param[in] curve 평가할 스칼라 커브
		 * @return 상태와 커브가 유효해 추가되었는지 여부
		 */
		bool AddStateCurveTrack(
			std::string_view stateName,
			std::string      targetPath,
			std::string      propertyName,
			AnimationCurve   curve);

		/**
		 * @brief 지정한 상태의 특정 시각에 발생할 이벤트를 추가합니다.
		 * @param[in] stateName 이벤트를 추가할 상태 이름
		 * @param[in] time 이벤트 발생 시각(초)
		 * @param[in] eventName 이벤트 이름
		 * @param[in] intValue 선택적 정수 인자
		 * @param[in] floatValue 선택적 실수 인자
		 * @param[in] stringValue 선택적 문자열 인자
		 * @return 상태와 이벤트가 유효해 추가되었는지 여부
		 */
		bool AddStateEventAtTime(
			std::string_view stateName,
			F32              time,
			std::string      eventName,
			I32              intValue = 0,
			F32              floatValue = 0.0f,
			std::string      stringValue = {});

		/**
		 * @brief 지정한 상태 클립의 샘플링 빈도를 기준으로 특정 프레임에 발생할 이벤트를 추가합니다.
		 * @param[in] stateName 이벤트를 추가할 상태 이름
		 * @param[in] frame 이벤트가 발생할 0 기반 프레임 번호
		 * @param[in] eventName 이벤트 이름
		 * @param[in] intValue 선택적 정수 인자
		 * @param[in] floatValue 선택적 실수 인자
		 * @param[in] stringValue 선택적 문자열 인자
		 * @return 상태, 클립 샘플링 빈도와 프레임이 유효해 추가되었는지 여부
		 */
		bool AddStateEventAtFrame(
			std::string_view stateName,
			I32              frame,
			std::string      eventName,
			I32              intValue = 0,
			F32              floatValue = 0.0f,
			std::string      stringValue = {});

		/**
		 * @brief 지정한 이름의 파라미터 정의를 찾습니다.
		 * @param[in] name 찾을 파라미터 이름
		 * @return 일치하는 파라미터 정의 포인터
		 * @retval nullptr 일치하는 파라미터가 없는 경우
		 */
		[[nodiscard]] const AnimatorParameter* FindParameterByName(std::string_view name) const noexcept;

		/**
		 * @brief 지정한 이름의 상태를 찾습니다.
		 * @param[in] name 찾을 상태 이름
		 * @return 일치하는 상태 포인터
		 * @retval nullptr 일치하는 상태가 없는 경우
		 */
		[[nodiscard]] const AnimatorState* FindStateByName(std::string_view name) const noexcept;

		/**
		 * @brief 지정한 이름의 수정 가능한 상태를 찾습니다.
		 * @param[in] name 찾을 상태 이름
		 * @return 일치하는 상태 포인터
		 * @retval nullptr 일치하는 상태가 없는 경우
		 */
		[[nodiscard]] AnimatorState* FindStateByName(std::string_view name) noexcept;

		/**
		 * @brief 등록된 모든 파라미터 정의 목록을 반환합니다.
		 * @return 파라미터 정의의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const AnimatorParameter> GetParameters() const noexcept;

		/**
		 * @brief 등록된 모든 상태 목록을 반환합니다.
		 * @return 상태의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const AnimatorState> GetStates() const noexcept;

		/**
		 * @brief 등록된 모든 Any State 전이 목록을 반환합니다.
		 * @return Any State 전이의 읽기 전용 범위
		 */
		[[nodiscard]] std::span<const AnimatorTransition> GetAnyStateTransitions() const noexcept;

		/**
		 * @brief 기본 진입 상태의 이름을 반환합니다.
		 * @return 기본 상태 이름, 등록된 상태가 없으면 빈 문자열 뷰
		 */
		[[nodiscard]] std::string_view GetDefaultStateName() const noexcept;

	private:
		/**
		 * @brief 파라미터 정의를 중복 없이 목록에 등록합니다.
		 * @param[in] name 등록할 파라미터 이름
		 * @param[in] defaultValue 파라미터 기본 타입과 값
		 * @return 등록 성공 여부
		 */
		bool AddParameter(std::string name, AnimatorParameterValue defaultValue);

		/**
		 * @brief 컨트롤러에 등록된 파라미터 정의 목록.
		 */
		std::vector<AnimatorParameter> parameters;

		/**
		 * @brief 컨트롤러에 등록된 애니메이션 상태 목록.
		 */
		std::vector<AnimatorState> states;

		/**
		 * @brief 현재 상태와 무관하게 검사하는 Any State 전이 목록.
		 */
		std::vector<AnimatorTransition> anyStateTransitions;

		/**
		 * @brief 초기 진입 시 재생할 기본 상태 이름.
		 */
		std::string defaultState;
	};

	inline AnimatorParameterValue AnimatorParameterValue::FromInt(I32 value) noexcept
	{
		return AnimatorParameterValue{ EAnimatorParameterType::INT, value };
	}

	inline AnimatorParameterValue AnimatorParameterValue::FromFloat(F32 value) noexcept
	{
		return AnimatorParameterValue{ EAnimatorParameterType::FLOAT, value };
	}

	inline AnimatorParameterValue AnimatorParameterValue::FromBool(bool value) noexcept
	{
		return AnimatorParameterValue{ EAnimatorParameterType::BOOL, value };
	}

	inline AnimatorParameterValue AnimatorParameterValue::Trigger(bool isSet) noexcept
	{
		return AnimatorParameterValue{ EAnimatorParameterType::TRIGGER, isSet };
	}

	inline std::span<const AnimatorParameter> AnimatorController::GetParameters() const noexcept
	{
		return parameters;
	}

	inline std::span<const AnimatorState> AnimatorController::GetStates() const noexcept
	{
		return states;
	}

	inline std::span<const AnimatorTransition> AnimatorController::GetAnyStateTransitions() const noexcept
	{
		return anyStateTransitions;
	}

	inline std::string_view AnimatorController::GetDefaultStateName() const noexcept
	{
		return defaultState;
	}
}
