/**
 * @file
 * @brief 상태 머신, 변환 클립, 프로퍼티 커브와 이벤트를 구동하는 애니메이터 컴포넌트를 선언합니다.
 */

#pragma once

#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "../Core/Delegate.hpp"
#include "../Core/Types.hpp"

#include "../Content/AnimationClip.hpp"
#include "../Content/AnimationPlayback.hpp"
#include "../Content/AnimatorController.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "ComponentBase.hpp"

namespace TUK
{
	class Actor;
	class Transform;

	/**
	 * @enum EAnimatorUpdateMode
	 * @brief 애니메이터가 재생 시간을 진행할 때 참조할 시간 척도를 정의합니다.
	 */
	enum class EAnimatorUpdateMode
	{
		/**
		 * @brief 게임 시간 배율이 적용된 일반 경과 시간을 사용하는 방식을 의미합니다.
		 */
		NORMAL,

		/**
		 * @brief 게임 시간 배율과 무관한 비스케일 경과 시간을 사용하는 방식을 의미합니다.
		 */
		UNSCALED
	};

	/**
	 * @struct AnimatorStateChange
	 * @brief 상태 머신에서 활성 상태가 바뀔 때 전달하는 전환 정보를 정의합니다.
	 */
	struct AnimatorStateChange final
	{
		/**
		 * @brief 전환 직전의 상태 이름. 초기 진입이면 비어 있습니다.
		 */
		std::string previousState;

		/**
		 * @brief 새로 진입한 상태 이름.
		 */
		std::string currentState;
	};

	/**
	 * @class Animator
	 * @brief 상태 머신과 클립 재생, 프로퍼티 커브 바인딩, 프레임 이벤트 발행 기능을 제공합니다.
	 */
	class Animator final : public ComponentBase
	{
	public:
		/**
		 * @brief 프로퍼티 커브의 평가 값을 대상 액터에 적용하는 콜백 타입을 정의합니다.
		 */
		using PropertySetter = Action<Actor*, F32>;

		/**
		 * @brief 애니메이션 이벤트를 수신하는 콜백 타입을 정의합니다.
		 */
		using EventCallback = Action<const AnimationEvent&>;

		/**
		 * @brief 등록된 애니메이션 이벤트 리스너를 식별하는 번호 타입을 정의합니다.
		 */
		using EventListenerId = Delegate<const AnimationEvent&>::ListenerId;

		using ComponentBase::ComponentBase;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @param[in,out] context 시간 서브시스템에 접근할 컨텍스트
		 */
		void OnUpdate(SystemContext& context) override;

		/**
		 * @brief 상태 머신 컨트롤러를 연결하고 파라미터를 기본값으로 초기화한 뒤 기본 상태에 진입합니다.
		 * @param[in] newController 연결할 비소유 컨트롤러 포인터, 널 값이면 연결 해제
		 * @return 컨트롤러 연결 및 초기 상태 진입에 성공했는지 여부
		 * @note 연결된 컨트롤러와 등록된 클립은 재생하는 동안 유효해야 합니다.
		 */
		bool SetController(const AnimatorController* newController);

		/**
		 * @brief 현재 연결된 상태 머신 컨트롤러를 반환합니다.
		 * @return 연결된 컨트롤러 포인터
		 * @retval nullptr 컨트롤러가 연결되지 않은 경우
		 */
		[[nodiscard]] const AnimatorController* GetController() const noexcept;

		/**
		 * @brief 연결된 컨트롤러의 지정한 상태로 즉시 전환해 재생합니다.
		 * @param[in] stateName 진입할 상태 이름
		 * @param[in] normalizedTime 시작할 정규화 시각(0 이상 1 이하)
		 * @return 대상 상태를 찾아 전환했는지 여부
		 */
		bool Play(std::string_view stateName, F32 normalizedTime = 0.0f);

		/**
		 * @brief 컨트롤러 없이 단일 클립을 직접 재생합니다.
		 * @param[in] clip 재생할 비소유 클립 포인터
		 * @param[in] mode 반복 재생 방식
		 * @return 클립 재생을 시작했는지 여부
		 * @note 클립은 재생하는 동안 유효해야 합니다.
		 */
		bool Play(const AnimationClip* clip, EAnimationLoopMode mode = EAnimationLoopMode::ONCE);

		/**
		 * @brief 현재 자세를 유지한 채 클립 및 상태 머신 재생을 정지합니다.
		 */
		void Stop() noexcept;

