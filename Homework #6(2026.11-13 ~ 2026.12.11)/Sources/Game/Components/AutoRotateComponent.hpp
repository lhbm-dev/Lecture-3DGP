/**
 * @file
 * @brief 매 프레임 일정한 각속도로 소유 액터를 회전시키는 범용 컴포넌트를 선언합니다.
 */

#pragma once

#include "Framework/Actors.hpp"
#include "Framework/Core.hpp"
#include "Framework/Math.hpp"

/**
 * @class AutoRotateComponent
 * @brief 구름 스카이박스 등 배경·오브젝트를 일정한 오일러 각속도로 지속 회전시킵니다.
 */
class AutoRotateComponent final : public TUK::ComponentBase
{
public:
	using TUK::ComponentBase::ComponentBase;

	/**
	 * @brief 해당 프레임의 일반 갱신이 끝난 뒤 회전 각도를 누적해 반영합니다.
	 * @param[in,out] context 경과 시간에 접근할 시스템 컨텍스트
	 */
	void OnLateUpdate(TUK::SystemContext& context) override;

	/**
	 * @brief 현재 설정된 초당 오일러 회전 속도(도)를 반환합니다.
	 * @return 초당 오일러 각속도(도) 참조
	 */
	[[nodiscard]] const TUK::Vector3D<TUK::F32>& GetAngularVelocity() const noexcept;

	/**
	 * @brief 초당 오일러 회전 속도(도)를 설정합니다.
	 * @param[in] value 초당 오일러 각속도(도)
	 */
	void SetAngularVelocity(const TUK::Vector3D<TUK::F32>& value) noexcept;

	/**
	 * @brief 현재 누적된 오일러 회전 각도(도)를 설정합니다.
	 * @param[in] value 초기 또는 갱신할 오일러 각도(도)
	 */
	void SetEulerAngles(const TUK::Vector3D<TUK::F32>& value) noexcept;

	/**
	 * @brief 타임 스케일의 영향을 받지 않는 경과 시간을 사용할지 설정합니다.
	 * @param[in] value 언스케일 경과 시간을 사용하려면 참
	 */
	void SetUseUnscaledTime(bool value) noexcept;

private:
	/**
	 * @brief 초당 적용할 오일러 회전 속도(도).
	 */
	TUK::Vector3D<TUK::F32> angularVelocity{};

	/**
	 * @brief 누적된 현재 오일러 각도(도).
	 */
	TUK::Vector3D<TUK::F32> eulerAngles{};

	/**
	 * @brief 타임 스케일을 무시한 경과 시간을 사용할지 여부.
	 */
	bool useUnscaledTime = false;
};

inline const TUK::Vector3D<TUK::F32>& AutoRotateComponent::GetAngularVelocity() const noexcept
{
	return angularVelocity;
}

inline void AutoRotateComponent::SetAngularVelocity(const TUK::Vector3D<TUK::F32>& value) noexcept
{
	angularVelocity = value;
}

inline void AutoRotateComponent::SetEulerAngles(const TUK::Vector3D<TUK::F32>& value) noexcept
{
	eulerAngles = value;
}

inline void AutoRotateComponent::SetUseUnscaledTime(bool value) noexcept
{
	useUnscaledTime = value;
}
