/**
 * @file
 * @brief 시간에 따른 모델 애니메이션 키프레임과 트랙 데이터를 보관하는 `AnimationClip` 클래스를 선언합니다.
 */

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
		 * @brief 키프레임이 적용되는 재생 시점 (틱 단위).
		 */
		float time{ 0.0f };

		/**
		 * @brief 해당 시점의 노드 로컬 위치.
		 */
		Vector3D position;

		/**
		 * @brief 해당 시점의 노드 로컬 회전.
		 */
		Quaternion rotation;

		/**
		 * @brief 해당 시점의 노드 로컬 스케일.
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
		 * @brief 애니메이션을 적용할 대상 노드의 이름.
		 */
		std::wstring nodeName;

		/**
		 * @brief 시간 순으로 정렬된 키프레임 목록.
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
		 * @brief 파일 경로에서 애니메이션 클립 데이터를 읽어 초기화합니다.
		 * @return 애니메이션 클립 로드 성공 여부
		 */
		bool Load() override;

		/**
		 * @brief 메모리에 보관 중인 애니메이션 트랙과 메타데이터를 해제합니다.
		 */
		void Unload() override;

		/**
		 * @brief 애니메이션 클립 이름을 반환합니다.
		 * @return 애니메이션 이름 상수 참조
		 */
		[[nodiscard]] const std::wstring& GetAnimationName() const noexcept;

		/**
		 * @brief 애니메이션 전체 재생 길이 (틱 단위)를 반환합니다.
		 * @return 애니메이션 지속 시간 (틱 단위)
		 */
		[[nodiscard]] float GetDuration() const noexcept;

		/**
		 * @brief 초당 재생되는 애니메이션 틱 수를 반환합니다.
		 * @return 초당 틱 수
		 */
		[[nodiscard]] float GetTicksPerSecond() const noexcept;

		/**
		 * @brief 노드에 적용할 애니메이션 트랙 목록을 반환합니다.
		 * @return 애니메이션 트랙 목록 상수 참조
		 */
		[[nodiscard]] const std::vector<AnimationTrack>& GetTracks() const noexcept;

	private:
		/**
		 * @brief 애니메이션 클립의 이름.
		 */
		std::wstring animationName;

		/**
		 * @brief 애니메이션 전체 재생 길이 (틱 단위).
		 */
		float duration{ 0.0f };

		/**
		 * @brief 초당 재생되는 애니메이션 틱 수.
		 */
		float ticksPerSecond{ 30.0f };

		/**
		 * @brief 각 노드별 애니메이션 키프레임 트랙 목록.
		 */
		std::vector<AnimationTrack> tracks;
	};
}
