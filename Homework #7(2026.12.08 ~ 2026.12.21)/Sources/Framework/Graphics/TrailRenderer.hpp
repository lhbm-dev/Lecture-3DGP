/**
 * @file
 * @brief 월드 공간의 이동 경로를 리본으로 표시하는 컴포넌트를 선언합니다.
 */

#pragma once

#include <deque>
#include <optional>

#include "../Actors/ComponentBase.hpp"

#include "../Core/Types.hpp"

#include "../Math/ColorRGBA.hpp"
#include "../Math/Vector3D.hpp"

namespace TUK
{
	class RenderSubsystem;
	class TimeSubsystem;
	class WorldBase;

	/**
	 * @class TrailRenderer
	 * @brief 액터의 이동 경로나 직접 추가한 월드 위치를 리본으로 그립니다.
	 */
	class TrailRenderer final : public ComponentBase
	{
		friend class WorldBase;

	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 * @param[in,out] context 프레임 시간에 접근할 컨텍스트
		 */
		void OnLateUpdate(SystemContext& context) override;

		/**
		 * @brief 컴포넌트를 비활성화할 때 호출됩니다.
		 */
		void OnDisable(SystemContext&) override;

		/**
		 * @brief 액터의 위치를 자동으로 기록할지 여부를 반환합니다.
		 * @return 자동 기록 중이면 참
		 */
		[[nodiscard]] bool IsEmitting() const noexcept;

		/**
		 * @brief 액터 위치의 자동 기록을 켜거나 끕니다.
		 * @param[in] value 자동 기록을 시작하려면 참
		 * @note 기록을 끈 뒤에도 이미 기록된 점은 수명에 따라 사라집니다.
		 */
		void SetEmitting(bool value) noexcept;

		/**
		 * @brief 트레일에 월드 공간 위치를 직접 추가합니다.
		 * @param[in] position 추가할 위치
		 * @note 자동 기록 여부와 관계없이 사용할 수 있습니다.
		 */
		void AddPosition(const Vector3D<F32>& position);

		/**
		 * @brief 트레일에 남아 있는 점의 수를 반환합니다.
		 * @return 현재 유효한 중심선 점의 수
		 */
		[[nodiscard]] U32 GetPositionCount() const noexcept;

		/**
		 * @brief 모든 점을 지우고 다음 기록이 새 구간에서 시작하도록 합니다.
		 */
		void Clear() noexcept;

		/**
		 * @brief 트레일 점의 수명(초)을 반환합니다.
		 * @return 트레일 점의 수명(초)
		 */
		[[nodiscard]] F32 GetTime() const noexcept;

		/**
		 * @brief 트레일 점의 수명(초)을 설정합니다.
		 * @param[in] value 새로 적용할 값
		 */
		void SetTime(F32 value) noexcept;

		/**
		 * @brief 자동 기록에 필요한 월드 공간 이동 거리를 반환합니다.
		 * @return 자동 기록에 필요한 월드 공간 이동 거리
		 */
		[[nodiscard]] F32 GetMinVertexDistance() const noexcept;

		/**
		 * @brief 자동 기록에 필요한 월드 공간 이동 거리를 설정합니다.
		 * @param[in] value 새로 적용할 값
		 */
		void SetMinVertexDistance(F32 value) noexcept;

		/**
		 * @brief 트레일의 최신 위치에서의 폭을 반환합니다.
		 * @return 트레일의 최신 위치에서의 폭
		 */
		[[nodiscard]] F32 GetStartWidth() const noexcept;

		/**
		 * @brief 트레일의 최신 위치에서의 폭을 설정합니다.
		 * @param[in] value 새로 적용할 값
		 */
		void SetStartWidth(F32 value) noexcept;

		/**
		 * @brief 트레일의 꼬리 끝에서의 폭을 반환합니다.
		 * @return 트레일의 꼬리 끝에서의 폭
		 */
		[[nodiscard]] F32 GetEndWidth() const noexcept;

		/**
		 * @brief 트레일의 꼬리 끝에서의 폭을 설정합니다.
		 * @param[in] value 새로 적용할 값
		 */
		void SetEndWidth(F32 value) noexcept;

		/**
		 * @brief 트레일의 최신 위치에서의 색상을 반환합니다.
		 * @return 트레일의 최신 위치에서의 색상
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetStartColor() const noexcept;

		/**
		 * @brief 트레일의 최신 위치에서의 색상을 설정합니다.
		 * @param[in] value 새로 적용할 값
		 */
		void SetStartColor(const ColorRGBA<F32>& value) noexcept;

