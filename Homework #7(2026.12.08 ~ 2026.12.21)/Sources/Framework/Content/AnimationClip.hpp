/**
 * @file
 * @brief 변환 트랙, 프로퍼티 커브 트랙과 프레임 이벤트를 포함한 애니메이션 클립을 선언합니다.
 */

#pragma once

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "../Core/Types.hpp"

#include "../Math/Quaternion.hpp"
#include "../Math/Vector3D.hpp"

#include "AnimationCurve.hpp"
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
	 * @struct CurveTrack
	 * @brief 특정 대상 노드와 프로퍼티 이름에 연결된 스칼라 커브를 정의합니다.
	 */
	struct CurveTrack final
	{
		/**
		 * @brief 애니메이터의 루트에서 대상까지의 슬래시 구분 상대 경로. 빈 경로는 루트를 가리킵니다.
		 */
		std::string targetPath;

		/**
		 * @brief 런타임에 애니메이터가 바인딩한 콜백을 찾기 위한 프로퍼티 이름.
		 */
		std::string propertyName;

		/**
		 * @brief 시간에 따른 프로퍼티 값을 평가할 스칼라 커브.
		 */
		AnimationCurve curve;
	};

	/**
	 * @struct AnimationEvent
	 * @brief 클립 재생 중 특정 시각을 통과할 때 발행할 이벤트 마커를 정의합니다.
	 */
	struct AnimationEvent final
	{
		/**
		 * @brief 클립 시작을 기준으로 이벤트가 발생하는 시각(초).
		 */
		F32 time = 0.0f;

		/**
		 * @brief 이벤트를 식별하고 콜백에 연결할 이름.
		 */
		std::string name;

		/**
		 * @brief 이벤트와 함께 전달할 선택적 정수 인자.
		 */
		I32 intValue = 0;

		/**
		 * @brief 이벤트와 함께 전달할 선택적 실수 인자.
		 */
		F32 floatValue = 0.0f;

		/**
		 * @brief 이벤트와 함께 전달할 선택적 문자열 인자.
		 */
		std::string stringValue;
	};

	/**
	 * @class AnimationClip
	 * @brief 한 타임라인에 속한 변환 트랙, 프로퍼티 커브, 이벤트와 재생 길이를 제공합니다.
	 */
	class AnimationClip final : public Asset
	{
	public:
		explicit AnimationClip(
			std::filesystem::path         path,
			std::string                   name,
			F32                           duration,
			F32                           sourceSampleRate,
			std::vector<TransformTrack>&& transformTracks) noexcept;
		explicit AnimationClip(std::string name, F32 duration, F32 sourceSampleRate = 30.0f) noexcept;

		/**
		 * @brief 클립에 변환 트랙을 추가합니다.
		 * @param[in] track 추가할 변환 트랙
		 * @return 트랙이 유효해 추가되었는지 여부
		 */
		bool AddTransformTrack(TransformTrack track);

		/**
		 * @brief 지정한 상대 경로와 프로퍼티 이름으로 스칼라 커브 트랙을 추가합니다.
		 * @param[in] targetPath 대상 노드의 상대 경로, 빈 경로는 루트 액터
		 * @param[in] propertyName 애니메이터에서 바인딩할 프로퍼티 이름
		 * @param[in] curve 평가할 스칼라 커브
		 * @return 커브 트랙이 유효해 추가되었는지 여부
		 */
		bool AddCurveTrack(std::string targetPath, std::string propertyName, AnimationCurve curve);

		/**
		 * @brief 루트 액터를 대상으로 스칼라 커브 트랙을 추가합니다.
		 * @param[in] propertyName 애니메이터에서 바인딩할 프로퍼티 이름
		 * @param[in] curve 평가할 스칼라 커브
		 * @return 커브 트랙이 유효해 추가되었는지 여부
		 */
		bool AddCurveTrack(std::string propertyName, AnimationCurve curve);

		/**
		 * @brief 지정한 이벤트를 시각 오름차순으로 클립에 등록합니다.
		 * @param[in] event 등록할 이벤트 정보
		 * @return 이벤트가 유효해 등록되었는지 여부
		 */
		bool AddEvent(AnimationEvent event);

		/**
		 * @brief 지정한 시각에 발생하는 이벤트를 클립에 등록합니다.
		 * @param[in] time 이벤트가 발생할 초 단위 시각
		 * @param[in] eventName 이벤트 이름
		 * @param[in] intValue 이벤트에 실어 보낼 정수 인자
		 * @param[in] floatValue 이벤트에 실어 보낼 실수 인자
		 * @param[in] stringValue 이벤트에 실어 보낼 문자열 인자
		 * @return 이벤트가 유효해 등록되었는지 여부
		 */
		bool AddEventAtTime(
			F32         time,
			std::string eventName,
			I32         intValue = 0,
			F32         floatValue = 0.0f,
			std::string stringValue = {});

		/**
		 * @brief 클립의 샘플링 빈도를 기준으로 지정한 프레임에 이벤트를 등록합니다.
		 * @param[in] frame 이벤트가 발생할 0 기반 프레임 번호
		 * @param[in] eventName 이벤트 이름
		 * @param[in] intValue 이벤트에 실어 보낼 정수 인자
		 * @param[in] floatValue 이벤트에 실어 보낼 실수 인자
		 * @param[in] stringValue 이벤트에 실어 보낼 문자열 인자
		 * @return 프레임과 샘플링 빈도가 유효해 등록되었는지 여부
		 */
		bool AddEventAtFrame(
			I32         frame,
			std::string eventName,
			I32         intValue = 0,
			F32         floatValue = 0.0f,
			std::string stringValue = {});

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
		 * @brief 익스포트 또는 제작 시 사용한 샘플링 빈도를 반환합니다.
		 * @return 초당 샘플 수
		 */
		[[nodiscard]] F32 GetSampleRate() const noexcept;

		/**
		 * @brief 클립에 포함된 변환 트랙을 반환합니다.
		 * @return 클립이 소유한 변환 트랙 범위
		 */
		[[nodiscard]] std::span<const TransformTrack> GetTracks() const noexcept;

		/**
		 * @brief 클립에 포함된 프로퍼티 커브 트랙을 반환합니다.
		 * @return 클립이 소유한 커브 트랙 범위
		 */
		[[nodiscard]] std::span<const CurveTrack> GetCurveTracks() const noexcept;

		/**
		 * @brief 클립에 등록된 시간순 애니메이션 이벤트 목록을 반환합니다.
		 * @return 클립이 소유한 이벤트 범위
		 */
		[[nodiscard]] std::span<const AnimationEvent> GetEvents() const noexcept;

		/**
		 * @brief 변환 트랙, 커브 트랙 또는 이벤트가 하나 이상 들어 있는지 확인합니다.
		 * @return 재생할 데이터가 있으면 참
		 */
		[[nodiscard]] bool HasContent() const noexcept;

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
		 * @brief 초당 샘플 수.
		 */
		F32 sampleRate = 30.0f;

		/**
		 * @brief 클립에 포함된 변환 트랙.
		 */
		std::vector<TransformTrack> tracks;

		/**
		 * @brief 클립에 포함된 프로퍼티 커브 트랙.
		 */
		std::vector<CurveTrack> curveTracks;

		/**
		 * @brief 시각 오름차순으로 정렬한 애니메이션 이벤트 목록.
		 */
		std::vector<AnimationEvent> events;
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

	inline AnimationClip::AnimationClip(std::string name, F32 duration, F32 sourceSampleRate) noexcept
		: Asset(std::filesystem::path{})
		, name(std::move(name))
		, duration(duration)
		, sampleRate(sourceSampleRate)
	{
	}

	inline bool AnimationClip::AddTransformTrack(TransformTrack track)
	{
		if (track.keys.empty())
		{
			return false;
		}

		tracks.push_back(std::move(track));
		return true;
	}

	inline bool AnimationClip::AddCurveTrack(std::string targetPath, std::string propertyName, AnimationCurve curve)
	{
		if (propertyName.empty() || !curve.IsValid())
		{
			return false;
		}

		curveTracks.push_back(CurveTrack{ std::move(targetPath), std::move(propertyName), std::move(curve) });
		return true;
	}

	inline bool AnimationClip::AddCurveTrack(std::string propertyName, AnimationCurve curve)
	{
		return AddCurveTrack(std::string{}, std::move(propertyName), std::move(curve));
	}

	inline bool AnimationClip::AddEvent(AnimationEvent event)
	{
		if (event.name.empty() || !std::isfinite(event.time) || event.time < 0.0f)
		{
			return false;
		}

		if (std::isfinite(duration) && duration >= 0.0f)
		{
			event.time = std::clamp(event.time, 0.0f, duration);
		}

		const auto position = std::ranges::upper_bound(events, event.time, {}, &AnimationEvent::time);
		events.insert(position, std::move(event));
		return true;
	}

	inline bool AnimationClip::AddEventAtTime(
		F32         time,
		std::string eventName,
		I32         intValue,
		F32         floatValue,
		std::string stringValue)
	{
		return AddEvent(AnimationEvent{ time, std::move(eventName), intValue, floatValue, std::move(stringValue) });
	}

	inline bool AnimationClip::AddEventAtFrame(
		I32         frame,
		std::string eventName,
		I32         intValue,
		F32         floatValue,
		std::string stringValue)
	{
		if (frame < 0 || !std::isfinite(sampleRate) || sampleRate <= 0.0f)
		{
			return false;
		}

		return AddEventAtTime(
			static_cast<F32>(frame) / sampleRate,
			std::move(eventName),
			intValue,
			floatValue,
			std::move(stringValue));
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

	inline std::span<const CurveTrack> AnimationClip::GetCurveTracks() const noexcept
	{
		return curveTracks;
	}

	inline std::span<const AnimationEvent> AnimationClip::GetEvents() const noexcept
	{
		return events;
	}

	inline bool AnimationClip::HasContent() const noexcept
	{
		return !tracks.empty() || !curveTracks.empty() || !events.empty();
	}
}
