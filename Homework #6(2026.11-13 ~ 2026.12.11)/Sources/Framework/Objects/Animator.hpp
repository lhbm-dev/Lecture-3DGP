/**
 * @file
 * @brief 소유 엔티티 계층의 변환 클립과 스칼라 트랙 애니메이션 재생 인터페이스를 선언합니다.
 */

#pragma once

#include <deque>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "../Core/Delegate.hpp"
#include "../Core/Types.hpp"

#include "../Content/AnimationPlayback.hpp"
#include "../Content/AnimationTrack.hpp"

#include "Component.hpp"

namespace TUK
{
	class AnimationClip;
	class AnimationSet;
	class Entity;
	class Transform;

	/**
	 * @class Animator
	 * @brief 소유 엔티티 계층의 변환 클립과 스칼라 트랙 애니메이션 재생 기능을 제공합니다.
	 */
	class Animator final : public Component
	{
	public:
		using Component::Component;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 * @param[in,out] context 시간 서브시스템에 접근할 컨텍스트
		 */
		void OnUpdate(SystemContext& context) override;

		/**
		 * @brief 클립의 첫 자세를 적용하고 재생을 시작합니다.
		 * @param[in] clip 재생할 비소유 클립 포인터
		 * @param[in] mode 반복 재생 방식
		 * @return 클립 재생을 시작했는지 여부
		 * @retval false 클립 또는 대상 경로를 사용할 수 없는 경우
		 * @note 클립은 재생하는 동안 유효해야 합니다.
		 */
		bool Play(const AnimationClip* clip, EAnimationLoopMode mode = EAnimationLoopMode::ONCE) noexcept;

		/**
		 * @brief 세트에서 지정한 이름의 클립을 찾아 재생합니다.
		 * @param[in] animationSet 재생할 클립을 등록한 세트
		 * @param[in] name 재생할 클립의 등록 이름
		 * @param[in] mode 반복 재생 방식
		 * @return 클립 재생을 시작했는지 여부
		 * @note 세트는 호출 중에, 선택한 클립은 재생하는 동안 유효해야 합니다.
		 */
		bool Play(
			const AnimationSet& animationSet,
			std::string_view    name,
			EAnimationLoopMode  mode = EAnimationLoopMode::ONCE) noexcept;

		/**
		 * @brief 스칼라 트랙을 게임 시간으로 재생하여 소유 엔티티에 적용합니다.
		 * @param[in] track 재생할 스칼라 트랙
		 * @param[in] duration 초 단위 재생 시간
		 * @param[in] apply 샘플링한 값을 소유 엔티티에 적용하는 콜백
		 * @param[in] onComplete 단발 재생에서 마지막 값을 적용한 뒤 실행할 콜백
		 * @param[in] mode 반복 재생 방식
		 * @return 재생을 시작했는지 여부
		 * @note 키는 재생을 시작할 때 복사합니다.
		 */
		bool Play(
			const FloatTrack&    track,
			F32                  duration,
			Action<Entity*, F32> apply,
			Action<Entity*>      onComplete = {},
			EAnimationLoopMode   mode = EAnimationLoopMode::ONCE);

		/**
		 * @brief 현재 값을 유지하면서 시간 기반 클립과 스칼라 트랙을 정지합니다.
		 */
		void Stop() noexcept;

		/**
		 * @brief 스칼라 트랙의 첫 값을 적용하고 외부 입력으로 진행할 반복 재생을 시작합니다.
		 * @param[in] targetPath 값을 적용할 엔티티의 상대 경로
		 * @param[in] track 재생할 스칼라 트랙
		 * @param[in] duration 반복 구간의 길이
		 * @param[in] apply 대상 엔티티에 샘플링한 값을 적용하는 콜백
		 * @return 해당 애니메이터에서 사용할 트랙 번호, 재생할 수 없으면 빈 값
		 * @note 키는 재생을 시작할 때 복사합니다.
		 */
		[[nodiscard]] std::optional<USize> PlayDrivenLoop(
			std::string_view     targetPath,
			const FloatTrack&    track,
			F32                  duration,
			Action<Entity*, F32> apply);

		/**
		 * @brief 외부 입력만큼 반복 재생을 진행해 대상에 보간 값을 적용합니다.
		 * @param[in] trackIndex 해당 애니메이터의 트랙 번호
		 * @param[in] delta 부호가 있는 재생 위치 변화량
		 */
		void AdvanceDriven(USize trackIndex, F64 delta);

		/**
		 * @brief 스칼라 트랙을 비스케일 시간으로 한 번 재생하여 소유 엔티티에 적용합니다.
		 * @param[in] track 재생할 스칼라 트랙
		 * @param[in] duration 초 단위 재생 시간
		 * @param[in] maxDeltaTime 한 프레임에 재생할 최대 시간
		 * @param[in] apply 샘플링한 값을 소유 엔티티에 적용하는 콜백
		 * @param[in] onComplete 마지막 값을 적용한 뒤 실행할 콜백
		 * @return 재생을 시작했는지 여부
		 * @note 키는 재생을 시작할 때 복사합니다.
		 */
		bool PlayUnscaled(
			const FloatTrack&    track,
			F32                  duration,
			F32                  maxDeltaTime,
			Action<Entity*, F32> apply,
			Action<Entity*>      onComplete = {});

