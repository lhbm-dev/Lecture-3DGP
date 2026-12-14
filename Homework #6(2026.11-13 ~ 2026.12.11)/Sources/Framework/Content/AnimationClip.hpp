/**
 * @file
 * @brief 변환 애니메이션의 키, 트랙과 클립을 선언합니다.
 */

#pragma once

#include <filesystem>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "../Core/Types.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "Asset.hpp"

namespace TUK
{
	/**
	 * @struct TransformKey
	 * @brief 특정 시각에 적용할 로컬 위치, 회전과 스케일을 정의합니다.
	 */
	struct TransformKey final
	{
		/**
		 * @brief 클립 시작을 기준으로 한 시간(초).
		 */
		F32 time = 0.0f;

		/**
		 * @brief 로컬 위치.
		 */
		Vector3D<F32> position{};

		/**
		 * @brief 정규화된 로컬 회전.
		 */
		Quaternion<F32> rotation = Quaternion<F32>::GetIdentity();

		/**
		 * @brief 로컬 스케일.
		 */
		Vector3D<F32> scale = Vector3D<F32>::GetOne();
	};

	/**
	 * @struct TransformTrack
	 * @brief 하나의 대상 노드에 적용할 변환 키 목록을 정의합니다.
	 */
	struct TransformTrack final
	{
		/**
		 * @brief 애니메이터의 루트에서 대상까지의 슬래시 구분 상대 경로. 빈 경로는 루트를 가리킵니다.
		 */
		std::string targetPath;

		/**
		 * @brief 시간 오름차순으로 정렬한 변환 키 목록.
		 */
		std::vector<TransformKey> keys;
	};

	/**
	 * @class AnimationClip
	 * @brief 한 타임라인에 속한 변환 트랙과 재생 길이를 제공합니다.
	 */
	class AnimationClip final : public Asset
	{
	public:
		/**
		 * @brief 재생 가능한 변환 트랙을 클립으로 구성합니다.
		 * @param[in] path 원본 에셋 경로
		 * @param[in] name 에셋에 저장된 클립 이름
		 * @param[in] duration 클립의 전체 재생 길이(초)
		 * @param[in] sourceSampleRate 원본의 초당 샘플 수
		 * @param[in] transformTracks 클립이 소유할 변환 트랙
		 * @pre 키는 유한한 값을 가지며 각 트랙의 키 시각은 클립 길이 안에서 오름차순으로 정렬되어 있어야 합니다.
		 */
		explicit AnimationClip(
			std::filesystem::path         path,
			std::string                   name,
			F32                           duration,
			F32                           sourceSampleRate,
			std::vector<TransformTrack>&& transformTracks) noexcept;

		/**
		 * @brief 원본에 기록된 클립의 이름을 반환합니다.
		 * @return 클립 이름
		 */
		[[nodiscard]] std::string_view GetName() const noexcept;

		/**
		 * @brief 클립의 전체 재생 길이를 반환합니다.
		 * @return 초 단위 재생 길이
		 */
		[[nodiscard]] F32 GetDuration() const noexcept;

		/**
		 * @brief 익스포트 시 사용한 샘플링 빈도를 반환합니다.
		 * @return 원본의 초당 샘플 수
		 */
		[[nodiscard]] F32 GetSampleRate() const noexcept;

		/**
		 * @brief 클립에 포함된 변환 트랙을 반환합니다.
		 * @return 클립이 소유한 변환 트랙 범위
		 */
		[[nodiscard]] std::span<const TransformTrack> GetTracks() const noexcept;

	private:
		/**
		 * @brief 원본에 기록된 클립 이름.
		 */
		std::string name;

		/**
		 * @brief 초 단위 재생 길이.
		 */
		F32 duration = 0.0f;

		/**
		 * @brief 원본의 초당 샘플 수.
		 */
		F32 sampleRate = 0.0f;

		/**
		 * @brief 클립에 포함된 변환 트랙.
		 */
		std::vector<TransformTrack> tracks;
	};

	inline AnimationClip::AnimationClip(
		std::filesystem::path         path,
		std::string                   name,
		F32                           duration,
		F32                           sourceSampleRate,
		std::vector<TransformTrack>&& transformTracks) noexcept
		: Asset(std::move(path))
		, name(std::move(name))
		, duration(duration)
		, sampleRate(sourceSampleRate)
		, tracks(std::move(transformTracks))
	{
	}

	inline std::string_view AnimationClip::GetName() const noexcept
	{
		return name;
	}

	inline F32 AnimationClip::GetDuration() const noexcept
	{
		return duration;
	}

	inline F32 AnimationClip::GetSampleRate() const noexcept
	{
		return sampleRate;
	}

	inline std::span<const TransformTrack> AnimationClip::GetTracks() const noexcept
	{
		return tracks;
	}
}
