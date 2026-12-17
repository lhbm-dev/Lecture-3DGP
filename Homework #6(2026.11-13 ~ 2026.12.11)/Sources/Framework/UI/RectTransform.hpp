/**
 * @file
 * @brief 화면 앵커, 피벗, 오프셋과 크기를 바탕으로 UI 변환을 계산하는 인터페이스를 선언합니다.
 */

#pragma once

#include "../Actors/ComponentBase.hpp"

#include "../Core/Types.hpp"

#include "../Math/Vector2D.hpp"

namespace TUK
{
	/**
	 * @class RectTransform
	 * @brief 화면 앵커, 피벗, 오프셋과 크기를 Transform에 동기화하는 UI 배치 기능을 제공합니다.
	 */
	class RectTransform final : public ComponentBase
	{
	public:
		using ComponentBase::ComponentBase;

		/**
		 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 호출됩니다.
		 * @param[in,out] context 디스플레이 크기를 조회할 시스템 컨텍스트
		 */
		void OnLateUpdate(SystemContext& context) override;

		/**
		 * @brief 렌더링 직전에 호출되어 최신 뷰포트 기준으로 변환을 동기화합니다.
		 * @param[in,out] context 디스플레이 크기를 조회할 시스템 컨텍스트
		 */
		void OnPreRender(SystemContext& context) override;

		/**
		 * @brief 지정한 뷰포트 크기를 기준으로 소유 액터의 Transform 위치와 크기를 갱신합니다.
		 * @param[in] viewportSize 기준이 되는 뷰포트의 가로·세로 크기(픽셀)
		 */
		void ApplyToTransform(const Vector2D<F32>& viewportSize) noexcept;

		/**
		 * @brief 정규화된 좌상단 앵커 좌표를 반환합니다.
		 * @return 0~1 범위의 최소 앵커 좌표 참조
		 */
		[[nodiscard]] const Vector2D<F32>& GetAnchorMin() const noexcept;

		/**
		 * @brief 정규화된 좌상단 앵커 좌표를 설정합니다.
		 * @param[in] value 0~1 범위의 최소 앵커 좌표
		 */
		void SetAnchorMin(const Vector2D<F32>& value) noexcept;

		/**
		 * @brief 정규화된 우하단 앵커 좌표를 반환합니다.
		 * @return 0~1 범위의 최대 앵커 좌표 참조
		 */
		[[nodiscard]] const Vector2D<F32>& GetAnchorMax() const noexcept;

		/**
		 * @brief 정규화된 우하단 앵커 좌표를 설정합니다.
		 * @param[in] value 0~1 범위의 최대 앵커 좌표
		 */
		void SetAnchorMax(const Vector2D<F32>& value) noexcept;

		/**
		 * @brief 최소·최대 앵커를 동일한 점으로 설정합니다.
		 * @param[in] value 0~1 범위의 단일 앵커 좌표
		 */
		void SetAnchor(const Vector2D<F32>& value) noexcept;

		/**
		 * @brief 요소 내부의 기준점(피벗) 좌표를 반환합니다.
		 * @return 0~1 범위의 피벗 좌표 참조
		 */
		[[nodiscard]] const Vector2D<F32>& GetPivot() const noexcept;

		/**
		 * @brief 요소 내부의 기준점(피벗) 좌표를 설정합니다.
		 * @param[in] value 0~1 범위의 피벗 좌표
		 */
		void SetPivot(const Vector2D<F32>& value) noexcept;

		/**
		 * @brief 앵커 기준점으로부터의 픽셀 오프셋을 반환합니다.
		 * @return 픽셀 단위 위치 오프셋 참조
		 */
		[[nodiscard]] const Vector2D<F32>& GetAnchoredPosition() const noexcept;

		/**
		 * @brief 앵커 기준점으로부터의 픽셀 오프셋을 설정합니다.
		 * @param[in] value 픽셀 단위 위치 오프셋
		 */
		void SetAnchoredPosition(const Vector2D<F32>& value) noexcept;

		/**
		 * @brief 앵커 영역 대비 추가 크기(단일 앵커일 때는 픽셀 크기)를 반환합니다.
		 * @return 픽셀 단위 크기 변화량 참조
		 */
		[[nodiscard]] const Vector2D<F32>& GetSizeDelta() const noexcept;

		/**
		 * @brief 앵커 영역 대비 추가 크기(단일 앵커일 때는 픽셀 크기)를 설정합니다.
		 * @param[in] value 픽셀 단위 크기 변화량
		 */
		void SetSizeDelta(const Vector2D<F32>& value) noexcept;

	private:
		/**
		 * @brief 기본 디스플레이의 클라이언트 크기를 기준으로 변환을 동기화합니다.
		 * @param[in] context 디스플레이 서브시스템에 접근할 컨텍스트
		 */
		void SyncFromDisplay(const SystemContext& context) noexcept;

		/**
		 * @brief 정규화된 좌상단 앵커 좌표.
		 */
		Vector2D<F32> anchorMin{ 0.5f, 0.5f };

		/**
		 * @brief 정규화된 우하단 앵커 좌표.
		 */
		Vector2D<F32> anchorMax{ 0.5f, 0.5f };

		/**
		 * @brief 요소 내부의 정규화된 기준점 좌표.
		 */
		Vector2D<F32> pivot{ 0.5f, 0.5f };

		/**
		 * @brief 앵커 기준점으로부터의 픽셀 오프셋.
		 */
		Vector2D<F32> anchoredPosition{};

		/**
		 * @brief 앵커 영역 대비 가로·세로 크기(픽셀).
		 */
		Vector2D<F32> sizeDelta{ 100.0f, 100.0f };
	};

	inline const Vector2D<F32>& RectTransform::GetAnchorMin() const noexcept
	{
		return anchorMin;
	}

	inline void RectTransform::SetAnchorMin(const Vector2D<F32>& value) noexcept
	{
		anchorMin = value;
	}

	inline const Vector2D<F32>& RectTransform::GetAnchorMax() const noexcept
	{
		return anchorMax;
	}

	inline void RectTransform::SetAnchorMax(const Vector2D<F32>& value) noexcept
	{
		anchorMax = value;
	}

	inline void RectTransform::SetAnchor(const Vector2D<F32>& value) noexcept
	{
		anchorMin = value;
		anchorMax = value;
	}

	inline const Vector2D<F32>& RectTransform::GetPivot() const noexcept
	{
		return pivot;
	}

	inline void RectTransform::SetPivot(const Vector2D<F32>& value) noexcept
	{
		pivot = value;
	}

	inline const Vector2D<F32>& RectTransform::GetAnchoredPosition() const noexcept
	{
		return anchoredPosition;
	}

	inline void RectTransform::SetAnchoredPosition(const Vector2D<F32>& value) noexcept
	{
		anchoredPosition = value;
	}

	inline const Vector2D<F32>& RectTransform::GetSizeDelta() const noexcept
	{
		return sizeDelta;
	}

	inline void RectTransform::SetSizeDelta(const Vector2D<F32>& value) noexcept
	{
		sizeDelta = value;
	}
}