		/**
		 * @brief 외부에서 지정한 변화량만큼 현재 클립 재생을 직접 진행합니다.
		 * @param[in] deltaTime 부호가 있는 재생 위치 변화량(초 또는 정규화 단위)
		 */
		void Advance(F64 deltaTime);

		/**
		 * @brief 재생 시간 갱신에 사용할 시간 척도를 반환합니다.
		 * @return 현재 시간 갱신 모드
		 */
		[[nodiscard]] EAnimatorUpdateMode GetUpdateMode() const noexcept;

		/**
		 * @brief 재생 시간 갱신에 사용할 시간 척도를 설정합니다.
		 * @param[in] mode 새 시간 갱신 모드
		 */
		void SetUpdateMode(EAnimatorUpdateMode mode) noexcept;

		/**
		 * @brief 한 프레임에 적용할 최대 경과 시간 상한을 반환합니다.
		 * @return 최대 경과 시간(초), 0 이하면 제한 없음
		 */
		[[nodiscard]] F32 GetMaxDeltaTime() const noexcept;

		/**
		 * @brief 한 프레임에 적용할 최대 경과 시간 상한을 설정합니다.
		 * @param[in] value 최대 경과 시간(초), 0 이하면 제한 없음
		 */
		void SetMaxDeltaTime(F32 value) noexcept;

		/**
		 * @brief 해당 애니메이터의 전체 재생 배속을 반환합니다.
		 * @return 전체 재생 배속
		 */
		[[nodiscard]] F32 GetSpeed() const noexcept;

		/**
		 * @brief 해당 애니메이터의 전체 재생 배속을 설정합니다.
		 * @param[in] value 전체 재생 배속(음수이면 역재생, 0이면 정지)
		 */
		void SetSpeed(F32 value) noexcept;

		/**
		 * @brief 현재 클립 또는 상태가 활성 재생 중인지 확인합니다.
		 * @return 재생 중이면 참
		 */
		[[nodiscard]] bool IsPlaying() const noexcept;

		/**
		 * @brief 상태 머신에서 현재 활성화된 상태 이름을 반환합니다.
		 * @return 현재 상태 이름, 컨트롤러를 사용하지 않으면 빈 문자열 뷰
		 */
		[[nodiscard]] std::string_view GetCurrentStateName() const noexcept;

		/**
		 * @brief 현재 재생 중인 클립을 반환합니다.
		 * @return 현재 클립의 비소유 포인터
		 * @retval nullptr 재생 중인 클립이 없는 경우
		 */
		[[nodiscard]] const AnimationClip* GetCurrentClip() const noexcept;

		/**
		 * @brief 현재 클립의 초 단위 재생 시각을 반환합니다.
		 * @return 초 단위 재생 시각
		 */
		[[nodiscard]] F32 GetPlaybackTime() const noexcept;

		/**
		 * @brief 현재 상태의 정규화 재생 진행률을 반환합니다.
		 * @return 클립 길이 대비 누적 진행률(반복 재생 시 1을 초과할 수 있음)
		 */
		[[nodiscard]] F32 GetNormalizedTime() const noexcept;

		/**
		 * @brief 지정한 정수 파라미터의 값을 설정합니다.
		 * @param[in] name 파라미터 이름
		 * @param[in] value 설정할 정수 값
		 * @return 일치하는 정수 파라미터가 있어 갱신되었는지 여부
		 */
		bool SetInt(std::string_view name, I32 value) noexcept;

		/**
		 * @brief 지정한 정수 파라미터의 현재 값을 조회합니다.
		 * @param[in] name 파라미터 이름
		 * @param[in] fallback 파라미터가 없을 때 반환할 기본값
		 * @return 파라미터의 정수 값
		 */
		[[nodiscard]] I32 GetInt(std::string_view name, I32 fallback = 0) const noexcept;

		/**
		 * @brief 지정한 실수 파라미터의 값을 설정합니다.
		 * @param[in] name 파라미터 이름
		 * @param[in] value 설정할 실수 값
		 * @return 일치하는 실수 파라미터가 있고 값이 유한해 갱신되었는지 여부
		 */
		bool SetFloat(std::string_view name, F32 value) noexcept;

		/**
		 * @brief 지정한 실수 파라미터의 현재 값을 조회합니다.
		 * @param[in] name 파라미터 이름
		 * @param[in] fallback 파라미터가 없을 때 반환할 기본값
		 * @return 파라미터의 실수 값
		 */
		[[nodiscard]] F32 GetFloat(std::string_view name, F32 fallback = 0.0f) const noexcept;

