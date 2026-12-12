#pragma once

#include <string>
#include <unordered_map>
#include <span>
#include <vector>

#include "Component.hpp"
#include "Quaternion.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	class AnimationClip;
	class Transform;
	struct KeyframeData;

	/**
	 * @class Animator
	 * @brief 재생 시간을 갱신하고 애니메이션을 모델의 변환에 적용합니다.
	 */
	class Animator final : public Component
	{
	public:
		Animator() = default;
		~Animator() override = default;

		/**
		 * @brief 지정한 애니메이션 클립의 재생을 시작합니다.
		 * @param clip 재생할 애니메이션 클립
		 * @param loop 재생이 끝나면 처음부터 반복하려는 경우 참
		 */
		void Play(AnimationClip* clip, bool loop = true);

		/**
		 * @brief `Animator`를 중지합니다.
		 */
		void Stop();

		/**
		 * @brief 재생 위치를 유지한 채 애니메이션을 일시 정지합니다.
		 */
		void Pause();

		/**
		 * @brief 일시 정지한 위치에서 애니메이션 재생을 다시 시작합니다.
		 */
		void Resume();

		/**
		 * @brief 현재 애니메이션을 재생 중인지 확인합니다.
		 * @return 해당 애니메이션의 재생 진행 여부
		 */
		[[nodiscard]] bool IsPlaying() const noexcept;

		/**
		 * @brief 현재 클립을 반환합니다.
		 * @return 현재 클립 포인터
		 */
		[[nodiscard]] AnimationClip* GetCurrentClip() const noexcept;

	protected:
		/**
		 * @brief 해당 컴포넌트의 초기 준비 단계에서 호출됩니다.
		 */
		void OnAwake() override;

		/**
		 * @brief 매 프레임의 일반 갱신 단계에서 호출됩니다.
		 */
		void OnUpdate() override;

		/**
		 * @brief 해당 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		void OnDisable() override;

	private:
		/**
		 * @brief 노드 조회 자료구조를 갱신합니다.
		 */
		void RefreshNodeMap();

		/**
		 * @brief 애니메이션을 적용합니다.
		 * @param time 시간
		 */
		void ApplyAnimation(float time);

		/**
		 * @brief 지정한 키 프레임 사이에 위치 변화가 있는지 확인합니다.
		 * @param[in] keys 위치 변화를 비교할 키 프레임 목록
		 * @return 첫 키프레임과 비교한 위치가 달라지는지 여부
		 */
		[[nodiscard]] bool HasPositionChanged(std::span<const KeyframeData> keys) const;

		/**
		 * @brief 지정한 키 프레임 사이에 회전 변화가 있는지 확인합니다.
		 * @param[in] keys 회전 변화를 비교할 키 프레임 목록
		 * @return 첫 키프레임과 비교한 회전이 달라지는지 여부
		 */
		[[nodiscard]] bool HasRotationChanged(std::span<const KeyframeData> keys) const;

		/**
		 * @brief 지정한 키 프레임 사이에 크기 변화가 있는지 확인합니다.
		 * @param[in] keys 크기 변화를 비교할 키 프레임 목록
		 * @return 첫 키프레임과 비교한 크기가 달라지는지 여부
		 */
		[[nodiscard]] bool HasScaleChanged(std::span<const KeyframeData> keys) const;

		/**
		 * @brief 키 프레임 사이에서 지정한 재생 시점의 위치를 보간합니다.
		 * @param[in] keys 위치 보간에 사용할 키 프레임 목록
		 * @param time 클립에서 위치를 계산할 재생 시점
		 * @return 지정한 시점에서 보간한 위치
		 */
		[[nodiscard]] Vector3D InterpolatePosition(std::span<const KeyframeData> keys, float time) const;

		/**
		 * @brief 키 프레임 사이에서 지정한 재생 시점의 회전을 보간합니다.
		 * @param[in] keys 회전 보간에 사용할 키 프레임 목록
		 * @param time 클립에서 회전을 계산할 재생 시점
		 * @return 지정한 시점에서 보간한 회전
		 */
		[[nodiscard]] Quaternion InterpolateRotation(std::span<const KeyframeData> keys, float time) const;

		/**
		 * @brief 키 프레임 사이에서 지정한 재생 시점의 크기 배율을 보간합니다.
		 * @param[in] keys 크기 보간에 사용할 키 프레임 목록
		 * @param time 클립에서 크기를 계산할 재생 시점
		 * @return 지정한 시점에서 보간한 축별 크기 배율
		 */
		[[nodiscard]] Vector3D InterpolateScale(std::span<const KeyframeData> keys, float time) const;

		/**
		 * @brief 현재 클립.
		 */
		AnimationClip* currentClip{ nullptr };

		/**
		 * @brief 현재 시간.
		 */
		float currentTime{ 0.0f };

		/**
		 * @brief 재생 중인지 여부.
		 */
		bool isPlaying{ false };

		/**
		 * @brief `Looping` 여부.
		 */
		bool isLooping{ true };

		/**
		 * @brief 노드를 조회하기 위한 연관 자료구조.
		 */
		std::unordered_map<std::wstring, Transform*> nodeMap;
	};
}