		/**
		 * @brief 시간 기반 클립 또는 스칼라 트랙을 재생하고 있는지 확인합니다.
		 * @return 현재 재생 중인지 여부
		 */
		[[nodiscard]] bool IsPlaying() const noexcept;

		/**
		 * @brief 클립에서 마지막으로 적용한 재생 시각을 반환합니다.
		 * @return 초 단위 재생 시각
		 */
		[[nodiscard]] F32 GetPlaybackTime() const noexcept;

	private:
		/**
		 * @brief 시간 기반으로 재생 중인 스칼라 트랙을 갱신합니다.
		 * @param[in] deltaTime 프레임의 초 단위 게임 시간
		 * @param[in] unscaledDeltaTime 프레임의 초 단위 비스케일 시간
		 */
		void UpdateTimedTrack(F32 deltaTime, F32 unscaledDeltaTime);

		/**
		 * @brief 소유 엔티티 아래에서 슬래시 구분 경로로 대상 변환을 찾습니다.
		 * @param[in] path 대상 노드의 상대 경로, 빈 경로는 소유 엔티티
		 * @return 대상 변환, 경로를 찾을 수 없거나 이름이 모호하면 널 값
		 */
		[[nodiscard]] Transform* FindTargetByPath(std::string_view path) noexcept;

		/**
		 * @brief 클립의 현재 재생 시각에 해당하는 자세를 적용합니다.
		 * @param[in] clip 샘플링할 클립
		 */
		void ApplyPose(const AnimationClip& clip) noexcept;

		/**
		 * @brief 현재 재생 중인 비소유 클립 포인터.
		 */
		const AnimationClip* currentClip = nullptr;

		/**
		 * @brief 현재 클립의 반복 재생 방식.
		 */
		EAnimationLoopMode loopMode = EAnimationLoopMode::ONCE;

		/**
		 * @brief 클립의 초 단위 재생 상태.
		 */
		AnimationPlayback playback;

		/**
		 * @struct FloatTrackData
		 * @brief 재생이 끝날 때까지 유지할 스칼라 키와 보간 방식을 정의합니다.
		 */
		struct FloatTrackData
		{
			/**
			 * @brief 재생에 사용할 스칼라 키의 복사본.
			 */
			std::vector<FloatKey> keys;

			/**
			 * @brief 키 사이에 적용할 보간 방식.
			 */
			EFloatInterpolation interpolation;
		};

		/**
		 * @struct DrivenTrack
		 * @brief 외부 입력으로 진행하는 스칼라 트랙의 재생 정보를 정의합니다.
		 */
		struct DrivenTrack
		{
			/**
			 * @brief 값을 적용할 엔티티의 상대 경로.
			 */
			std::string targetPath;

			/**
			 * @brief 재생 위치에서 값을 샘플링할 트랙.
			 */
			FloatTrackData track;

			/**
			 * @brief 반복 구간의 길이.
			 */
			F32 duration = 0.0f;

			/**
			 * @brief 대상 엔티티에 값을 적용하는 콜백.
			 */
			Action<Entity*, F32> apply;

			/**
			 * @brief 해당 트랙의 독립적인 반복 재생 상태.
			 */
			AnimationPlayback playback;
		};

		/**
		 * @brief 외부 입력으로 진행하는 반복 트랙의 목록.
		 */
		std::deque<DrivenTrack> drivenTracks;

		/**
		 * @struct TimedTrack
		 * @brief 시간 기반으로 재생하는 스칼라 트랙의 상태를 정의합니다.
		 */
		struct TimedTrack
		{
			/**
			 * @brief 재생 위치에서 값을 샘플링할 트랙.
			 */
			FloatTrackData track;

			/**
			 * @brief 초 단위 재생 시간.
			 */
			F32 duration = 0.0f;

			/**
			 * @brief 프레임당 재생 위치에 더할 최대 시간, 0 이하이면 제한 없음.
			 */
			F32 maxDeltaTime = 0.0f;

			/**
			 * @brief 소유 엔티티에 값을 적용하는 콜백.
			 */
			Action<Entity*, F32> apply;

			/**
			 * @brief 마지막 값을 적용한 뒤 호출할 완료 콜백.
			 */
			Action<Entity*> onComplete;

			/**
			 * @brief 초 단위 재생 상태.
			 */
			AnimationPlayback playback;

			/**
			 * @brief 반복 재생 방식.
			 */
			EAnimationLoopMode loopMode = EAnimationLoopMode::ONCE;

			/**
			 * @brief 비스케일 시간 사용 여부.
			 */
			bool isUnscaled = false;
		};

		/**
		 * @brief 현재 시간 기반으로 재생 중인 스칼라 트랙.
		 */
		std::shared_ptr<TimedTrack> timedTrack;
	};
}