		/**
		 * @brief 지정한 불리언 파라미터의 값을 설정합니다.
		 * @param[in] name 파라미터 이름
		 * @param[in] value 설정할 불리언 값
		 * @return 일치하는 불리언 파라미터가 있어 갱신되었는지 여부
		 */
		bool SetBool(std::string_view name, bool value) noexcept;

		/**
		 * @brief 지정한 불리언 파라미터의 현재 값을 조회합니다.
		 * @param[in] name 파라미터 이름
		 * @param[in] fallback 파라미터가 없을 때 반환할 기본값
		 * @return 파라미터의 불리언 값
		 */
		[[nodiscard]] bool GetBool(std::string_view name, bool fallback = false) const noexcept;

		/**
		 * @brief 지정한 트리거 파라미터를 활성화합니다.
		 * @param[in] name 트리거 파라미터 이름
		 * @return 일치하는 트리거 파라미터가 있어 활성화되었는지 여부
		 */
		bool SetTrigger(std::string_view name) noexcept;

		/**
		 * @brief 지정한 트리거 파라미터의 활성화 상태를 해제합니다.
		 * @param[in] name 트리거 파라미터 이름
		 * @return 일치하는 트리거 파라미터가 있어 해제되었는지 여부
		 */
		bool ResetTrigger(std::string_view name) noexcept;

		/**
		 * @brief 프로퍼티 이름과 일치하는 모든 커브 트랙에 적용 콜백을 연결합니다.
		 * @param[in] propertyName 커브 트랙의 프로퍼티 이름
		 * @param[in] setter 평가한 스칼라 값을 대상 액터에 적용할 콜백
		 */
		void BindProperty(std::string propertyName, PropertySetter setter);

		/**
		 * @brief 지정한 대상 경로와 프로퍼티 이름 조합의 커브 트랙에 적용 콜백을 연결합니다.
		 * @param[in] targetPath 대상 노드의 상대 경로, 빈 경로는 루트 액터
		 * @param[in] propertyName 커브 트랙의 프로퍼티 이름
		 * @param[in] setter 평가한 스칼라 값을 대상 액터에 적용할 콜백
		 */
		void BindProperty(std::string targetPath, std::string propertyName, PropertySetter setter);

		/**
		 * @brief 지정한 프로퍼티 이름의 공통 커브 바인딩을 해제합니다.
		 * @param[in] propertyName 해제할 프로퍼티 이름
		 */
		void UnbindProperty(std::string_view propertyName) noexcept;

		/**
		 * @brief 지정한 대상 경로와 프로퍼티 이름 조합의 커브 바인딩을 해제합니다.
		 * @param[in] targetPath 대상 노드의 상대 경로
		 * @param[in] propertyName 해제할 프로퍼티 이름
		 */
		void UnbindProperty(std::string_view targetPath, std::string_view propertyName) noexcept;

		/**
		 * @brief 지정한 이름의 애니메이션 이벤트가 발행될 때 호출할 콜백을 등록합니다.
		 * @param[in] eventName 구독할 이벤트 이름
		 * @param[in] callback 이벤트 발행 시 실행할 콜백
		 * @return 등록 해제에 사용할 리스너 식별자
		 */
		EventListenerId BindEvent(std::string eventName, EventCallback callback);

		/**
		 * @brief 지정한 이름의 애니메이션 이벤트에서 리스너를 해제합니다.
		 * @param[in] eventName 구독을 해제할 이벤트 이름
		 * @param[in] id 등록 시 반환받은 리스너 식별자
		 */
		void UnbindEvent(std::string_view eventName, EventListenerId id) noexcept;

		/**
		 * @brief 해당 애니메이터에서 발행되는 모든 애니메이션 이벤트를 구독할 델리게이트를 반환합니다.
		 * @return 전체 애니메이션 이벤트 델리게이트 참조
		 */
		[[nodiscard]] Delegate<const AnimationEvent&>& OnAnimationEvent() noexcept;

		/**
		 * @brief 상태 머신의 활성 상태가 전환될 때 알림을 받는 델리게이트를 반환합니다.
		 * @return 상태 전환 델리게이트 참조
		 */
		[[nodiscard]] Delegate<const AnimatorStateChange&>& OnStateChanged() noexcept;

	private:
		/**
		 * @struct PropertyBindingKey
		 * @brief 대상 경로와 프로퍼티 이름으로 커브 바인딩을 식별하는 키를 정의합니다.
		 */
		struct PropertyBindingKey final
		{
			/**
			 * @brief 대상 노드의 상대 경로.
			 */
			std::string targetPath;

			/**
			 * @brief 커브 트랙의 프로퍼티 이름.
			 */
			std::string propertyName;

