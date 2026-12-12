#pragma once

#include <string>
#include <vector>

#include "Quaternion.hpp"
#include "Resource.hpp"
#include "Vector3D.hpp"

namespace TUK
{
	/**
	 * @struct KeyframeData
	 * @brief 샘플 시점에 대응하는 애니메이션 변환 값을 정의합니다.
	 */
	struct KeyframeData final
	{
		/**
		 * @brief 시간.
		 */
		float time{ 0.0f };

		/**
		 * @brief 위치.
		 */
		Vector3D position;

		/**
		 * @brief 회전.
		 */
		Quaternion rotation;

		/**
		 * @brief 스케일.
		 */
		Vector3D scale;
	};

	/**
	 * @struct AnimationTrack
	 * @brief 대상 노드의 시간별 키프레임 목록을 정의합니다.
	 */
	struct AnimationTrack final
	{
		/**
		 * @brief 노드 이름.
		 */
		std::wstring nodeName;

		/**
		 * @brief 키프레임 목록.
		 */
		std::vector<KeyframeData> keyframes;
	};

	/**
	 * @class AnimationClip
	 * @brief 시간에 따른 모델 애니메이션 트랙을 저장합니다.
	 */
	class AnimationClip final : public Resource
	{
	public:
		AnimationClip() = default;
		~AnimationClip() override = default;

		/**
		 * @brief `AnimationClip`를 로드합니다.
		 * @return 입력에서 애니메이션 클립을 읽어 초기화했는지 여부
		 */
		bool Load() override;

		/**
		 * @brief `AnimationClip`를 언로드합니다.
		 */
		void Unload() override;

		/**
		 * @brief 애니메이션 이름을 반환합니다.
		 * @return 애니메이션 이름 참조
		 */
		[[nodiscard]] const std::wstring& GetAnimationName() const noexcept;

		/**
		 * @brief 지속 시간을 반환합니다.
		 * @return 지속 시간
		 */
		[[nodiscard]] float GetDuration() const noexcept;

		/**
		 * @brief `TicksPerSecond`를 반환합니다.
		 * @return `TicksPerSecond`
		 */
		[[nodiscard]] float GetTicksPerSecond() const noexcept;

		/**
		 * @brief `Tracks`를 반환합니다.
		 * @return 처리하거나 조회한 항목의 목록
		 */
		[[nodiscard]] const std::vector<AnimationTrack>& GetTracks() const noexcept;

	private:
		/**
		 * @brief 애니메이션 이름.
		 */
		std::wstring animationName;

		/**
		 * @brief 지속 시간.
		 */
		float duration{ 0.0f };

		/**
		 * @brief `ticksPerSecond`.
		 */
		float ticksPerSecond{ 30.0f };

		/**
		 * @brief `tracks` 목록.
		 */
		std::vector<AnimationTrack> tracks;
	};
}