		/**
		 * @brief 트레일의 꼬리 끝에서의 색상을 반환합니다.
		 * @return 트레일의 꼬리 끝에서의 색상
		 */
		[[nodiscard]] const ColorRGBA<F32>& GetEndColor() const noexcept;

		/**
		 * @brief 트레일의 꼬리 끝에서의 색상을 설정합니다.
		 * @param[in] value 새로 적용할 값
		 */
		void SetEndColor(const ColorRGBA<F32>& value) noexcept;

	private:
		/**
		 * @brief 기록할 점의 최대 수입니다. 자동 기록 중인 현재 위치는 별도로 보관합니다.
		 */
		static constexpr U32 POINT_CAPACITY = 128;

		/**
		 * @struct TrailPoint
		 * @brief 중심선의 월드 위치와 기록 시각을 정의합니다.
		 */
		struct TrailPoint
		{
			/**
			 * @brief 리본 중심선의 월드 위치.
			 */
			Vector3D<F32> position{};

			/**
			 * @brief 트레일 기록을 시작한 뒤 경과한 시간(초).
			 */
			F32 timestamp = 0.0f;

			/**
			 * @brief 앞선 점과 연결되지 않는 새 구간의 첫 점인지 여부.
			 */
			bool startsSegment = false;
		};

		/**
		 * @brief 활성 액터의 트레일을 현재 카메라로 그립니다.
		 * @param[in] world 그릴 트레일이 속한 월드
		 * @param[in,out] context 렌더링 서브시스템에 접근할 컨텍스트
		 */
		static void DrawWorld(const WorldBase& world, SystemContext& context);

		/**
		 * @brief 현재 카메라의 투명 렌더링 단계에 리본을 기록합니다.
		 * @param[in,out] render 렌더링 명령과 공용 파이프라인을 소유한 서브시스템
		 * @param[in,out] context 파이프라인 초기화에 사용할 컨텍스트
		 */
		void Draw(RenderSubsystem& render, SystemContext& context) const;

		/**
		 * @brief 프레임 시간으로 샘플의 수명을 갱신합니다.
		 * @param[in] clock 현재 프레임 시간의 제공자
		 */
		void UpdateClock(const TimeSubsystem& clock) noexcept;

		/**
		 * @brief 현재 시각을 적용한 월드 위치를 확정 샘플로 추가합니다.
		 * @param[in] position 기록할 월드 위치
		 */
		void AppendPoint(const Vector3D<F32>& position);

		/**
		 * @brief 이전 프레임에 기록한 확정 샘플과 구간 경계.
		 */
		std::deque<TrailPoint> points;

		/**
		 * @brief 다음 확정 샘플을 기다리는 현재 액터 위치.
		 */
		std::optional<TrailPoint> liveHead;

		/**
		 * @brief 이 컴포넌트가 기록을 갱신한 마지막 프레임.
		 */
		std::optional<U32> lastFrame;

		/**
		 * @brief 시간 배율을 적용해 누적한 샘플 시각(초).
		 */
		F32 elapsedTime = 0.0f;

		/**
		 * @brief 액터 위치의 자동 기록 여부.
		 */
		bool emitting = true;

		/**
		 * @brief 다음 점을 이전 구간과 연결하지 않는지 여부.
		 */
		bool startsNewSegment = true;

		/**
		 * @brief 트레일 점의 수명(초).
		 */
		F32 time = 0.36f;

		/**
		 * @brief 자동 기록에 필요한 월드 공간 이동 거리.
		 */
		F32 minVertexDistance = 2.5f;

		/**
		 * @brief 트레일의 최신 위치에서의 폭.
		 */
		F32 startWidth = 2.3f;

		/**
		 * @brief 트레일의 꼬리 끝에서의 폭.
		 */
		F32 endWidth = 0.0f;

		/**
		 * @brief 트레일의 최신 위치에서의 색상.
		 */
		ColorRGBA<F32> startColor{ 1.0f, 1.0f, 1.0f, 1.0f };

		/**
		 * @brief 트레일의 꼬리 끝에서의 색상.
		 */
		ColorRGBA<F32> endColor{ 1.0f, 1.0f, 1.0f, 1.0f };
	};
}