			[[nodiscard]] bool operator<(const PropertyBindingKey& other) const noexcept;
		};

		/**
		 * @struct BlendSourcePose
		 * @brief 상태 전환 보간 시작 시점에 기록한 대상 노드의 로컬 자세를 정의합니다.
		 */
		struct BlendSourcePose final
		{
			/**
			 * @brief 보간 대상 노드의 상대 경로.
			 */
			std::string targetPath;

			/**
			 * @brief 전환 시작 시점의 로컬 위치.
			 */
			Vector3D<F32> position{};

			/**
			 * @brief 전환 시작 시점의 로컬 회전.
			 */
			Quaternion<F32> rotation = Quaternion<F32>::GetIdentity();

			/**
			 * @brief 전환 시작 시점의 로컬 스케일.
			 */
			Vector3D<F32> scale = Vector3D<F32>::GetOne();
		};

		/**
		 * @brief 지정한 상태로 전환하고 캐시, 보간 정보와 초기 자세를 준비합니다.
		 * @param[in] nextState 진입할 상태 포인터
		 * @param[in] normalizedTime 시작할 정규화 시각
		 * @param[in] transitionDuration 이전 자세에서 보간할 전환 시간(초)
		 * @return 상태 진입 성공 여부
		 */
		bool EnterState(const AnimatorState* nextState, F32 normalizedTime, F32 transitionDuration);

		/**
		 * @brief 상태 머신의 Any State 및 현재 상태 전이 조건을 평가해 가능한 전이를 수행합니다.
		 */
		void EvaluateTransitions();

		/**
		 * @brief 단일 전이 규칙이 현재 파라미터와 종료 시각 조건을 충족하는지 판정합니다.
		 * @param[in] transition 검사할 전이 규칙
		 * @return 전이를 실행할 수 있으면 참
		 */
		[[nodiscard]] bool IsTransitionSatisfied(const AnimatorTransition& transition) const noexcept;

		/**
		 * @brief 단일 파라미터 조건이 현재 런타임 파라미터 값과 일치하는지 판정합니다.
		 * @param[in] condition 검사할 파라미터 조건
		 * @return 조건이 참이면 참
		 */
		[[nodiscard]] bool IsConditionSatisfied(const AnimatorCondition& condition) const noexcept;

		/**
		 * @brief 확정된 전이 조건에서 참조한 트리거 파라미터를 해제합니다.
		 * @param[in] transition 실행이 확정된 전이 규칙
		 */
		void ConsumeTransitionTriggers(const AnimatorTransition& transition) noexcept;

		/**
		 * @brief 현재 재생 중인 클립과 상태의 시간을 지정한 변화량만큼 진행하고 자세·커브·이벤트를 처리합니다.
		 * @param[in] effectiveDelta 배속이 반영된 재생 위치 변화량
		 */
		void AdvanceInternal(F64 effectiveDelta);

		/**
		 * @brief 현재 상태와 파라미터를 반영한 실효 재생 배속을 계산합니다.
		 * @return 프레임 경과 시간에 곱할 실효 배속
		 */
		[[nodiscard]] F32 ComputeEffectiveSpeed() const noexcept;

		/**
		 * @brief 현재 클립의 유효 재생 길이를 반환합니다.
		 * @return 초 단위 재생 길이
		 */
		[[nodiscard]] F32 GetActiveDuration() const noexcept;

		/**
		 * @brief 소유 액터 아래에서 슬래시 구분 경로로 대상 변환을 찾습니다.
		 * @param[in] path 대상 노드의 상대 경로, 빈 경로는 소유 액터
		 * @return 대상 변환, 경로를 찾을 수 없거나 이름이 모호하면 널 값
		 */
		[[nodiscard]] Transform* FindTargetByPath(std::string_view path) noexcept;

		/**
		 * @brief 캐시에서 대상 변환을 조회하고 필요 시 계층에서 다시 찾습니다.
		 * @param[in] path 대상 노드의 상대 경로
		 * @return 유효한 대상 변환 포인터, 없으면 널 값
		 */
		[[nodiscard]] Transform* ResolveTargetByPath(std::string_view path);

		/**
		 * @brief 현재 클립의 변환 트랙과 전환 보간을 적용합니다.
		 */
		void ApplyPose();

		/**
		 * @brief 현재 클립과 상태의 모든 프로퍼티 커브 트랙을 평가해 바인딩된 콜백에 전달합니다.
		 */
		void ApplyCurveTracks();

		/**
		 * @brief 지정한 커브 트랙 목록을 현재 재생 시각으로 평가해 적용합니다.
		 * @param[in] tracks 평가할 커브 트랙 범위
		 * @param[in] sampleTime 평가할 초 단위 시각
		 */
		void ApplyCurveTrackList(std::span<const CurveTrack> tracks, F32 sampleTime);

		/**
		 * @brief 지정한 구간을 통과한 이벤트를 수집해 이름별 및 전체 리스너에 발행합니다.
		 * @param[in] previousTime 이동 전 초 단위 재생 시각
		 * @param[in] currentTime 이동 후 초 단위 재생 시각
		 * @param[in] effectiveDelta 부호가 있는 재생 위치 변화량
		 * @param[in] duration 클립 전체 길이(초)
		 * @param[in] includeStart 시작 시각과 정확히 일치하는 이벤트를 포함할지 여부
		 */
		void DispatchCrossedEvents(
			F32  previousTime,
			F32  currentTime,
			F64  effectiveDelta,
			F32  duration,
			bool includeStart);

		/**
		 * @brief 연결된 상태 머신 컨트롤러의 비소유 포인터.
		 */
		const AnimatorController* controller = nullptr;

		/**
		 * @brief 상태 머신에서 현재 활성화된 상태의 비소유 포인터.
		 */
		const AnimatorState* currentState = nullptr;

		/**
		 * @brief 현재 재생 중인 비소유 클립 포인터.
		 */
		const AnimationClip* currentClip = nullptr;

		/**
		 * @brief 현재 재생에 적용 중인 반복 방식.
		 */
		EAnimationLoopMode loopMode = EAnimationLoopMode::ONCE;

		/**
		 * @brief 시간 진행에 사용할 업데이트 모드.
		 */
		EAnimatorUpdateMode updateMode = EAnimatorUpdateMode::NORMAL;

		/**
		 * @brief 한 프레임에 진행할 최대 경과 시간(초). 0 이하면 제한 없음.
		 */
		F32 maxDeltaTime = 0.0f;

		/**
		 * @brief 해당 애니메이터의 전체 재생 배속.
		 */
		F32 speed = 1.0f;

		/**
		 * @brief 현재 클립 또는 상태가 활성 재생 중인지 여부.
		 */
		bool isPlaying = false;

		/**
		 * @brief 진입 직후 시작 시각 이벤트를 아직 발행하지 않았는지 여부.
		 */
		bool hasPendingInitialEvents = false;

		/**
		 * @brief 현재 클립의 초 단위 재생 위치.
		 */
		AnimationPlayback playback;

		/**
		 * @brief 현재 상태에 진입한 뒤 누적 진행한 시간(초).
		 */
		F64 stateElapsedTime = 0.0;

		/**
		 * @brief 재생 상태가 전환될 때마다 증가시켜 콜백 재진입을 판별하는 세대 번호.
		 */
		U64 playGeneration = 0;

		/**
		 * @brief 전환 보간이 진행된 경과 시간(초).
		 */
		F32 blendElapsed = 0.0f;

		/**
		 * @brief 전환 보간의 전체 지속 시간(초). 0 이하면 보간 비활성.
		 */
		F32 blendDuration = 0.0f;

		/**
		 * @brief 상태 전환 시작 시점에 캡처한 대상 노드별 로컬 자세 목록.
		 */
		std::vector<BlendSourcePose> blendSources;

		/**
		 * @brief 컨트롤러 파라미터의 인스턴스별 현재 값 목록.
		 */
		std::map<std::string, AnimatorParameterValue, std::less<>> parameterValues;

		/**
		 * @brief 상대 경로별 대상 변환 캐시.
		 */
		std::map<std::string, Transform*, std::less<>> targetCache;

		/**
		 * @brief 프로퍼티 이름만으로 등록된 공통 커브 바인딩 목록.
		 */
		std::map<std::string, PropertySetter, std::less<>> propertySetters;

		/**
		 * @brief 대상 경로와 프로퍼티 이름 조합으로 등록된 커브 바인딩 목록.
		 */
		std::map<PropertyBindingKey, PropertySetter> scopedPropertySetters;

		/**
		 * @brief 이벤트 이름별로 등록된 리스너 델리게이트 목록.
		 */
		std::map<std::string, Delegate<const AnimationEvent&>, std::less<>> eventListeners;

		/**
		 * @brief 모든 애니메이션 이벤트를 발행하는 통합 델리게이트.
		 */
		Delegate<const AnimationEvent&> onAnimationEvent;

		/**
		 * @brief 활성 상태가 전환될 때 발행하는 델리게이트.
		 */
		Delegate<const AnimatorStateChange&> onStateChanged;
	};
}
